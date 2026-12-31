// Havok translation unit hkSimpleConstraintContactMgr.o (main.dol 0x802D8064-0x802D94A8).
// Functions in address order (names from the vtable slots; HYPOTHESIS where the slot meaning is inferred):
//   0x802D8064     8  getConstraintInstance (weak)
//   0x802D806C   220  __ct
//   0x802D8148   188  hkSimpleContactConstraintData::__dt (weak)
//   0x802D8204   264  __dt
//   0x802D830C    52  reserveContactPoints
//   0x802D8340   476  addToi (not written)
//   0x802D851C   192  removeToi (not written)
//   0x802D85DC   352  processToi (not written)
//   0x802D873C  1440  addContactPoint (draft)
//   0x802D8CDC   336  removeContactPoint (not written)
//   0x802D8E2C    32  getContactPoint
//   0x802D8E4C    44  getContactPointProperties
//   0x802D8E78   168  getAllContactPointIds
//   0x802D8F20    16  toiCollisionResponseBeginCallback (weak)
//   0x802D8F30    16  toiCollisionResponseEndCallback (weak)
//   0x802D8F40   880  processContact (draft)
//   0x802D92B0    28  Factory::__ct
//   0x802D92CC   132  Factory::createContactMgr
//   0x802D9350   212  calcStatistics
//   0x802D9424     8  getType (weak)
//   0x802D942C    32  cleanup (weak)
//   0x802D944C    92  Factory::__dt (weak)

#define HK_CONTACT_PROPERTIES_SIZE_LOCAL
// MATCH-ONLY: addContactPoint inlines setCross and add4 with the lanes read through operator()(int).
#define HK_VECTOR4_CROSS_BY_INDEX
#define HK_VECTOR4_ADD4_BY_INDEX
#include <havok/hkSimpleConstraintContactMgr.h>
#include <havok/hkWorld.h>
#include <havok/hkRigidBody.h>
#include <havok/hkCollidable.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkWorldOperationUtil.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkEntityCallbackUtil.h>
#include <havok/hkSimulationIsland.h>
#include <havok/hkMath.h>
#include <havok/hkBroadPhase.h>
#include <havok/hkVector4.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkConstraintInternal.h>

#pragma push
#pragma opt_propagation off
hkSimpleConstraintContactMgr::hkSimpleConstraintContactMgr(hkWorld* world, hkRigidBody* bodyA, hkRigidBody* bodyB)
    : m_contactConstraintData(&m_constraint), m_constraint(hkConstraintInstance::PRIORITY_PSI) {
    m_constraint.m_data = &m_contactConstraintData;
    m_constraint.m_entities[0] = bodyA;
    m_constraint.m_entities[1] = bodyB;
    m_world = world;
    m_skipNextNprocessCallbacks = 0;
    m_reservedContactPoints = 0;
    m_contactConstraintData.m_memSizeAndFlags = 0;
    m_constraint.m_memSizeAndFlags = 0;
    int qa = bodyA->m_collidable.m_broadPhaseHandle.m_objectQualityType;
    hkCollisionDispatcher* dispatcher = world->m_collisionDispatcher;
    int qb = bodyB->m_collidable.m_broadPhaseHandle.m_objectQualityType;
    int index = dispatcher->getCollisionQualityIndex(qa, qb);
    m_constraint.setPriority((hkConstraintInstance::ConstraintPriority)dispatcher->getCollisionQualityInfo(index)->unk38);
}

#pragma pop
hkSimpleConstraintContactMgr::~hkSimpleConstraintContactMgr() {
    if (m_contactConstraintData.m_atom->m_numContactPoints != 0) {
        hkWorldOperationUtil::removeConstraintImmediately(m_world, &m_constraint, true);
    }
    m_constraint.m_entities[0] = 0;
    m_constraint.m_entities[1] = 0;
    m_constraint.m_data = 0;
}

hkResult hkSimpleConstraintContactMgr::reserveContactPoints(int numPoints) {
    int reserved = m_reservedContactPoints + numPoints;
    if (m_contactConstraintData.m_atom->m_numContactPoints + reserved > 0xFE) {
        return 1;
    }
    m_reservedContactPoints = (u8)reserved;
    return 0;
}

hkContactPoint* hkSimpleConstraintContactMgr::getContactPoint(hkContactPointId id) {
    return &m_contactConstraintData.m_atom->getContactPoints()[m_contactConstraintData.m_idMgrA.m_values[id]];
}

hkContactPointProperties* hkSimpleConstraintContactMgr::getContactPointProperties(hkContactPointId id) {
    return &m_contactConstraintData.m_atom->getContactPointProperties()[m_contactConstraintData.m_idMgrA.m_values[id]];
}

void hkSimpleConstraintContactMgr::getAllContactPointIds(hkArray<hkContactPointId>& contactPointIds) const {
    for (int i = 0; i < m_contactConstraintData.m_idMgrA.m_values.m_size; i++) {
        if (m_contactConstraintData.m_idMgrA.m_values[i] != 0xFF) {
            contactPointIds.pushBack(i);
        }
    }
}

// Event handed to the contact process callbacks (0x414 bytes on the stack): the properties of every contact point
// of the agent output. HYPOTHESIS: the names (Havok's hkContactProcessEvent); 0x08 is not written here.
struct hkSimpleContactProcessEvent {
    const hkCollidable* m_collidableA;                         // 0x000
    const hkCollidable* m_collidableB;                         // 0x004
    void* unk08;                                               // 0x008
    hkProcessCollisionOutput* m_collisionData;                 // 0x00C
    hkContactPointProperties* m_contactPointProperties[256];   // 0x010
    hkSimpleConstraintContactMgr* m_internalContactMgr;        // 0x410

    hkSimpleContactProcessEvent(hkSimpleConstraintContactMgr* mgr, const hkCollidable* a, const hkCollidable* b,
                                hkProcessCollisionOutput* data)
        : m_collidableA(a), m_collidableB(b), m_collisionData(data), m_internalContactMgr(mgr) {}
};

static inline const u16& hkGetProcessContactCallbackDelay(const hkEntity* entity) {
    return entity->m_processContactCallbackDelay;
}

#pragma push
// BYTES: the target unrolls both loops only in the backend and does not propagate the loop bounds.
#pragma opt_unroll_loops off
#pragma opt_propagation off
// Fires the contact process callbacks (unless they are still delayed: the entities' process callback delay is
// counted down), then copies the agent's contact points into the contact constraint.
void hkSimpleConstraintContactMgr::processContact(const hkCollidable& a, const hkCollidable& b,
                                                  const hkProcessCollisionInput& input,
                                                  hkProcessCollisionOutput& output) {
    if (m_skipNextNprocessCallbacks-- == 0) {
        hkEntity* entityA = (hkEntity*)((const char*)&a + a.m_ownerOffset);
        hkEntity* entityB = (hkEntity*)((const char*)&b + b.m_ownerOffset);
        m_skipNextNprocessCallbacks =
            hkGetProcessContactCallbackDelay(entityA) < hkGetProcessContactCallbackDelay(entityB)
                ? hkGetProcessContactCallbackDelay(entityA)
                : hkGetProcessContactCallbackDelay(entityB);
        hkSimpleContactProcessEvent event(this, &a, &b, &output);
        hkContactPointProperties** props = event.m_contactPointProperties;
        hkProcessCdPoint* ccp = output.m_contactPoints;
        hkProcessCdPoint* end = output.m_firstFreeContactPoint;
        for (; ccp < end; ccp++, props++) {
            *props = getContactPointPropertiesInline(ccp->m_contactPointId);
        }
        hkWorldCallbackUtil::fireContactProcess(m_world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
        if (entityA->m_collisionListeners.m_size != 0) {
            hkEntityCallbackUtil::fireContactProcessInternal(entityA, (hkCollisionEventConfirmed*)&event);
        }
        if (entityB->m_collisionListeners.m_size != 0) {
            hkEntityCallbackUtil::fireContactProcessInternal(entityB, (hkCollisionEventConfirmed*)&event);
        }
    }
    hkProcessCdPoint* ccp = output.m_contactPoints;
    hkProcessCdPoint* end = output.m_firstFreeContactPoint;
    for (; ccp < end; ccp++) {
        *getContactPointInline(ccp->m_contactPointId) = ccp->m_contact;
    }
}
#pragma pop

hkSimpleConstraintContactMgr::Factory::Factory(hkWorld* world) {
    m_world = world;
}

hkContactMgr* hkSimpleConstraintContactMgr::Factory::createContactMgr(const hkCollidable& a, const hkCollidable& b,
                                                                      const hkCollisionInput& input) {
    hkRigidBody* bodyA = (hkRigidBody*)((const char*)&a + a.m_ownerOffset);
    hkRigidBody* bodyB = (hkRigidBody*)((const char*)&b + b.m_ownerOffset);
    return new hkSimpleConstraintContactMgr(m_world, bodyA, bodyB);
}

// Statistics collector interface as called here (slot offsets from the calls).
struct hkSimpleConstraintContactMgrStatisticsCollector {
    virtual void unk08();
    virtual void beginObject(const char* name, int type, const void* object);                    // 0x0C
    virtual void addArray(const char* name, int type, const void* data, int size, int capacity); // 0x10
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void endObject();                                                                     // 0x20
};

void hkSimpleConstraintContactMgr::calcStatistics(hkStatisticsCollector* collector) const {
    hkSimpleConstraintContactMgrStatisticsCollector* c = (hkSimpleConstraintContactMgrStatisticsCollector*)collector;
    c->beginObject(0, 8, this);
    c->addArray("ContactAtom", 8, m_contactConstraintData.m_atom, m_contactConstraintData.m_atom->m_sizeOfAllAtoms, 0);
    const char* idsName = "ContactIds";
    if (m_contactConstraintData.m_idMgrA.m_values.mustDeallocate()) {
        c->addArray(idsName, 8, m_contactConstraintData.m_idMgrA.m_values.m_data, m_contactConstraintData.m_idMgrA.m_values.m_size,
                    m_contactConstraintData.m_idMgrA.m_values.getCapacity());
    }
    c->endObject();
}

// Event handed to the world and entity contact-removed callbacks (0x18 bytes on the stack). HYPOTHESIS: layout
// beyond the stores made here; the callback symbols type it as ContactPointEvent / hkCollisionEventRemoved.
struct hkSimpleContactPointRemovedEvent {
    hkContactPointId m_contactPointId;      // 0x00
    hkContactPointMaterial* m_material;     // 0x04
    hkEntity* m_entityA;                    // 0x08
    hkEntity* m_entityB;                    // 0x0C
    void* unk10;                            // 0x10
    hkContactMgr* m_contactMgr;             // 0x14

    hkSimpleContactPointRemovedEvent(hkContactPointId id, hkContactPointMaterial* material, hkEntity* a, hkEntity* b,
                                     hkContactMgr* mgr)
        : m_contactPointId(id), m_material(material), m_entityA(a), m_entityB(b), m_contactMgr(mgr) {}
};

void hkSimpleConstraintContactMgr::removeContactPoint(u16 contactPointId) {
    hkContactPointProperties* props =
        &m_contactConstraintData.m_atom->getContactPointProperties()[m_contactConstraintData.m_idMgrA.m_values[contactPointId]];
    hkEntity* entityA = m_constraint.m_entities[0];
    hkEntity* entityB = m_constraint.m_entities[1];
    hkSimpleContactPointRemovedEvent event(contactPointId, props, entityA, entityB, this);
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

    m_contactConstraintData.freeContactPoint(contactPointId);
    if (m_contactConstraintData.m_atom->m_numContactPoints == 0) {
        if (m_world->m_unk9C == 0) {
            hkWorldOperationUtil::removeConstraintFromCriticalLockedIsland(m_world, &m_constraint);
        } else {
            entityA->m_simulationIsland->markForWrite();
            entityB->m_simulationIsland->markForWrite();
            hkWorldOperationUtil::removeConstraintFromCriticalLockedIsland(m_world, &m_constraint);
        }
    }
}

// Entity owning a collidable, or 0 for other owner types (broad phase type 1 = entity). HYPOTHESIS: name.
static inline hkEntity* hkGetEntityOfCollidable(const hkCollidable& c) {
    if (c.m_broadPhaseHandle.m_type == 1) {
        return (hkEntity*)((const char*)&c + c.m_ownerOffset);
    }
    return 0;
}

void hkSimpleConstraintContactMgr::removeToi(const hkCollidable& a, const hkCollidable& b,
                                             hkContactPointMaterial& material) {
    hkEntity* entityA = hkGetEntityOfCollidable(a);
    hkEntity* entityB = hkGetEntityOfCollidable(b);
    hkWorld* world = entityA->m_world;
    hkSimpleContactPointRemovedEvent event(0xFFFF, &material, entityA, entityB, this);
    hkWorldCallbackUtil::fireContactPointRemoved(world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (entityA->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointRemovedInternal(entityA, (hkCollisionEventRemoved*)&event);
    }
    if (entityB->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointRemovedInternal(entityB, (hkCollisionEventRemoved*)&event);
    }
}

// Event handed to the contact-confirmed callbacks (0x24 bytes on the stack). HYPOTHESIS: layout beyond the stores.
struct hkSimpleContactPointConfirmedEvent {
    const hkCollidable* m_collidableA;     // 0x00
    const hkCollidable* m_collidableB;     // 0x04
    void* unk08;                           // 0x08
    const hkContactPoint* m_contactPoint;  // 0x0C
    hkContactPointMaterial* m_material;    // 0x10
    hkReal m_rotateNormal;                 // 0x14
    hkReal m_projectedVelocity;            // 0x18
    void* unk1C;                           // 0x1C
    void* unk20;                           // 0x20

    hkSimpleContactPointConfirmedEvent(const hkCollidable* a, const hkCollidable* b, const hkContactPoint* cp,
                                       hkContactPointMaterial* material, hkReal rotateNormal, hkReal projectedVelocity)
        : m_collidableA(a), m_collidableB(b), m_contactPoint(cp), m_material(material), m_rotateNormal(rotateNormal),
          m_projectedVelocity(projectedVelocity), unk1C(0), unk20(0) {}
};

// View of the continuous simulation's toi record as read here (0x40 bytes). HYPOTHESIS: names.
struct hkSimpleToiEventView {
    hkReal m_time;                       // 0x00
    hkEntity* m_entities[2];             // 0x04
    hkReal m_seperatingVelocity;         // 0x0C
    hkContactPointMaterial m_material;   // 0x10
    void* unk18;                         // 0x18
    hkContactPoint m_contactPoint;       // 0x20
};

// hkWorld simple collision response (hkContinuousSimulation.o, map name hkLs_doSimpleCollisionResponse).
// HYPOTHESIS: parameters.
extern "C" void fn_80328E50(hkWorld* world, const void* toiEvent, hkReal rotateNormal, void* entitiesOut);

static inline hkBool isKeyframedMotion(hkEntity* entity) {
    return entity->getMotion()->m_type == hkMotion::MOTION_KEYFRAMED;
}

static inline hkBool isFixedOrKeyframed(hkEntity* entity) {
    return entity->isFixed() || isKeyframedMotion(entity);
}

static inline bool needsCollisionResponse(hkEntity* a, hkEntity* b) {
    bool respond = true;
    if (isFixedOrKeyframed(a)) {
        if (isFixedOrKeyframed(b)) {
            respond = false;
        }
    }
    return respond;
}

void hkSimpleConstraintContactMgr::processToi(void* toiEvent, hkReal rotateNormal, void* entitiesOut) {
    const hkSimpleToiEventView& ev = *(const hkSimpleToiEventView*)toiEvent;
    hkEntity* a = ev.m_entities[0];
    hkEntity* b = ev.m_entities[1];
    hkWorld* world = a->m_world;
    hkSimpleContactPointConfirmedEvent event(&a->m_collidable, &b->m_collidable,
                                             &ev.m_contactPoint, (hkContactPointMaterial*)&ev.m_material, rotateNormal,
                                             ev.m_seperatingVelocity);
    hkWorldCallbackUtil::fireContactPointConfirmed(world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (ev.m_entities[0]->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointConfirmedInternal(ev.m_entities[0], (hkCollisionEventConfirmed*)&event);
    }
    if (ev.m_entities[1]->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointConfirmedInternal(ev.m_entities[1], (hkCollisionEventConfirmed*)&event);
    }
    hkEntity* entityA = ev.m_entities[0];
    hkReal rotate = event.m_rotateNormal;
    hkEntity* entityB = ev.m_entities[1];
    if (needsCollisionResponse(entityA, entityB)) {
        fn_80328E50(world, toiEvent, rotate, entitiesOut);
    }
}

// Square root as 1 / (refined reciprocal square root estimate) (0 for x <= 0). HYPOTHESIS: the inline's shape.
static inline hkReal hkSimpleSqrt(hkReal x) {
    hkReal inv;
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        inv = *(hkReal*)&bits;
    } else {
        double estimate = __frsqrte(x);
        hkReal r = (hkReal)estimate;
        inv = (0.5f * r) * -(r * (x * r) - 3.0f);
    }
    return 1.0f / inv;
}

static inline hkEntity* hkGetEntityOfBody(const hkCdBody& body) {
    const hkCdBody* root = body.getRootCollidable();
    return (hkEntity*)((const char*)root + ((const hkCollidable*)root)->m_ownerOffset);
}

int hkSimpleConstraintContactMgr::addToi(const hkCdBody& a, const hkCdBody& b, const hkProcessCollisionInput& input,
                                         hkProcessCollisionOutput& output, hkReal toi, hkContactPoint& cp,
                                         hkReal& projectedVelocity, hkContactPointMaterial& materialOut) {
    hkEntity* entityA = hkGetEntityOfBody(a);
    hkEntity* entityB = hkGetEntityOfBody(b);
    hkReal fp = entityA->m_material.m_friction * entityB->m_material.m_friction;
    hkReal friction = hkSimpleSqrt(fp);
    materialOut.m_friction = hkMath::hkFloatToInt(256.0f * friction);
    // TODO: clean up (match-only: declared B-first, assigned B-first so B loads first into f1)
    hkReal restitutionB;
    hkReal restitutionA;
    restitutionB = entityB->m_material.m_restitution;
    restitutionA = entityA->m_material.m_restitution;
    hkReal rp = restitutionA * restitutionB;
    hkReal restitution = hkSimpleSqrt(rp);
    materialOut.m_restitution = hkMath::hkFloatToInt(128.0f * restitution);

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
    if (entityA->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal(entityA, &event);
    }
    if (entityB->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal(entityB, &event);
    }
    projectedVelocity = event.m_projectedVelocity;
    return event.m_status;
}

// Event handed to the contact point added callbacks (0x2C bytes on the stack). HYPOTHESIS: the names (layout as
// hkReportContactMgr's hkManifoldContactPointAddedEvent).
struct hkSimpleContactPointAddedEvent {
    const hkCdBody* m_bodyA;              // 0x00
    const hkCdBody* m_bodyB;              // 0x04
    int m_type;                           // 0x08 (1 = manifold, 0 = toi)
    hkEntity* m_callbackFiredFrom;        // 0x0C
    hkContactPoint* m_contactPoint;       // 0x10
    const hkGskCache* m_gskCache;         // 0x14
    hkContactPointMaterial* m_material;   // 0x18
    hkReal m_projectedVelocity;           // 0x1C
    int m_status;                         // 0x20 (0 = accept, 1 = reject)
    hkContactMgr* m_contactMgr;           // 0x24
    u16 m_contactPointId;                 // 0x28
    u16 m_nextProcessCallbackDelay;       // 0x2A

    hkSimpleContactPointAddedEvent(u16 id, hkContactMgr* mgr, const hkCdBody* a, const hkCdBody* b, hkContactPoint* cp,
                                   const hkGskCache* cache, hkContactPointMaterial* material, hkReal projectedVelocity)
    {
        m_bodyA = a;
        m_bodyB = b;
        m_type = 1;
        m_contactPoint = cp;
        m_gskCache = cache;
        m_material = material;
        m_projectedVelocity = projectedVelocity;
        m_contactMgr = mgr;
        m_status = 0;
        m_contactPointId = id;
        m_nextProcessCallbackDelay = 0;
    }
};

// HYPOTHESIS: the world's lock (hkWorld 0x9C); entering and leaving it is empty on this platform.
static inline void hkEnterCriticalSection(hkCriticalSection* section) {
}

static inline void hkLeaveCriticalSection(hkCriticalSection* section) {
}

// HYPOTHESIS: Havok's hkContactPointMaterial::setFriction and setRestitution.
static inline void hkSetFriction(hkContactPointMaterial& material, hkReal friction) {
    material.m_friction = hkMath::hkFloatToInt(256.0f * friction);
}

static inline void hkSetRestitution(hkContactPointMaterial& material, hkReal restitution) {
    material.m_restitution = hkMath::hkFloatToInt(128.0f * restitution);
}

static inline hkReal hkGetFriction(const hkMaterial& material) {
    return material.m_friction;
}

static inline hkReal hkGetRestitutionOf(const hkMaterial& material) {
    return material.m_restitution;
}

// HYPOTHESIS: Havok's hkMaterial::getCombinedFriction and getCombinedRestitution (geometric means).
static inline hkReal hkGetCombinedFriction(const hkMaterial& a, const hkMaterial& b) {
    hkReal product = hkGetFriction(a) * hkGetFriction(b);
    return hkSimpleSqrt(product);
}

static inline hkReal hkGetCombinedRestitution(const hkMaterial& a, const hkMaterial& b) {
    hkReal product = hkGetRestitutionOf(a) * hkGetRestitutionOf(b);
    return hkSimpleSqrt(product);
}

// HYPOTHESIS: Havok's hkContactPointMaterial::getRestitution.
static inline hkReal hkGetRestitution(const hkContactPointMaterial& material) {
    return material.m_restitution * (1.0f / 128.0f);
}

// HYPOTHESIS: Havok's hkMotion::getMassInv.
static inline hkReal hkGetMassInv(const hkMotion& motion) {
    return motion.m_inertiaAndMassInv.w;
}

static inline void hkSimpleGetPointVelocity(hkEntity* body, const hkVector4& p, hkVector4& velOut) {
    const hkMotion& motion = body->m_motion;
    hkVector4 relPos;
    relPos.setSub4(p, motion.m_motionState.getSweptTransform().m_centerOfMass1);
    velOut.setCross(motion.m_angularVelocity, relPos);
    velOut.add4(motion.m_linearVelocity);
}

// Adds the point to the contact constraint (the constraint enters the world with its first point), mixes the two
// materials into the point's friction (8.8) and restitution (1.7) and fires the contact point added callbacks. A
// rejected point is removed again. Without restitution and listeners the solver's first impulse is estimated here,
// otherwise the constraint asks for the callbacks.
u16 hkSimpleConstraintContactMgr::addContactPoint(const hkCdBody& a, const hkCdBody& b,
                                                  const hkProcessCollisionInput& input,
                                                  hkProcessCollisionOutput& output, const hkGskCache* cache,
                                                  hkContactPoint& cp) {
    int numContactPoints = m_contactConstraintData.m_atom->m_numContactPoints;
    if (numContactPoints + m_reservedContactPoints > 0xFE) {
        return 0xFFFF;
    }
    hkEntity* entityA = hkGetEntityOfBody(a);
    hkEntity* entityB = hkGetEntityOfBody(b);
    if (numContactPoints == 0) {
        if (m_world->m_unk9C == 0) {
            hkWorldOperationUtil::addConstraintToCriticalLockedIsland(m_world, &m_constraint);
        } else {
            entityA->m_simulationIsland->markForWrite();
            entityB->m_simulationIsland->markForWrite();
            hkWorldOperationUtil::addConstraintToCriticalLockedIsland(m_world, &m_constraint);
        }
    }
    hkContactPointProperties* cpi;
    hkContactPoint* dcp;
    u16 id = m_contactConstraintData.allocateContactPoint(dcp, cpi);
    *dcp = cp;

    hkVector4 velA;
    hkSimpleGetPointVelocity(entityA, cp.m_position, velA);
    hkVector4 velB;
    hkSimpleGetPointVelocity(entityB, cp.m_position, velB);
    hkVector4 deltaVel;
    deltaVel.setSub4(velA, velB);
    hkSimdReal projectedVelocity = deltaVel.dot3(cp.m_normal);

    hkSetFriction(*cpi, hkGetCombinedFriction(entityA->m_material, entityB->m_material));
    hkSetRestitution(*cpi, hkGetCombinedRestitution(entityA->m_material, entityB->m_material));
    cpi->m_impulseApplied = 0.0f;

    hkSimpleContactPointAddedEvent event(id, this, &a, &b, &cp, cache, cpi, projectedVelocity);
    hkWorldCallbackUtil::fireContactPointAdded(m_world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (entityA->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal(entityA, (hkContactPointAddedEvent*)&event);
    }
    if (entityB->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal(entityB, (hkContactPointAddedEvent*)&event);
    }
    if (event.m_status == 1) {
        removeContactPoint(id);
        return 0xFFFF;
    }
    m_skipNextNprocessCallbacks = event.m_nextProcessCallbackDelay;
    if (hkGetRestitution(*cpi) || m_world->m_contactListeners.m_size != 0 ||
        entityA->m_collisionListeners.m_size != 0 || entityB->m_collisionListeners.m_size != 0) {
        if (m_world->m_unk9C != 0) {
            hkEnterCriticalSection((hkCriticalSection*)m_world->m_unk9C);
        }
        ((hkConstraintInternal*)m_contactConstraintData.m_constraint->m_internal)->m_unk1B |= 1;
        if (m_world->m_unk9C != 0) {
            hkLeaveCriticalSection((hkCriticalSection*)m_world->m_unk9C);
        }
    } else {
        hkReal sumInvMass = hkGetMassInv(entityA->m_motion) + hkGetMassInv(entityB->m_motion);
        cpi->m_impulseApplied = -0.2f * (1.0f / (1e-10f + sumInvMass)) * projectedVelocity;
        cpi->m_internalSolverData = 0.0f;
        cpi->m_internalDataA = cp.m_normal.w;
    }
    return id;
}
