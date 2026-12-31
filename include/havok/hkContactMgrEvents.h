#pragma once

// Event records that the contact managers (hkSimpleConstraintContactMgr, hkReportContactMgr) hand to the world and
// entity contact callbacks.

#include <havok/hkBase.h>
#include <havok/hkCollidable.h>
#include <havok/hkContactPoint.h>
#include <havok/hkContactPointMaterial.h>
#include <havok/hkDynamicsContactMgr.h>
#include <havok/hkEntity.h>
#include <havok/hkProcessCollisionOutput.h>

// Event handed to the contact point added callbacks (0x2C bytes on the stack). HYPOTHESIS: the names (the TOI
// form is hkContactPointAddedEvent in hkEntityCallbackUtil.h).
struct hkManifoldContactPointAddedEvent {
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

    hkManifoldContactPointAddedEvent(hkContactMgr* contactMgr, const hkCdBody& bodyA, const hkCdBody& bodyB,
                                     const hkGskCache* gskCache, hkContactPoint& contactPoint,
                                     hkContactPointMaterial* material, hkReal projectedVelocity, u16 contactPointId) {
        m_bodyA = &bodyA;
        m_bodyB = &bodyB;
        m_type = 1;
        m_contactPoint = &contactPoint;
        m_gskCache = gskCache;
        m_material = material;
        m_projectedVelocity = projectedVelocity;
        m_contactMgr = contactMgr;
        m_status = 0;
        m_contactPointId = contactPointId;
        m_nextProcessCallbackDelay = 0;
    }
};

// Event handed to the world and entity contact-removed callbacks (0x18 bytes on the stack). HYPOTHESIS: layout
// beyond the stores made here; the callback symbols type it as ContactPointEvent / hkCollisionEventRemoved.
struct hkContactPointRemovedEvent {
    hkContactPointId m_contactPointId;      // 0x00
    hkContactPointMaterial* m_material;     // 0x04
    hkEntity* m_entityA;                    // 0x08
    hkEntity* m_entityB;                    // 0x0C
    void* unk10;                            // 0x10
    hkContactMgr* m_contactMgr;             // 0x14

    hkContactPointRemovedEvent(hkContactPointId id, hkContactPointMaterial* material, hkEntity* a, hkEntity* b,
                               hkContactMgr* mgr)
        : m_contactPointId(id), m_material(material), m_entityA(a), m_entityB(b), m_contactMgr(mgr) {}
};

// Event handed to the contact-confirmed callbacks (0x24 bytes on the stack). HYPOTHESIS: layout beyond the stores.
struct hkContactPointConfirmedEvent {
    const hkCollidable* m_collidableA;     // 0x00
    const hkCollidable* m_collidableB;     // 0x04
    void* unk08;                           // 0x08
    const hkContactPoint* m_contactPoint;  // 0x0C
    hkContactPointMaterial* m_material;    // 0x10
    hkReal m_rotateNormal;                 // 0x14
    hkReal m_projectedVelocity;            // 0x18
    void* unk1C;                           // 0x1C
    void* unk20;                           // 0x20

    hkContactPointConfirmedEvent(const hkCollidable* a, const hkCollidable* b, const hkContactPoint* cp,
                                 hkContactPointMaterial* material, hkReal rotateNormal, hkReal projectedVelocity)
        : m_collidableA(a), m_collidableB(b), m_contactPoint(cp), m_material(material), m_rotateNormal(rotateNormal),
          m_projectedVelocity(projectedVelocity), unk1C(0), unk20(0) {}
};

// View of the continuous simulation's toi record as read here (0x40 bytes). HYPOTHESIS: names.
struct hkToiEventView {
    hkReal m_time;                       // 0x00
    hkEntity* m_entities[2];             // 0x04
    hkReal m_seperatingVelocity;         // 0x0C
    hkContactPointMaterial m_material;   // 0x10
    void* unk18;                         // 0x18
    hkContactPoint m_contactPoint;       // 0x20
};

// Event handed to the contact process callbacks (0x414 bytes on the stack): the properties of every contact point
// of the agent output (none in the report manager). HYPOTHESIS: the names (Havok's hkContactProcessEvent); 0x08 is not written here.
struct hkContactProcessEvent {
    const hkCollidable* m_collidableA;                         // 0x000
    const hkCollidable* m_collidableB;                         // 0x004
    void* unk08;                                               // 0x008
    hkProcessCollisionOutput* m_collisionData;                 // 0x00C
    hkContactPointProperties* m_contactPointProperties[256];   // 0x010
    hkContactMgr* m_internalContactMgr;        // 0x410

    hkContactProcessEvent(hkContactMgr* mgr, const hkCollidable* a, const hkCollidable* b,
                          hkProcessCollisionOutput* data)
        : m_collidableA(a), m_collidableB(b), m_collisionData(data), m_internalContactMgr(mgr) {}
};

// Entity owning a collidable, or 0 for other owner types (broad phase type 1 = entity). HYPOTHESIS: name.
static inline hkEntity* hkGetEntityOfCollidable(const hkCollidable& c) {
    if (c.m_broadPhaseHandle.m_type == 1) {
        return (hkEntity*)((const char*)&c + c.m_ownerOffset);
    }
    return 0;
}
