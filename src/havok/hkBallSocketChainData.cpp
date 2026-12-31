// Havok translation unit hkBallSocketChainData.o (main.dol 0x802DA49C-0x802DAA68).
// Functions in address order:
//   0x802DA49C    52  finishLoadedObjecthkBallSocketChainData
//   0x802DA4D0    20  cleanupLoadedObjecthkBallSocketChainData
//   0x802DA4E4    72  getVtablehkBallSocketChainData
//   0x802DA52C    88  __ct
//   0x802DA584   148  __dt
//   0x802DA618     8  getType
//   0x802DA620   100  getConstraintInfo
//   0x802DA684    56  getRuntimeInfo
//   0x802DA6BC   940  buildJacobian

// MATCH-ONLY: Load pivot components in x, y, z order in both transforms.
#define HK_TRANSFORM_POS_LOAD_XYZ
#include <havok/hkBallSocketChainData.h>

void hkBallSocketChainData::finishLoadedObjecthkBallSocketChainData(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkBallSocketChainData(flag);
}

// Called out of line by the class registration at the end of the unit.
#pragma push
#pragma auto_inline off
const void* hkBallSocketChainData::getVtablehkBallSocketChainData() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x40] __attribute__((aligned(16)));
    ::new (buf) hkBallSocketChainData(flag);
    return *(const void**)buf;
}
#pragma pop

hkBallSocketChainData::hkBallSocketChainData(hkFinishLoadedObjectFlag flag) : hkConstraintData(flag), m_chain(flag) {
    m_bridgeAtom.init(m_bridgeAtom.m_constraintData);
    m_bridgeAtom.init(this);
}

hkBallSocketChainData::~hkBallSocketChainData() {
}

void cleanupLoadedObjecthkBallSocketChainData(hkBallSocketChainData* self) {
    ((hkBaseObject*)self)->~hkBaseObject();
}

int hkBallSocketChainData::getType() const {
    return 101; // CONSTRAINT_TYPE_BALL_SOCKET_CHAIN
}

// Chain info block: six words. HYPOTHESIS: unk10 points at the chain header block (this + 0xC, 0xC bytes long).
void hkBallSocketChainData::getConstraintInfo(hkConstraintInfo* info) const {
    ((hkConstraintInfoWithAtoms*)info)->unk10 = (void*)&m_bridgeAtom;
    ((hkConstraintInfoWithAtoms*)info)->unk14 = (u32)((u8*)&m_chain - (u8*)&m_bridgeAtom);
    info->m_maxSizeOfJacobians = 0;
    info->m_sizeOfJacobians = 0;
    info->m_numSolverResults = 0;
    info->m_sizeOfSchemas = 0x18;
    // TODO: clean up: the aligned local turns copy propagation off (3 * n becomes the target's slwi/subf form),
    // and the separate += keep the two 0x90 * n terms from folding into 0x120 * n.
    s32 n __attribute__((aligned(16))) = m_chain.m_size;
    s32 m = n + 1;
    info->m_sizeOfSchemas = 4 * m + 0x28;
    info->m_sizeOfJacobians = 16 * m;
    info->m_sizeOfJacobians += 0x90 * n;
    info->m_sizeOfJacobians += 0x90 * n;
    info->m_numSolverResults = 3 * n;
}

void hkBallSocketChainData::getRuntimeInfo(hkBool wantRuntime, hkConstraintRuntimeInfo& infoOut) const {
    if (wantRuntime) {
        s32 n = m_chain.m_size;
        s32 t = 3 * n;
        infoOut.unk04 = t;
        infoOut.unk00 = t << 3;
    } else {
        infoOut.unk04 = 0;
        infoOut.unk00 = 0;
    }
}

// Not yet decompiled in this unit:
//   0x802DA49C    52  finishLoadedObjecthkBallSocketChainData
//   0x802DA4E4    72  getVtablehkBallSocketChainData
//   0x802DA52C    88  __ct
//   0x802DA584   148  __dt
//   0x802DA6BC   940  buildJacobian

#include <types.h>
#include <havok/hkMemory.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkArray.h>
namespace jj_fn_802DAA68 {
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
        hkThreadMemory::s_instance->deallocateChunk(data, raw << 2, 0x15);
    }

    ~Array() {
        if (isOwned())
            dealloc();
    }
};

// TODO: cleanup (shape from jj-link/brawl fn_802DAA68)
extern "C" Array* fn_802DAA68(Array* arg1, int arg2) {
    if (arg1) {
        if (arg1) {
            if (arg1->isOwned())
                arg1->dealloc();
        }
        if (arg2 > 0)
            ((SoHeapAllocator*)hkMemory::s_instance)->free(arg1, 0x8C, 0x15);
    }
    return arg1;
}
} // namespace jj_fn_802DAA68

#include <types.h>
#include <havok/hkBallSocketChainData.h>
void cleanupLoadedObjecthkBallSocketChainData(hkBallSocketChainData* self);
#include <havok/hkConstraintAtom.h>

// fn_802DAB08: body from https://github.com/jj-link/brawl src/havok/fn_802DAB08.cpp (namespaced).
namespace jj_fn_802DAB08 {
extern "C" {
    extern char lbl_804121D8[];
}

struct Holder {
    void* unk0;
    void* unk4;
    void* unk8;
    int unkC;
};

extern "C" Holder lbl_80532E40;

// TODO: cleanup (shape from jj-link/brawl fn_802DAB08)
extern "C" void fn_802DAB08() {
    int temp_r3;

    temp_r3 = (int)hkBallSocketChainData::getVtablehkBallSocketChainData();
    lbl_80532E40.unk0 = lbl_804121D8;
    lbl_80532E40.unk4 = (void*)hkBallSocketChainData::finishLoadedObjecthkBallSocketChainData;
    lbl_80532E40.unk8 = (void*)::cleanupLoadedObjecthkBallSocketChainData;
    lbl_80532E40.unkC = temp_r3;
}

__declspec(section ".ctors") extern void* const fn_802DAB08_ctor = (void*)fn_802DAB08;
} // namespace jj_fn_802DAB08

#include <havok/hkConstraintQueryIn.h>
#include <havok/hkConstraintChainInstance.h>
#include <havok/hkEntity.h>
#include <havok/hkTransform.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkVector4Util.h>

void hkBeginConstraints(const hkConstraintQueryIn& in, hkConstraintQueryOut& out, void* solverResults,
                        int solverResultStride);
void hkLoadVelocityAccumulators(const hkConstraintQueryIn& in);
extern "C" void fn_8028F1A8(const hkVector4& pivotA, const hkVector4& pivotB, const hkConstraintQueryIn& in,
                            hkConstraintQueryOut& out, hkReal maxAllowedErrorDistance);
// hkChainBuildJacobian.o: the chain's matrix rows over all links.
extern "C" void fn_8028FBC8(int numConstraints, const int* accumulatorOffsets, const char* accumulators,
                            hkJacobianElement* jacobians, const hkConstraintQueryIn& in, hkConstraintQueryOut& out,
                            hkReal tau, hkReal damping, hkReal cfm);

// Copies the query input member by member (the inlined copy constructor: floats as floats, the other members as
// words), as hkBuildJacobianFromAtoms.cpp does. TODO: clean up: shared copy.
static inline void hkChainCopyQueryIn(hkConstraintQueryIn& d, const hkConstraintQueryIn& s) {
    d.unk00.m_value = s.unk00.m_value;
    d.unk04.m_value = s.unk04.m_value;
    d.m_builderParam.m_value = s.m_builderParam.m_value;
    d.m_rhsParam.m_value = s.m_rhsParam.m_value;
    d.unk10.m_value = s.unk10.m_value;
    d.unk14.m_value = s.unk14.m_value;
    d.m_frictionScale.m_value = s.m_frictionScale.m_value;
    d.m_contactRhsScale.m_value = s.m_contactRhsScale.m_value;
    d.m_tau.m_value = s.m_tau.m_value;
    d.m_frictionRhsScale.m_value = s.m_frictionRhsScale.m_value;
    d.m_bodyA = s.m_bodyA;
    d.m_bodyB = s.m_bodyB;
    d.m_transformA = s.m_transformA;
    d.m_transformB = s.m_transformB;
    d.unk38.m_value = s.unk38.m_value;
    d.unk3C.m_value = s.unk3C.m_value;
    d.unk40 = s.unk40;
    d.unk44 = s.unk44;
    d.m_accumulatorAOffset = s.m_accumulatorAOffset;
    d.m_accumulatorBOffset = s.m_accumulatorBOffset;
    d.unk50 = s.unk50;
}

// HYPOTHESIS: an accumulator is stored as its byte offset from the island's first accumulator, in a one-word struct with
// a maker; the pushed word is then built apart from linkIn.m_bodyB. Both names are ours.
struct hkVelocityAccumulatorOffset {
    int m_offset;
};
static inline hkVelocityAccumulatorOffset hkMakeVelocityAccumulatorOffset(const hkVelocityAccumulator* base, const hkVelocityAccumulator* accumulator) {
    hkVelocityAccumulatorOffset result;
    result.m_offset = (const char*)accumulator - (const char*)base;
    return result;
}

// hkBallSocketChainData::buildJacobian: one stabilized ball-socket row triple per link (the schemas they write are
// dropped again), with the query rewritten for each pair of chained entities, then the chain solver's data over
// all links.
void hkBallSocketChainData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkBeginConstraints(in, out, in.unk44, 8);
    hkJacobianSchema* schemas = out.m_jacobianSchemas;

    hkConstraintQueryIn linkIn __attribute__((aligned(16)));
    hkChainCopyQueryIn(linkIn, in);
    linkIn.unk40 = 0;
    linkIn.unk44 = 0;

    hkInplaceArray<hkVelocityAccumulatorOffset, 32> accumulatorOffsets;
    hkJacobianElement* jacobians = out.m_jacobians;
    hkConstraintChainInstance* instance = (hkConstraintChainInstance*)in.unk40.m_value;
    const hkVelocityAccumulator* accumulators = (const hkVelocityAccumulator*)hkAddByteOffsetConst(in.m_bodyA.m_value, -int(instance->m_entities[0]->m_solverData));

    const hkArray<hkEntity*>& entities = instance->m_chainedEntities;
    int numConstraints = entities.getSize() - 1;

    hkEntity* firstEntity = entities[0];
    linkIn.m_bodyB = (const hkVelocityAccumulator*)hkAddByteOffsetConst(accumulators, firstEntity->m_solverData);
    accumulatorOffsets.pushBackUnchecked(hkMakeVelocityAccumulatorOffset(accumulators, linkIn.m_bodyB));
    linkIn.m_transformB = &firstEntity->getMotion()->getTransform();
    linkIn.m_contactRhsScale = in.m_builderParam;
    linkIn.m_tau = 1.0f;

    for (int i = 0; i < numConstraints; i++) {
        linkIn.m_bodyA = linkIn.m_bodyB;
        linkIn.m_transformA = linkIn.m_transformB;
        hkEntity* entity = *(entities.begin() + i + 1);
        linkIn.m_bodyB = (const hkVelocityAccumulator*)hkAddByteOffsetConst(accumulators, entity->m_solverData);
        accumulatorOffsets.pushBack(hkMakeVelocityAccumulatorOffset(accumulators, linkIn.m_bodyB));
        linkIn.m_transformB = &entity->getMotion()->getTransform();

        hkVector4 pivotA;
        pivotA._setTransformedPos(*linkIn.m_transformA.m_value, m_chain[i].m_pivotInA);
        hkVector4 pivotB;
        pivotB._setTransformedPos(entity->getMotion()->getTransform(), m_chain[i].m_pivotInB);

        hkLoadVelocityAccumulators(linkIn);
        fn_8028F1A8(pivotA, pivotB, linkIn, out, m_maxErrorDistance);
        out.m_jacobianSchemas = schemas;
    }

    fn_8028FBC8(numConstraints, (const int*)accumulatorOffsets.begin(), (const char*)accumulators, jacobians, in, out, m_tau,
                m_damping, m_cfm);
}
