#pragma once

#include <havok/hkBase.h>

struct hkWorld;
struct hkBroadPhaseHandlePair;

// The collision handlers own the vtables. Both deleting destructors are defined in hkWorld.cpp.
struct hkEntityEntityBroadPhaseListener : hkReferencedObject {
    HK_DECLARE_REF_ALLOCATOR(0x1f)

    hkEntityEntityBroadPhaseListener(hkWorld* world);
    virtual void addCollisionPair(hkBroadPhaseHandlePair& pair);
    virtual ~hkEntityEntityBroadPhaseListener();
    virtual void removeCollisionPair(hkBroadPhaseHandlePair& pair);

    hkWorld* m_world; // 0x08
};

struct hkBroadPhaseBorderListener : hkReferencedObject {
    HK_DECLARE_REF_ALLOCATOR(0x1f)

    virtual void addCollisionPair(hkBroadPhaseHandlePair& pair);
    virtual ~hkBroadPhaseBorderListener();
    virtual void removeCollisionPair(hkBroadPhaseHandlePair& pair);
};
