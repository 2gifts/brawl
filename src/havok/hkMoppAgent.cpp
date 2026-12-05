// Havok translation unit hkMoppAgent.o (main.dol 0x802A8E1C-0x802A99B0).
// Not yet decompiled. Functions in address order:
//   0x802A8E1C    60  __ct
//   0x802A8E58   248  registerAgent
//   0x802A8F50   212  createBvBvAgent
//   0x802A9024   156  __dt
//   0x802A90C0   640  staticLinearCast
//   0x802A9380   352  linearCast
//   0x802A94E0    72  getPenetrations
//   0x802A9528    72  staticGetPenetrations
//   0x802A9570    72  getClosestPoints
//   0x802A95B8    72  staticGetClosestPoints
//   0x802A9600   352  staticLinearCast
//   0x802A9760   412  processCollision
//   0x802A98FC    16  updateShapeCollectionFilter
//   0x802A990C   164  __dt

#include <havok/hkMoppAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkMoppBvTreeShape.h>
#include <havok/hkSymmetricAgentProcessCollision.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkMoppAabbCastVirtualMachine.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkAabb.h>
#include <havok/hkTransform.h>

hkMoppAgent::hkMoppAgent(hkContactMgr* contactMgr) : hkBvTreeAgent(contactMgr) {}

// TODO: cleanup (shape from jj-link/brawl fn_802A8E58)
// MOPP x anything in both orders, and MOPP x MOPP (shape type 24; -1 is every type).
void hkMoppAgent::registerAgent(hkCollisionDispatcher* dispatcher) {
    hkAgentFuncs af;
    af.create = (hkAgentFunc)&hkBvTreeAgent::createBvTreeShapeAgent;
    af.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast_11hkMoppAgent::staticGetPenetrations;
    af.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast_11hkMoppAgent::staticGetClosestPoints;
    af.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast_11hkMoppAgent::staticLinearCast;
    af.symmetricA = true;
    af.symmetricB = false;
    dispatcher->registerCollisionAgent(&af, 0x18, -1);
    hkAgentFuncs bf;
    bf.create = (hkAgentFunc)&hkBvTreeAgent::createShapeBvAgent;
    bf.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    bf.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    bf.staticLinearCast = (hkAgentFunc)hkMoppAgent::staticLinearCast;
    bf.symmetricA = false;
    bf.symmetricB = false;
    dispatcher->registerCollisionAgent(&bf, -1, 0x18);
    hkAgentFuncs cf;
    cf.create = (hkAgentFunc)&hkMoppAgent::createBvBvAgent;
    cf.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    cf.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    cf.staticLinearCast = (hkAgentFunc)hkMoppAgent::staticLinearCast;
    cf.symmetricA = false;
    cf.symmetricB = true;
    dispatcher->registerCollisionAgent(&cf, 0x18, 0x18);
}

// The tree with the smaller MOPP code is walked as the shape side.
hkCollisionAgent* hkMoppAgent::createBvBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                               hkContactMgr* contactMgr) {
    const hkMoppBvTreeShape* treeA = static_cast<const hkMoppBvTreeShape*>(bodyA.getShape());
    const hkMoppBvTreeShape* treeB = static_cast<const hkMoppBvTreeShape*>(bodyB.getShape());
    int sizeA = treeA->getMoppCode()->m_data.getSize();
    int sizeB = treeB->getMoppCode()->m_data.getSize();
    if (sizeA < sizeB) {
        return new hkMoppAgent(contactMgr);
    }
    return new hkSymmetricAgentLinearCast_11hkMoppAgent(contactMgr);
}

// The cast body's box in the MOPP body's space, swept along the path: one AABB cast through the tree.
// TODO: clean up: 99.56%; the timer brackets colour the stream base / end / limit as r10/r9/r8 instead of r9/r8/r10
// (the unsolved static-query timer rotation, see PARKED.md).
void hkMoppAgent::staticLinearCast(const hkCdBody& bodyA, const hkCdBody& bodyB, hkLinearCastCollisionInput& input,
                                   void* target, void* startTarget) {
    HK_TIMER_BEGIN_DECL("Mopp");
    hkTransform bTa;
    hkMoppAabbCast::AabbCastInput ai;
    bTa.setMulInverseMul(bodyB.getTransform(), bodyA.getTransform());
    hkAabb aabb;
    bodyA.m_shape->getAabb(bTa, input.unk8, aabb);
    hkVector4 path;
    path.setRotatedInverseDir(bodyB.getTransform().m_rotation, input.m_path);
    ai.m_castBody = &bodyA;
    ai.m_moppBody = &bodyB;
    hkSimdReal half = 0.5f;
    // BYTES: setInterpolate4 spelled out with the complement as an hkSimdReal (a helper function or the
    // hkVector4 inline score 79%).
    {
        hkVector4& f = ai.m_from;
        const hkVector4& a = aabb.m_min;
        const hkVector4& b = aabb.m_max;
        hkSimdReal s = 1.0f - half;
        f.x = s * a.x + half * b.x; f.y = s * a.y + half * b.y; f.z = s * a.z + half * b.z; f.w = s * a.w + half * b.w;
    }
    ai.m_to.setAdd4(ai.m_from, path);
    ai.m_halfExtents.setSub4(aabb.m_max, aabb.m_min);
    ai.m_halfExtents.mul4(half);
    hkVector4 tol4;
    tol4.setAll(input.unk8);
    ai.m_halfExtents.add4(tol4);
    ai.m_collisionInput = &input;
    hkMoppAabbCast::AabbCastVirtualMachine machine;
    hkMoppAabbCast::fn_80322590(&machine, ai, target, startTarget);
    HK_TIMER_END();
}

void hkSymmetricAgentLinearCast_11hkMoppAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrap(target);
    hkMoppAgent::getPenetrations(b, a, c, &wrap);
}

void hkSymmetricAgentLinearCast_11hkMoppAgent::staticGetPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipBodyCollector wrap(target);
    hkMoppAgent::staticGetPenetrations(b, a, c, &wrap);
}

void hkSymmetricAgentLinearCast_11hkMoppAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrap(target);
    hkMoppAgent::getClosestPoints(b, a, c, &wrap);
}

void hkSymmetricAgentLinearCast_11hkMoppAgent::staticGetClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* target) {
    hkSymmetricAgentFlipCollector wrap(target);
    hkMoppAgent::staticGetClosestPoints(b, a, c, &wrap);
}

void hkSymmetricAgentLinearCast_11hkMoppAgent::updateShapeCollectionFilter(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c) {
    hkMoppAgent::updateShapeCollectionFilter(b, a, c);
}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgent_11hkMoppAgent_::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkBvTreeAgent::linearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkBvTreeAgent::linearCast(b, a, flippedInput, &flipped, 0);
    }
}

// The linear cast with the bodies swapped: the path is negated and each collector is wrapped in one that turns
// the points back.
void hkSymmetricAgentLinearCast_11hkMoppAgent::staticLinearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* target, void* d) {
    const hkLinearCastCollisionInput& input = c;
    hkLinearCastCollisionInput flippedInput = input;
    flippedInput.m_path.setNeg4(input.m_path);
    hkSymmetricAgentFlipCastCollector flipped(input.m_path, target);
    if (d != 0) {
        hkSymmetricAgentFlipCastCollector flippedStart(input.m_path, d);
        hkMoppAgent::staticLinearCast(b, a, flippedInput, &flipped, &flippedStart);
    } else {
        hkMoppAgent::staticLinearCast(b, a, flippedInput, &flipped, 0);
    }
}

void hkSymmetricAgentLinearCast_11hkMoppAgent::processCollision(const hkCdBody& a, const hkCdBody& b, hkProcessCollisionInput& c, void* d) {
    hkSymmetricAgent_processCollision<hkMoppAgent>(this, a, b, c, d);
}

// fn_802A990C: body from https://github.com/jj-link/brawl src/havok/fn_802A990C.cpp (namespaced; memory singletons rebound to our names).
#include <types.h>
#include <havok/hkMemory.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkArray.h>
namespace jj_fn_802A990C {
class SoHeapAllocator {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void free(void*, unsigned short, int);
};


struct Array {
    void* data;
    int size;
    unsigned int raw;

    bool isOwned() const {
        return (raw & 0x80000000) == 0;
    }

    void dealloc() {
        hkThreadMemory::s_instance->deallocateChunk(data, (raw & 0x3FFFFFFF) * 0xC, 0x15);
    }
};

struct Obj {
    void* vtable;
    unsigned short type;
    unsigned short pad;
    int f8;
    Array array;
};

// TODO: cleanup (shape from jj-link/brawl fn_802A990C)
extern "C" Obj* fn_802A990C(Obj* self, int flag) {
    if (self) {
        if (self && self && self && (unsigned)self + 0xC != 0 &&
            self->array.isOwned()) {
            self->array.dealloc();
        }

        if (flag > 0) {
            ((SoHeapAllocator*)hkMemory::s_instance)->free(self, self->type, 0x1D);
        }
    }

    return self;
}
} // namespace jj_fn_802A990C
