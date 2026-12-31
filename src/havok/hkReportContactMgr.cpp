// Havok translation unit hkReportContactMgr.o (main.dol 0x802D7708-0x802D8064).
// Functions in address order (the virtual ones from the slots of the vtable, as in hkSimpleConstraintContactMgr):
//   0x802D7708    60  __ct
//   0x802D7744    92  __dt
//   0x802D77A0   692  addContactPoint
//   0x802D7A54   188  addToi
//   0x802D7B10   192  removeToi
//   0x802D7BD0   168  processToi
//   0x802D7C78   188  removeContactPoint
//   0x802D7D34   492  processContact
//   0x802D7F20    28  Factory::__ct
//   0x802D7F3C   132  Factory::createContactMgr
//   0x802D7FC0     8  hkDynamicsContactMgr::getConstraintInstance
//   0x802D7FC8     4  hkDynamicsContactMgr::toiCollisionResponseEndCallback
//   0x802D7FCC     4  hkDynamicsContactMgr::toiCollisionResponseBeginCallback
//   0x802D7FD0     8  hkDynamicsContactMgr::getContactPoint
//   0x802D7FD8     8  getType (weak)
//   0x802D7FE0    32  cleanup (weak)
//   0x802D8000     8  reserveContactPoints (weak)
//   0x802D8008    92  Factory::__dt (weak)

#include <havok/hkReportContactMgr.h>
#include <havok/hkRigidBody.h>
#include <havok/hkContactPoint.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkEntityCallbackUtil.h>
#include <havok/hkContactMgrEvents.h>

static inline u16 getProcessContactCallbackDelay(const void* entity) {
    return ((const hkEntity*)entity)->m_processContactCallbackDelay;
}

static inline u16 minU16(u16 a, u16 b) {
    return a < b ? a : b;
}

// BYTES: the constructor is not an inline candidate (the factory calls it out of line).
#pragma push
#pragma auto_inline off
#pragma scheduling once
#pragma scheduling 801
hkReportContactMgr::hkReportContactMgr(hkWorld* world, const void* ownerA, const void* ownerB) {
    m_skipNextNprocessCallbacks = minU16(getProcessContactCallbackDelay(ownerA), getProcessContactCallbackDelay(ownerB));
    m_world = world;
    m_ownerA = ownerA;
    m_ownerB = ownerB;
}
#pragma pop

hkReportContactMgr::~hkReportContactMgr() {}

// The accessor is out of line in hkSimulation.o; the contact managers expand it.
inline hkVector4& hkContactPoint::getPosition() {
    return m_position;
}

// Only reports the point: the event carries contact point id 0 and no material.
u16 hkReportContactMgr::addContactPoint(const hkCdBody& a, const hkCdBody& b, const hkProcessCollisionInput& input,
                                        hkProcessCollisionOutput& output, const hkGskCache* cache, hkContactPoint& cp) {
    hkEntity* bodyA = (hkEntity*)m_ownerA;
    u16 contactPointId = 0;
    hkEntity* bodyB = (hkEntity*)m_ownerB;
    hkVector4 velA;
    bodyA->getPointVelocity(cp.getPosition(), velA);
    hkVector4 velB;
    bodyB->getPointVelocity(cp.getPosition(), velB);
    hkVector4 deltaVel;
    deltaVel.setSub4(velB, velA);
    // BYTES: the aligned scalar typedef (copy propagation off in this function), as in hkSimpleConstraintContactMgr.
    hkSimdReal projectedVelocity = deltaVel.dot3(cp.m_normal);

    hkManifoldContactPointAddedEvent event(this, a, b, cache, cp, 0, projectedVelocity, contactPointId);
    hkWorldCallbackUtil::fireContactPointAdded(m_world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (bodyA->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal(bodyA, (hkContactPointAddedEvent*)&event);
    }
    if (bodyB->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal(bodyB, (hkContactPointAddedEvent*)&event);
    }
    if (event.m_status == 0) {
        m_skipNextNprocessCallbacks = event.m_nextProcessCallbackDelay;
        return 0;
    }
    return 0xFFFF;
}

// The time-of-impact point has no material mixing here: friction and restitution are cleared.
int hkReportContactMgr::addToi(const hkCdBody& a, const hkCdBody& b, const hkProcessCollisionInput& input,
                               hkProcessCollisionOutput& output, hkReal toi, hkContactPoint& cp,
                               hkReal& projectedVelocity, hkContactPointMaterial& materialOut) {
    materialOut.m_friction = 0;
    materialOut.m_restitution = 0;
    materialOut.m_flags = 1;
    hkReal pv = projectedVelocity;
    hkContactPointAddedEvent event;
    event.m_bodyA = &a;
    event.m_bodyB = &b;
    event.unk08 = 0;
    event.m_output = &output;
    event.m_contactPoint = &cp;
    event.m_material = &materialOut;
    event.m_projectedVelocity = pv;
    event.m_contactMgr = this;
    event.m_status = 0;
    event.m_toi = toi;
    hkWorldCallbackUtil::fireContactPointAdded(m_world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (((hkEntity*)m_ownerA)->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal((hkEntity*)m_ownerA, &event);
    }
    if (((hkEntity*)m_ownerB)->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal((hkEntity*)m_ownerB, &event);
    }
    projectedVelocity = event.m_projectedVelocity;
    return event.m_status;
}

void hkReportContactMgr::removeToi(const hkCollidable& a, const hkCollidable& b,
                                             hkContactPointMaterial& material) {
    hkEntity* entityA = hkGetEntityOfCollidable(a);
    hkEntity* entityB = hkGetEntityOfCollidable(b);
    hkWorld* world = entityA->m_world;
    hkContactPointRemovedEvent event(0xFFFF, &material, entityA, entityB, this);
    hkWorldCallbackUtil::fireContactPointRemoved(world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (entityA->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointRemovedInternal(entityA, (hkCollisionEventRemoved*)&event);
    }
    if (entityB->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointRemovedInternal(entityB, (hkCollisionEventRemoved*)&event);
    }
}

// Only reports the event (no collision response).
void hkReportContactMgr::processToi(void* toiEvent, hkReal rotateNormal, void* entitiesOut) {
    const hkToiEventView& ev = *(const hkToiEventView*)toiEvent;
    hkContactPointConfirmedEvent event(&ev.m_entities[0]->m_collidable, &ev.m_entities[1]->m_collidable,
                                       &ev.m_contactPoint, (hkContactPointMaterial*)&ev.m_material, rotateNormal,
                                       ev.m_seperatingVelocity);
    hkWorldCallbackUtil::fireContactPointConfirmed(ev.m_entities[0]->m_world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (ev.m_entities[0]->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointConfirmedInternal(ev.m_entities[0], (hkCollisionEventConfirmed*)&event);
    }
    if (ev.m_entities[1]->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointConfirmedInternal(ev.m_entities[1], (hkCollisionEventConfirmed*)&event);
    }
}

void hkReportContactMgr::removeContactPoint(u16 contactPointId) {
    hkEntity* entityA = (hkEntity*)m_ownerA;
    hkEntity* entityB = (hkEntity*)m_ownerB;
    hkContactPointRemovedEvent event(contactPointId, 0, entityA, entityB, this);
    if (contactPointId != 0xFFFF) {
        event.m_material = getContactPointProperties(contactPointId);
    }
    hkWorldCallbackUtil::fireContactPointRemoved(m_world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (entityA->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointRemovedInternal(entityA, (hkCollisionEventRemoved*)&event);
    }
    if (entityB->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointRemovedInternal(entityB, (hkCollisionEventRemoved*)&event);
    }
}

// Fires the contact process callbacks unless they are still delayed. The points have no properties here.
void hkReportContactMgr::processContact(const hkCollidable& a, const hkCollidable& b,
                                        const hkProcessCollisionInput& input, hkProcessCollisionOutput& output) {
    if (m_skipNextNprocessCallbacks-- == 0) {
        hkEntity* entityA = (hkEntity*)((const char*)&a + a.m_ownerOffset);
        hkEntity* entityB = (hkEntity*)((const char*)&b + b.m_ownerOffset);
        m_skipNextNprocessCallbacks = minU16(getProcessContactCallbackDelay(entityA), getProcessContactCallbackDelay(entityB));
        hkContactProcessEvent event(this, &a, &b, &output);
        int numPoints = output.m_firstFreeContactPoint - output.m_contactPoints;
        for (int i = numPoints - 1; i >= 0; i--) {
            event.m_contactPointProperties[i] = 0;
        }
        hkWorldCallbackUtil::fireContactProcess(m_world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
        if (entityA->m_collisionListeners.m_size != 0) {
            hkEntityCallbackUtil::fireContactProcessInternal(entityA, (hkCollisionEventConfirmed*)&event);
        }
        if (entityB->m_collisionListeners.m_size != 0) {
            hkEntityCallbackUtil::fireContactProcessInternal(entityB, (hkCollisionEventConfirmed*)&event);
        }
    }
}

hkReportContactMgr::Factory::Factory(hkWorld* world) {
    m_factoryWorld = world;
}

hkContactMgr* hkReportContactMgr::Factory::createContactMgr(const hkCollidable& a, const hkCollidable& b,
                                                            const hkCollisionInput& input) {
    const void* ownerA = (const char*)&a + a.m_ownerOffset;
    const void* ownerB = (const char*)&b + b.m_ownerOffset;
    return new hkReportContactMgr(m_factoryWorld, ownerA, ownerB);
}

// The default members of the base manager.
hkConstraintInstance* hkDynamicsContactMgr::getConstraintInstance() {
    return 0;
}

void hkDynamicsContactMgr::toiCollisionResponseEndCallback(const hkContactPoint& cp, hkReal impulseApplied,
                                                           hkSimpleConstraintInfoInitInput& inA, hkBodyVelocity& velA,
                                                           hkSimpleConstraintInfoInitInput& inB, hkBodyVelocity& velB) {}

void hkDynamicsContactMgr::toiCollisionResponseBeginCallback(const hkContactPoint& cp, hkSimpleConstraintInfoInitInput& inA,
                                                             hkBodyVelocity& velA, hkSimpleConstraintInfoInitInput& inB,
                                                             hkBodyVelocity& velB) {}

hkContactPoint* hkDynamicsContactMgr::getContactPoint(hkContactPointId id) {
    return 0;
}
