// Havok translation unit hkBroadPhaseBorderListener.o (main.dol 0x802F3290-0x802F3420).
// The broad-phase listener hkWorld creates for its border phantoms (vtable at 0x80488690); its deleting destructor sits in hkWorld.o.

#include <types.h>
#include <havok/hkWorld.h>
#include <havok/hkLinkedCollidable.h>
#include <havok/hkBroadPhase.h>
#include <havok/hkBroadPhaseListeners.h>
#include <havok/hkPhantom.h>

// Collidable owning a typed broad-phase handle (the handle keeps a signed byte offset back to it).
static inline hkLinkedCollidable* collidableOfHandle(hkTypedBroadPhaseHandle* handle) {
    return (hkLinkedCollidable*)((char*)handle + handle->m_ownerOffset);
}

// Broad-phase type of the border phantoms (hkWorldObject's types: entity 1, phantom 2, border 3).
enum {
    HK_BROAD_PHASE_BORDER_ID = 3,
};

static inline hkPhantom* phantomOfCollidable(hkCollidable* collidable) {
    return (hkPhantom*)((char*)collidable + collidable->m_ownerOffset);
}

void hkBroadPhaseBorderListener::addCollisionPair(hkBroadPhaseHandlePair& pair) {
    if (pair.m_a->m_type == HK_BROAD_PHASE_BORDER_ID && pair.m_b->m_type == HK_BROAD_PHASE_BORDER_ID) {
        return;
    }
    if (pair.m_a->m_type == HK_BROAD_PHASE_BORDER_ID) {
        hkCollidable* collA = collidableOfHandle(pair.m_a);
        phantomOfCollidable(collA)->addOverlappingCollidable(collidableOfHandle(pair.m_b));
    }
    // BYTES: the type test goes through a const view (the handle is loaded again for the call).
    if (((const hkBroadPhaseHandlePair&)pair).m_b->m_type == HK_BROAD_PHASE_BORDER_ID) {
        hkLinkedCollidable* collA = collidableOfHandle(pair.m_a);
        hkLinkedCollidable* collB = collidableOfHandle(pair.m_b);
        phantomOfCollidable(collB)->addOverlappingCollidable(collA);
    }
}

void hkBroadPhaseBorderListener::removeCollisionPair(hkBroadPhaseHandlePair& pair) {
    if (pair.m_a->m_type == HK_BROAD_PHASE_BORDER_ID && pair.m_b->m_type == HK_BROAD_PHASE_BORDER_ID) {
        return;
    }
    if (pair.m_a->m_type == HK_BROAD_PHASE_BORDER_ID) {
        hkCollidable* collA = collidableOfHandle(pair.m_a);
        phantomOfCollidable(collA)->removeOverlappingCollidable(collidableOfHandle(pair.m_b));
    }
    // BYTES: the type test goes through a const view (the handle is loaded again for the call).
    if (((const hkBroadPhaseHandlePair&)pair).m_b->m_type == HK_BROAD_PHASE_BORDER_ID) {
        hkLinkedCollidable* collA = collidableOfHandle(pair.m_a);
        hkLinkedCollidable* collB = collidableOfHandle(pair.m_b);
        phantomOfCollidable(collB)->removeOverlappingCollidable(collA);
    }
}
