// BYTES: processCollision calls the accessors out of line. Defer the last group of
// definitions so MWCC emits them in call order after the body and transform accessors.
#define HK_BV_TREE_STREAM_AGENT_DEFER_INLINES
#include <havok/hkAgentMachineUtil.h>
#include <havok/hkBvTreeStreamAgent.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkSymmetricAgentProcessCollision.h>
#include <havok/hkBvTreeAgent.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeType.h>
#include <havok/hkBvAgent.h>
#include <havok/hkBvTreeShape.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkMotionState.h>
#include <havok/hkSweptTransformUtil.h>
#include <havok/hkAlgorithm.h>
#include <havok/hkMoppAgent.h>

// HYPOTHESIS: the invalid shape key (0xFFFFFFFF), appended as the end marker of the sorted hit list.
extern "C" const u32 lbl_8059EF58;

// BYTES: the factories call this constructor, so it must not be auto-inlined into them; `dont_inline` would also stop
// the hkCollisionAgent constructor from being inlined here. m_list is an inplace array (its storage is addressed from
// the array's own this).
#pragma push
#pragma auto_inline off
hkBvTreeStreamAgent::hkBvTreeStreamAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                         hkContactMgr* contactMgr)
    : hkCollisionAgent((int)contactMgr) {
    // BYTES: a dead hkSimdReal copy of the input tolerance turns on the no-dead-store mode (see TIPS).
    hkSimdReal tolerance = input.getTolerance();
    unkC = (int)input.m_dispatcher;
    unk10[3] = 0.0f;
    unk10[2] = 0.0f;
    unk10[1] = 0.0f;
    unk10[0] = 0.0f;
    unk10[7] = 0.0f;
    unk10[6] = 0.0f;
    unk10[5] = 0.0f;
    unk10[4] = 0.0f;
    hkAgent1nMachine_Create(m_list);
}
#pragma pop

// Registers the agent for BV tree x convex pairs in both orders.
void hkBvTreeStreamAgent::registerAgent(void* dispatcher) {
    hkAgentFuncs reg;
    reg.create = (hkAgentFunc)&hkBvTreeStreamAgent::createBvTreeShapeAgent;
    reg.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetPenetrations;
    reg.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetClosestPoints;
    reg.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticLinearCast;
    reg.symmetricA = true;
    reg.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&reg, HK_SHAPE_BV_TREE, HK_SHAPE_CONVEX);
    hkAgentFuncs rev;
    rev.create = (hkAgentFunc)&hkBvTreeStreamAgent::createShapeBvAgent;
    rev.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    rev.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    rev.staticLinearCast = (hkAgentFunc)hkBvTreeAgent::staticLinearCast;
    rev.symmetricA = false;
    rev.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&rev, HK_SHAPE_CONVEX, HK_SHAPE_BV_TREE);
}

// Registers the agent for BV tree x convex list pairs in both orders.
void hkBvTreeStreamAgent::registerConvexListAgent(void* dispatcher) {
    hkAgentFuncs reg;
    reg.create = (hkAgentFunc)&hkBvTreeStreamAgent::createBvTreeShapeAgent;
    reg.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetPenetrations;
    reg.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetClosestPoints;
    reg.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticLinearCast;
    reg.symmetricA = true;
    reg.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&reg, HK_SHAPE_BV_TREE, HK_SHAPE_CONVEX_LIST);
    hkAgentFuncs reverseReg;
    reverseReg.create = (hkAgentFunc)&hkBvTreeStreamAgent::createShapeBvAgent;
    reverseReg.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    reverseReg.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    reverseReg.staticLinearCast = (hkAgentFunc)hkBvTreeAgent::staticLinearCast;
    reverseReg.symmetricA = false;
    reverseReg.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&reverseReg, HK_SHAPE_CONVEX_LIST, HK_SHAPE_BV_TREE);
}

// Registers the agent for BV tree x multi ray pairs in both orders.
void hkBvTreeStreamAgent::registerMultiRayAgent(void* dispatcher) {
    hkAgentFuncs regAB;
    regAB.create = (hkAgentFunc)&hkBvTreeStreamAgent::createBvTreeShapeAgent;
    regAB.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetPenetrations;
    regAB.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticGetClosestPoints;
    regAB.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkBvTreeAgent>::staticLinearCast;
    regAB.symmetricA = true;
    regAB.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&regAB, HK_SHAPE_BV_TREE, HK_SHAPE_MULTI_RAY);
    hkAgentFuncs regBA;
    regBA.create = (hkAgentFunc)&hkBvTreeStreamAgent::createShapeBvAgent;
    regBA.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    regBA.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    regBA.staticLinearCast = (hkAgentFunc)hkBvTreeAgent::staticLinearCast;
    regBA.symmetricA = false;
    regBA.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&regBA, HK_SHAPE_MULTI_RAY, HK_SHAPE_BV_TREE);
}

hkBvTreeStreamAgent* hkBvTreeStreamAgent::createBvTreeShapeAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                                 hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkSymmetricAgent<hkBvTreeStreamAgent>(bodyB, bodyA, input, contactMgr);
}

hkBvTreeStreamAgent::~hkBvTreeStreamAgent() {}

hkBvTreeStreamAgent* hkBvTreeStreamAgent::createShapeBvAgent(const hkCdBody& bodyA, const hkCdBody& bodyB,
                                                             hkCollisionInput& input, hkContactMgr* contactMgr) {
    return new hkBvTreeStreamAgent(bodyA, bodyB, input, contactMgr);
}

// BYTES: the symmetric wrappers call these forwarders; without the pragma they are inlined there.
#pragma push
#pragma auto_inline off
void hkBvTreeStreamAgent::getPenetrations(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* d) {
    hkBvTreeAgent::staticGetPenetrations(a, b, c, d);
}

void hkBvTreeStreamAgent::getClosestPoints(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c, void* d) {
    hkBvTreeAgent::staticGetClosestPoints(a, b, c, d);
}
#pragma pop

// BYTES: the symmetric linear cast calls this forwarder; without the pragma it is inlined there.
#pragma push
#pragma auto_inline off
void hkBvTreeStreamAgent::linearCast(const hkCdBody& a, const hkCdBody& b, hkLinearCastCollisionInput& c, void* d, void* e) {
    hkBvTreeAgent::staticLinearCast(a, b, c, d, e);
}
#pragma pop

void hkBvTreeStreamAgent::cleanup() {
    hkAgent1nMachine_Destroy(m_list, (hkCollisionDispatcher*)unkC, (hkContactMgr*)unk8);
    delete this;
}

// BYTES: the whole function is compiled without inlining; every accessor (stream, body, array, memory) is a call to
// its out-of-line copy, which follow the function in the image.
#pragma push
#pragma dont_inline on
// Queries B's tree with A's aabb swept over the step and hands the sorted hit keys (ended by the invalid key) to the
// agent track, which keeps one child agent per hit. When the cached aabb still covers A the track only reruns its
// agents. Gives up for this step when the track might need more sectors (0x200 bytes each, one per four keys) than
// the memory has left, flagging the memory as out of memory.
void hkBvTreeStreamAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                           void* output) {
    HK_TIMER_BEGIN_LIST_ACCESSORS("BvTree3", "QueryTree");
    hkAgent3ProcessInput in3;
    {
        in3.m_bodyA = &bodyA;
        in3.m_bodyB = &bodyB;
        in3.m_contactMgr = (hkContactMgr*)unk8;
        in3.m_input = &input;
        const hkMotionState* msA = bodyA.getMotionState();
        const hkMotionState* msB = bodyB.getMotionState();
        hkSweptTransformUtil::calcTimInfo(*msA, *msB, input.m_stepInfo.m_deltaTime, in3.m_linearTimInfo);
        in3.m_aTb.setMulInverseMul(msA->getTransform(), msB->getTransform());
    }
    hkInplaceArray<u32, 128> hitList;
    hitList.pushBackUnchecked(lbl_8059EF58);
    hkTransform bTa;
    bTa.setInverse(in3.m_aTb);
    int cached = hkBvTreeAgent::calcAabbAndQueryTree(bodyA, bodyB, bTa, in3.m_linearTimInfo, input, (hkAabb*)unk10,
                                                     hitList);
    HK_TIMER_SPLIT_LIST_ACCESSORS("Narrow");
    if (cached == 0) {
        int memNeeded = (hitList.getSize() / 4 + 1 - m_list.m_sectors.getSize()) * 0x200;
        if (memNeeded > hkMemory::getInstance().getAvailableMemory()) {
            hkMemory::getInstance().unk4 = 1;
            return;
        }
        hkAlgorithm::quickSort(hitList.begin(), hitList.getSize());
        const hkShapeCollection* collection = ((const hkBvTreeShape*)bodyB.getShape())->getShapeCollection();
        hkAgent1nMachine_Process(m_list, in3, *collection, hitList.begin(), hitList.getSize(), *(hkProcessCollisionOutput*)output);
    } else {
        const hkShapeCollection* collection = ((const hkBvTreeShape*)bodyB.getShape())->getShapeCollection();
        hkAgent1nMachine_Process(m_list, in3, *collection, 0, 0, *(hkProcessCollisionOutput*)output);
    }
    HK_TIMER_END_LIST_ACCESSORS();
}
#pragma pop

// Out-of-line copies used by processCollision.
inline int hkMemory::getAvailableMemory() {
    hkMemory& m = getInstance();
    int used = m.m_stats[6] + m.m_stats[1];
    return m.unk8 <= used ? 0 : m.unk8 - used;
}
inline const hkShapeCollection* hkBvTreeShape::getShapeCollection() const { return m_collection; }
inline hkAgent3ProcessInput::hkAgent3ProcessInput() {}

template <typename T, int N>
inline hkInplaceArray<T, N>::hkInplaceArray(int size) : hkArray<T>(m_storage, size, N) {}
template <typename T>
inline void hkArray<T>::pushBackUnchecked(const T& t) {
    ((T*)m_data)[m_size++] = t;
}
template <typename T>
inline int hkArray<T>::getSize() const {
    return m_size;
}
template <typename T>
inline T* hkArray<T>::begin() const {
    return (T*)m_data;
}

template hkInplaceArray<u32, 128>::hkInplaceArray(int size);
template void hkArray<u32>::pushBackUnchecked(const u32& t);
template int hkArray<u32>::getSize() const;
template int hkArray<hkAgent1nTrack::SectorDirEntry>::getSize() const;
template u32* hkArray<u32>::begin() const;

void hkBvTreeStreamAgent::updateShapeCollectionFilter(const hkCdBody& a, const hkCdBody& b, hkCollisionInput& c) {
    const hkBvTreeShape* inner = static_cast<const hkBvTreeShape*>(b.getShape());
    unk10[3] = 0.0f;
    unk10[2] = 0.0f;
    unk10[1] = 0.0f;
    unk10[0] = 0.0f;
    unk10[7] = 0.0f;
    unk10[6] = 0.0f;
    unk10[5] = 0.0f;
    unk10[4] = 0.0f;
    const hkShapeCollection* collection = inner->getShapeCollection();
    hkAgent1nVisitorInput vin;
    vin.m_bodyA = &a;
    vin.m_bodyB = &b;
    vin.m_input = &c;
    vin.m_contactMgr = (hkContactMgr*)unk8;
    vin.m_collection = collection;
    hkAgent1nMachine_UpdateShapeCollectionFilter(m_list, vin);
}

// Both forward the list to hkAgent1nMachine (map names hkAgent1nMachine_InvalidateTim / _WarpTime).
void hkBvTreeStreamAgent::invalidateTim(void* arg) {
    hkAgent1nMachine_InvalidateTim(m_list, *(hkCollisionInput*)arg);
}

void hkBvTreeStreamAgent::warpTime(float t0, float t1, void* arg) {
    hkAgent1nMachine_WarpTime(m_list, t0, t1, *(hkCollisionInput*)arg);
}

// Statistics collector slots used here (local view, as in hkBvTreeAgent.cpp). HYPOTHESIS: names.
struct hkStatisticsCollectorIface {
    virtual void unk08();
    virtual void addObject(const char* name, int type, const void* object);                      // 0x0C
    virtual void addArray(const char* name, int type, const void* data, int size, int capacity); // 0x10

    // An array's storage, counted only when the array owns it (the name is computed before the ownership test).
    template <typename T>
    void addArray(const char* name, int type, const hkArray<T>& array) {
        if ((array.m_capacityAndFlags & hkArrayBase::DONT_DEALLOCATE_FLAG) == 0) {
            addArray(name, type, array.m_data, array.m_size * sizeof(T),
                     (array.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * sizeof(T));
        }
    }
};

// The agent, its sector directory (when it owns its storage) and the track's agents.
void hkBvTreeStreamAgent::calcStatistics(hkStatisticsCollector* collector) const {
    ((hkStatisticsCollectorIface*)collector)->addObject("BvTreeAgt3", 8, this);
    ((hkStatisticsCollectorIface*)collector)->addArray("SectorPtrs", 8, m_list.m_sectors);
    hkAgentMachineUtil::calc1nStatistics(m_list, collector);
}

// BYTES: instantiate the symmetric wrappers before the MOPP registration, including
// the deleting destructor for the symmetric stream agent.
template void hkSymmetricAgent<hkBvTreeStreamAgent>::linearCast(
    const hkCdBody&, const hkCdBody&, hkLinearCastCollisionInput&, void*, void*);
template void hkSymmetricAgentLinearCast<hkBvTreeStreamAgent>::getPenetrations(
    const hkCdBody&, const hkCdBody&, hkCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkBvTreeStreamAgent>::getClosestPoints(
    const hkCdBody&, const hkCdBody&, hkCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkBvTreeStreamAgent>::processCollision(
    const hkCdBody&, const hkCdBody&, hkProcessCollisionInput&, void*);
template void hkSymmetricAgentLinearCast<hkBvTreeStreamAgent>::updateShapeCollectionFilter(
    const hkCdBody&, const hkCdBody&, hkCollisionInput&);
template <>
hkSymmetricAgent<hkBvTreeStreamAgent>::~hkSymmetricAgent() {}

// Registers the stream agent for MOPP x convex pairs in both orders (the MOPP agent's queries) and the MOPP agent for
// MOPP x MOPP pairs.
void hkMoppBvTreeStreamAgent::registerAgent(void* dispatcher) {
    hkAgentFuncs moppConvex;
    moppConvex.create = (hkAgentFunc)&hkBvTreeStreamAgent::createBvTreeShapeAgent;
    moppConvex.staticGetPenetrations = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMoppAgent>::staticGetPenetrations;
    moppConvex.staticGetClosestPoints = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMoppAgent>::staticGetClosestPoints;
    moppConvex.staticLinearCast = (hkAgentFunc)hkSymmetricAgentLinearCast<hkMoppAgent>::staticLinearCast;
    moppConvex.symmetricA = true;
    moppConvex.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&moppConvex, HK_SHAPE_MOPP, HK_SHAPE_CONVEX);
    hkAgentFuncs convexMopp;
    convexMopp.create = (hkAgentFunc)&hkBvTreeStreamAgent::createShapeBvAgent;
    convexMopp.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    convexMopp.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    convexMopp.staticLinearCast = (hkAgentFunc)hkMoppAgent::staticLinearCast;
    convexMopp.symmetricA = false;
    convexMopp.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&convexMopp, HK_SHAPE_CONVEX, HK_SHAPE_MOPP);
    hkAgentFuncs moppMopp;
    moppMopp.create = (hkAgentFunc)&hkMoppAgent::createBvBvAgent;
    moppMopp.staticGetPenetrations = (hkAgentFunc)hkBvTreeAgent::staticGetPenetrations;
    moppMopp.staticGetClosestPoints = (hkAgentFunc)hkBvTreeAgent::staticGetClosestPoints;
    moppMopp.staticLinearCast = (hkAgentFunc)hkMoppAgent::staticLinearCast;
    moppMopp.symmetricA = false;
    moppMopp.symmetricB = true;
    ((hkCollisionDispatcher*)dispatcher)->registerCollisionAgent(&moppMopp, HK_SHAPE_MOPP, HK_SHAPE_MOPP);
}
