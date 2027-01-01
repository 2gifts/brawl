#pragma once

#include <havok/hkDynamicsContactMgr.h>
#include <havok/hkCollidable.h>
#include <havok/hkMemory.h>

struct hkWorld;

// Contact manager that reports contact points to the owners of two collidables (0x18 bytes).
// Layout from the constructor and the factory in hkReportContactMgr.cpp.
struct hkReportContactMgr : hkDynamicsContactMgr {
    HK_DECLARE_REF_ALLOCATOR(0x20)

    hkWorld* m_world;      // 0x08 (copied from the factory)
    const void* m_ownerA; // 0x0C: owner object of the first collidable
    const void* m_ownerB; // 0x10: owner object of the second collidable
    s16 m_skipNextNprocessCallbacks; // 0x14: smaller of the two entities' process contact callback delays

    hkReportContactMgr(hkWorld* world, const void* ownerA, const void* ownerB);
    virtual ~hkReportContactMgr();
    virtual u16 addContactPoint(const hkCdBody& a, const hkCdBody& b, const hkProcessCollisionInput& input,
                                hkProcessCollisionOutput& output, const hkGskCache* cache, hkContactPoint& cp);
    virtual hkResult reserveContactPoints(int numPoints) {
        return 0;
    }
    virtual void removeContactPoint(u16 contactPointId);
    virtual void processContact(const hkCollidable& a, const hkCollidable& b, const hkProcessCollisionInput& input,
                                hkProcessCollisionOutput& output);
    virtual void cleanup() {
        delete this;
    }
    virtual int addToi(const hkCdBody& a, const hkCdBody& b, const hkProcessCollisionInput& input,
                       hkProcessCollisionOutput& output, hkReal toi, hkContactPoint& cp, hkReal& projectedVelocity,
                       hkContactPointMaterial& materialOut);
    virtual void removeToi(const hkCollidable& a, const hkCollidable& b, hkContactPointMaterial& material);
    virtual void processToi(void* toiEvent, hkReal rotateNormal, void* entitiesOut);
    virtual int getType() const {
        return 1;
    }

    // Factory that creates a hkReportContactMgr for a pair of collidables (0x0C bytes).
    struct Factory : hkContactMgrFactory {
        HK_DECLARE_REF_ALLOCATOR(0x20)

        hkWorld* m_factoryWorld; // 0x08

        Factory(hkWorld* world);
        virtual hkContactMgr* createContactMgr(const hkCollidable& a, const hkCollidable& b,
                                               const hkCollisionInput& input);
    };
};
