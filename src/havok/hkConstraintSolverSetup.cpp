// Havok translation unit hkConstraintSolverSetup.o (main.dol 0x802DF6E4-0x802E0E40).
// Not yet decompiled. Functions in address order:
//   0x802DF6E4    28  integrate
//   0x802DF700   192  oneStepIntegrate
//   0x802DF7C0  2528  solve
//   0x802E01A0   356  initializeSolverState
//   0x802E0304     4  shutdownSolver
//   0x802E0308   916  internalAddAccumulators
//   0x802E069C   828  internalAddJacobianElements
//   0x802E09D8    60  internalIsMemoryOkForNewAccumulators
//   0x802E0A14   880  internalIsMemoryOkForNewJacobianElements
//   0x802E0D84   188  subSolve

#include <havok/hkConstraintSolverSetup.h>
#include <havok/hkRigidMotionUtil.h>
#include <havok/hkEntity.h>
#include <havok/hkConstraintInstance.h>
#include <havok/hkConstraintInternal.h>

// solve keeps the call to integrate.
#pragma push
#pragma auto_inline off
void hkConstraintSolverSetup::integrate(void* a, void* b, void* c) {
    hkRigidMotionUtil::hkRigidMotionUtilApplyAccumulators(*(const hkStepInfo*)this,
                                                          (hkVelocityAccumulator*)((u8*)c + 0x80), (hkEntity**)a,
                                                          (int)b, 0xa0, a);
}
#pragma pop

void hkConstraintSolverSetup::oneStepIntegrate(hkEntity** entities, int count, u8* base) {
    // MATCH-ONLY: the aligned local only switches copy propagation off, as in the original.
    int dummy __attribute__((aligned(16))) = 0;
    for (int i = 0; i < count; i++) {
        hkEntity* entity = entities[i];
        u8* state = base + entity->m_solverData;
        float* src = (float*)(state + 0x10);
        float* dst = (float*)(state + 0x40);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        void* record[2];
        record[0] = (u8*)entity + 0xa0;
        hkRigidMotionUtil::hkRigidMotionUtilApplyAccumulators(*(const hkStepInfo*)this, (hkVelocityAccumulator*)state,
                                                              (hkEntity**)record, 1, 0, (u8*)entity + 0xa0);
    }
}

void hkConstraintSolverSetup::shutdownSolver() {}

#include <havok/hkVelocityAccumulator.h>
#include <havok/hkMatrix3.h>

// Byte distance from base to p.
static inline int hkGetByteOffsetCpuPtr(const void* base, const void* p) { return (const char*)p - (const char*)base; }
// hkRigidMotionUtil: builds one accumulator per entity and returns the new accumulator cursor.
// HYPOTHESIS: the parameters (step, entities, count, motion offset in an entity, accumulator base, first new one).
extern "C" hkVelocityAccumulator* fn_802E6FD0(const hkStepInfo& info, hkEntity** entities, int numEntities,
                                               int motionOffset, char* accumulatorsBase,
                                               hkVelocityAccumulator* accumulators);

// Adds one velocity accumulator per entity (the first call also writes the fixed accumulator at the start of the
// region) and moves their summed velocities into the region-1 velocity buffer. The entity's m_solverData becomes the
// byte offset of its accumulator. HYPOTHESIS: the region names (see hkConstraintSolverResources).
// TODO: clean up (98.3: in the unrolled first loop the target loads the entity before the cursor and base; the
// unsigned count compare comes from the mixed int / unsigned loop condition).
void hkConstraintSolverSetup::internalAddAccumulators(hkConstraintSolverResources& s, hkEntity** entities,
                                                      int numEntities) {
    // MATCH-ONLY: the aligned local only switches copy propagation off, as in the original.
    int dummy __attribute__((aligned(16))) = 0;
    if (numEntities == 0) {
        return;
    }
    if (s.m_region0Cursor == s.m_region0Begin) {
        hkVelocityAccumulator* fixed = (hkVelocityAccumulator*)s.m_region0Cursor;
        fixed->m_type = 1;
        fixed->m_matrixIsIdentity = true;
        fixed->unk30.setZero4();
        fixed->m_linearVel.setZero4();
        fixed->m_angularVel.setZero4();
        fixed->unk40.setZero4();
        ((hkMatrix3*)&fixed->unk50)->setZero();
        s.m_region0Cursor = (char*)(fixed + 1);
        hkVector4* fixedVel = (hkVector4*)s.m_region1Begin;
        fixedVel[1].setZero4();
        fixedVel[0].setZero4();
    }
    for (int i = 0; i < (unsigned int)numEntities; i++) {
        entities[i]->m_solverData = i * (int)sizeof(hkVelocityAccumulator) + hkGetByteOffsetCpuPtr(s.m_region0Begin, s.m_region0Cursor);
    }
    hkVelocityAccumulator* accumulators = (hkVelocityAccumulator*)s.m_region0Cursor;
    hkVector4* vel = (hkVector4*)(s.m_region1Begin + (entities[0]->m_solverData / sizeof(hkVelocityAccumulator)) * 0x20);
    s.m_region0Cursor = (char*)fn_802E6FD0(*s.m_stepInfo, entities, numEntities, 0xa0, s.m_region0Begin, accumulators);
    for (unsigned int i = 0; i < (unsigned int)numEntities; i++) {
        vel[0] = accumulators->unk40;
        vel[1] = accumulators->unk50;
        vel += 2;
        accumulators->unk40.setZero4();
        accumulators->unk50.setZero4();
        accumulators++;
    }
    ((hkVelocityAccumulator*)s.m_region0Cursor)->m_type = 2;
}

#include <havok/hkConstraintQueryIn.h>
#include <havok/hkArray.h>

struct hkConstraintData;
struct hkSimpleContactConstraintAtom;
void hkSimpleContactConstraintDataBuildJacobian(hkSimpleContactConstraintAtom* atom, const hkConstraintQueryIn& in,
                                                hkConstraintQueryOut& out);
// hkSolverBuildJacobianFromAtomsNotContact (hkBuildJacobianFromAtoms.o).
extern "C" void fn_80288BC8(void* atoms, int atomsSize, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
// hkConstraintInstance.o: runs the constraint's modifiers before its Jacobians are built. HYPOTHESIS: the role.
extern "C" void fn_802DDAFC(hkConstraintData* data, hkConstraintQueryIn* in, void* modifiers);

// One entry per constraint handed to the solver: where its solver results go (12 bytes).
// HYPOTHESIS: the names; the third word is the smaller allowed penetration depth of the two entities.
struct hkConstraintSchemaInfo {
    hkConstraintInstance* m_constraint;  // 0x00
    void* m_schema;                      // 0x04
    hkReal m_allowedPenetrationDepth;    // 0x08
};

// Builds the Jacobians of the constraints into the solver regions: fills the query input with both bodies'
// accumulators and transforms, moves the summed velocities into the accumulators while the builders run, and records
// each constraint's result pointer in the write-back array. Constraints of priority 4 write into the second results
// area. HYPOTHESIS: the region meanings (see hkConstraintSolverResources) and the raw offsets below.
// TODO: clean up (draft; raw entity / constraint-internal offsets)
static inline hkMaxSizeMotion* hkMot(hkEntity* e) { return &e->m_motion; }
static inline const hkVelocityAccumulator* hkAcc(const hkConstraintSolverResources& s, u32 ofs) {
    return (const hkVelocityAccumulator*)(s.m_region0Begin + ofs);
}
void hkConstraintSolverSetup::internalAddJacobianElements(hkConstraintSolverResources& s,
                                                          hkConstraintInstance** constraints, int numConstraints,
                                                          hkArray<hkConstraintSchemaInfo>& constraintStatusWriteBackArray) {
    // MATCH-ONLY: the aligned local only switches copy propagation off, as in the original.
    int dummy __attribute__((aligned(16))) = 0;
    hkConstraintInternal* ci;
    hkConstraintQueryIn& in = *(hkConstraintQueryIn*)s.m_constraintQueryIn;
    hkConstraintInstance** cur = constraints;
    hkConstraintInstance** end = constraints + numConstraints;
    hkMaxSizeMotion* motions[2];
    hkConstraintQueryOut out;
    out.m_jacobians = (hkJacobianElement*)s.m_region2Cursor;
    for (; cur < end; cur++) {
        hkConstraintInstance* c = *cur;
        ci = (hkConstraintInternal*)c->m_internal;
        motions[0] = hkMot((hkEntity*)ci->m_unk04[0]);
        motions[1] = hkMot((hkEntity*)ci->m_unk04[1]);
        int area = (u8)c->m_priority == 4;
        in.m_bodyA = hkAcc(s, ((hkEntity*)ci->m_unk04[0])->m_solverData);
        in.m_bodyB = hkAcc(s, ((hkEntity*)ci->m_unk04[1])->m_solverData);
        {
            const hkVector4* velA = (const hkVector4*)(s.m_region1Begin + (((hkEntity*)ci->m_unk04[0])->m_solverData /
                                                                           sizeof(hkVelocityAccumulator)) * 0x20);
            const hkVector4* velB = (const hkVector4*)(s.m_region1Begin + (((hkEntity*)ci->m_unk04[1])->m_solverData /
                                                                           sizeof(hkVelocityAccumulator)) * 0x20);
            ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA)->unk40 = velA[0];
            ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA)->unk50 = velA[1];
            ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyB)->unk40 = velB[0];
            ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyB)->unk50 = velB[1];
        }
        in.m_transformA = (const hkTransform*)((char*)motions[0] + 0x10);
        in.m_transformB = (const hkTransform*)((char*)motions[1] + 0x10);
        in.unk40 = c;
        in.unk44 = (void*)((hkConstraintInternal*)c->m_internal)->m_unk20;
        in.m_accumulatorAOffset = ((hkEntity*)ci->m_unk04[0])->m_solverData;
        in.m_accumulatorBOffset = ((hkEntity*)ci->m_unk04[1])->m_solverData;
        in.unk50 = (void*)((hkConstraintInternal*)c->m_internal)->m_unk20;
        out.m_jacobiansBase = (hkJacobianElement*)s.m_region2Begin;

        // TODO: clean up (expandOne written out: the target stores the constraint before forming the entry address).
        if (constraintStatusWriteBackArray.m_size == constraintStatusWriteBackArray.getCapacity()) {
            hkArrayUtil::_reserveMore(&constraintStatusWriteBackArray, sizeof(hkConstraintSchemaInfo));
        }
        int idx = constraintStatusWriteBackArray.m_size++;
        hkConstraintSchemaInfo& info = ((hkConstraintSchemaInfo*)constraintStatusWriteBackArray.m_data)[idx];
        char** results = &s.m_region4Cursor + area * 4;
        info.m_constraint = c;
        info.m_schema = *results;
        hkReal depthA = *(hkReal*)((char*)ci->m_unk04[0] + 0x3C);
        hkReal depthB = *(hkReal*)((char*)ci->m_unk04[1] + 0x3C);
        info.m_allowedPenetrationDepth = depthA < depthB ? depthA : depthB;
        out.m_jacobianSchemas = (hkJacobianSchema*)*(&s.m_region4Cursor + area * 4);

        if (((hkConstraintInternal*)c->m_internal)->m_unk1B & 1) {
            fn_802DDAFC(c->m_data, &in, *(void**)((char*)c->m_data + 0x2C));
        }
        hkConstraintInternal* ci2 = (hkConstraintInternal*)c->m_internal;
        void* atoms = (void*)ci2->m_unk0C;
        int atomsSize = ci2->m_unk10;
        if (hkBool(*(u16*)atoms == 0x16)) {
            hkSimpleContactConstraintDataBuildJacobian((hkSimpleContactConstraintAtom*)atoms, in, out);
        } else {
            fn_80288BC8(atoms, atomsSize, in, out);
        }
        s.m_region2Cursor = (char*)(hkJacobianElement*)out.m_jacobians;
        *(&s.m_region4Cursor + area * 4) = (char*)(hkJacobianSchema*)out.m_jacobianSchemas;
        s.m_region3Cursor += ((hkConstraintInternal*)c->m_internal)->m_unk18 * 4;

        ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA)->unk40.setZero4();
        ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyA)->unk50.setZero4();
        ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyB)->unk40.setZero4();
        ((hkVelocityAccumulator*)(const hkVelocityAccumulator*)in.m_bodyB)->unk50.setZero4();
    }
    *(u32*)s.m_region4Cursor = 0;
    *(u32*)s.m_region5Cursor = 0;
}

// Function body below is taken from https://github.com/jj-link/brawl (src/havok/fn_802E09D8.cpp).
// hkConstraintSolverSetup::internalIsMemoryOkForNewAccumulators
// TODO: cleanup (shape from jj-link/brawl fn_802E09D8)
extern "C" int fn_802E09D8(const char* o, int, int n) {
    unsigned int a = *(const unsigned int*)(o + 0x4C);
    unsigned int b = *(const unsigned int*)(o + 0xC);
    int d = *(const int*)(o + 0x10) - (int)a;
    if (a == b) n++;
    if ((n << 7) > d - 0x10) return 0;
    return 0x1000000;
}

// Whether the jacobians, schemas and the two solver result areas of the constraints still fit into their regions.
// The constraints with priority 4 and up write their results into the second area.
// HYPOTHESIS: the region meanings and the priority split.
// TODO: clean up (64%: same instructions, the unrolled loop's register allocation differs).
hkBool hkConstraintSolverSetup::internalIsMemoryOkForNewJacobianElements(hkConstraintSolverResources& s,
                                                                       hkConstraintInstance** constraints,
                                                                       int numConstraints) {
    // TODO: clean up (65.9: same instructions; the unrolled loop is ordered and coloured differently).
    char* results[2];
    results[0] = s.m_region4Cursor;
    results[1] = s.m_region5Cursor;
    char* schemas = s.m_region3Cursor;
    char* jacobians = s.m_region2Cursor;
    hkConstraintInstance** end = constraints + numConstraints;
    for (hkConstraintInstance** c = constraints; c < end; c++) {
        hkConstraintInternal* internal = (hkConstraintInternal*)(*c)->m_internal;
        int priority = (u8)(*c)->m_priority;
        results[priority >= 4] += internal->m_unk16;
        schemas += internal->m_unk18 * 4;
        jacobians += internal->m_unk14;
    }
    if (jacobians > s.m_region2End || schemas > s.m_region3End || results[0] + 4 > s.m_region4End ||
        results[1] + 4 > s.m_region5End) {
        return false;
    }
    return true;
}

// fn_802E0D84: body from https://github.com/jj-link/brawl src/havok/fn_802E0D84.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_802E0D84 {
extern "C" void fn_802987AC(void*, u32, u32, u32, u32);
extern "C" f32 lbl_805A4310;

struct Fn802E0D84Obj {
    u8 pad0[0x4];
    void* unk4;
    u8 pad8[0x4];
    u32 unkC;
    u8 pad10[0xC];
    u32 unk1C;
    u8 pad20[0x4];
    u32 unk24;
    u8 pad28[0x4];
    u32 unk2C;
    u8 pad30[0x4];
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u8 pad40[0x4];
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
    f32* unk54;
    f32* unk58;
};

// TODO: cleanup (shape from jj-link/brawl fn_802E0D84)
extern "C" void fn_802E0D84(Fn802E0D84Obj* self, s32 arg1) {
    f32* p;
    f32* end;
    f32 val;

    if (arg1 == 0) {
        self->unk38 = self->unk2C;
        self->unk48 = self->unk3C;
    }
    p = self->unk58;
    val = lbl_805A4310;
    while (p < (end = self->unk54)) {
        *p = val;
        p++;
    }
    self->unk58 = end;
    if (self->unk38 != self->unk34) {
        fn_802987AC(self->unk4, self->unk38, self->unkC, self->unk1C, self->unk24);
    }
    if (self->unk48 != self->unk44) {
        fn_802987AC(self->unk4, self->unk48, self->unkC, self->unk1C, self->unk24);
    }
    self->unk38 = self->unk34;
    self->unk48 = self->unk44;
}
} // namespace jj_fn_802E0D84

#include <havok/hkMonitorStream.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkSimulationIsland.h>
#include <havok/hkConstraintData.h>

// Monitor value command (8 bytes: the "Mi" name and the value).
// HYPOTHESIS: the Havok macro name (HK_MONITOR_ADD_VALUE); the command layout comes from the stores.
struct hkSolverMonitorValueCommand {
    const char* m_name; // 0x00
    hkReal m_value;     // 0x04
};
// BYTES: end word declared before the limit, as in HK_MONITOR_TIMER_COMMAND_END_FIRST.
#define HK_MONITOR_ADD_VALUE(NAME, VALUE)                                                    \
    {                                                                                        \
        char* end;                                                                           \
        char* limit;                                                                         \
        hkMonitorStream* mStream;                                                            \
        mStream = &hkMonitorStream::getInstance();                                           \
        limit = mStream->unkC;                                                               \
        end = mStream->unk4;                                                                 \
        if (hkBool(end < limit)) {                                                           \
            hkSolverMonitorValueCommand* h = (hkSolverMonitorValueCommand*)end;              \
            h->m_name = "Mi" NAME;                                                           \
            h->m_value = VALUE;                                                              \
            mStream->unk4 = (char*)(h + 1);                                                  \
        }                                                                                    \
    }

extern "C" int hkSolveConstraints(const hkSolverInfo& info, void* schemas, hkVelocityAccumulator* accumulators,
                                  void* jacobians, void* temps);
// hkSolverExport: writes the solver results back (not decompiled yet). HYPOTHESIS: the parameters (as above).
extern "C" void fn_8029F334(const hkSolverInfo& info, void* schemas, hkVelocityAccumulator* accumulators,
                            void* jacobians, void* temps);

// The constraint instance of an internal entry, read as a pointer.
#define HK_CI_CONSTRAINT(ci) (*(hkConstraintInstance**)&(ci)->m_unk00)

// Fills the query input for one constraint and builds its Jacobians.
static inline void hkConstraintSolverSetup_buildJacobian(hkConstraintInternal* ci, char* accumulators,
                                                         hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    void* u20;
    const hkTransform* transformB;
    const hkTransform* transformA;
    hkEntity* entityB;
    hkEntity* entityA;
    entityA = (hkEntity*)ci->m_unk04[0];
    entityB = (hkEntity*)ci->m_unk04[1];
    transformA = (const hkTransform*)((char*)entityA + 0xB0);
    transformB = (const hkTransform*)((char*)entityB + 0xB0);
    in.m_bodyA = (const hkVelocityAccumulator*)(accumulators + entityA->m_solverData);
    in.m_bodyB = (const hkVelocityAccumulator*)(accumulators + entityB->m_solverData);
    in.m_transformA = transformA;
    in.m_transformB = transformB;
    in.unk40 = HK_CI_CONSTRAINT(ci);
    u20 = (void*)ci->m_unk20;
    in.unk44 = u20;
    in.m_accumulatorAOffset = entityA->m_solverData;
    in.m_accumulatorBOffset = entityB->m_solverData;
    in.unk50 = u20;
    void* atoms = (void*)ci->m_unk0C;
    int atomsSize = ci->m_unk10;
    if (hkBool(*(u16*)atoms == 0x16)) {
        hkSimpleContactConstraintDataBuildJacobian((hkSimpleContactConstraintAtom*)atoms, in, out);
    } else {
        fn_80288BC8(atoms, atomsSize, in, out);
    }
}

// Solves the constraints of one island and integrates its entities. The scratch memory comes off the thread stack:
// accumulators (one per entity after the fixed one), Jacobians, solver results and schemas. When they do not fit,
// a second stack block takes whatever overflowed (all of it, the Jacobians and everything after them, or only the
// results and schemas). Constraints of priority 3 and up are built after all the others.
// HYPOTHESIS: the parameter meanings (values is the constraint query input), the region names.
// TODO: clean up (draft).
void hkConstraintSolverSetup::solve(const hkStepInfo& stepInfo, const hkSolverInfo& solverInfo,
                                    hkSolverStepValues& values, hkSimulationIsland* island, hkEntity** entities,
                                    int numEntities) {
    int extra;
    HK_TIMER_BEGIN_LIST("solver", "memory");
    hkConstraintQueryIn& in = *(hkConstraintQueryIn*)&values;
    char* jacobianBuffer2;
    char* buffer2;
    char* buffer;
    char* base;
    char* schemas;
    char* temps;
    char* jacobiansEnd;
    char* jacobians;
    hkVelocityAccumulator* accumulators;
    int accumulatorsSize;
    int tempsSize;
    char* bufferEnd;
    buffer2 = 0;
    jacobianBuffer2 = 0;
    tempsSize = island->m_constraintInfo.m_numSolverResults * 4;
    tempsSize += 8;
    int bufferSize = hkThreadMemory::s_instance->getAvailableStackSize();
    buffer = (char*)hkThreadMemory::s_instance->allocateStack(bufferSize);
    base = buffer;
    bufferEnd = buffer + bufferSize;
    accumulatorsSize = numEntities * (int)sizeof(hkVelocityAccumulator);

allocAccumulators:
    accumulators = (hkVelocityAccumulator*)base;
    base += accumulatorsSize + 0x90;
    jacobians = base;
    base += island->m_constraintInfo.m_sizeOfJacobians;
    jacobiansEnd = base;
allocTemps:
    temps = base;
    base += tempsSize;
    schemas = base;
    base += island->m_constraintInfo.m_sizeOfSchemas + 4;
    if (base > bufferEnd) {
        goto overflow;
    }

    {
        HK_MONITOR_TIMER_COMMAND_END_FIRST("StBuildAccum");
        hkVelocityAccumulator* fixed = accumulators;
        fixed->m_type = 1;
        fixed->m_matrixIsIdentity = true;
        fixed->unk30.setZero4();
        fixed->m_linearVel.setZero4();
        fixed->m_angularVel.setZero4();
        fixed->unk40.setZero4();
        hkVector4 zero;
        zero.setZero4();
        ((hkMatrix3*)&fixed->unk50)->m_col0 = zero;
        ((hkMatrix3*)&fixed->unk50)->m_col1 = zero;
        ((hkMatrix3*)&fixed->unk50)->m_col2 = zero;
        for (int i = 0; i < numEntities; i++) {
            u32 offset = (i + 1) * sizeof(hkVelocityAccumulator);
            hkEntity* entity = entities[i];
            if (offset != entity->m_solverData) {
                entity->m_solverData = offset;
            }
        }
        hkVelocityAccumulator* end = fn_802E6FD0(stepInfo, entities, numEntities, 0xa0, (char*)accumulators, accumulators + 1);
        end->m_type = 2;
        for (int i = 0; i < island->m_constraintInfo.m_numSolverResults; i++) {
            ((hkReal*)temps)[i] = 0.0f;
        }
    }

    {
        HK_MONITOR_TIMER_COMMAND_END_FIRST("StBuildJac");
        hkConstraintQueryOut out;
        out.m_jacobians = (hkJacobianElement*)jacobians;
        out.m_jacobiansBase = (hkJacobianElement*)jacobians;
        out.m_jacobianSchemas = (hkJacobianSchema*)schemas;
        hkEntity** eEnd = entities + numEntities;
        hkInplaceArray<hkConstraintInternal*, 256> lateConstraints;
        for (hkEntity** e = entities; e < eEnd; e++) {
            hkConstraintInternal* ci = (*e)->m_constraintsMaster.begin();
            hkConstraintInternal* ciEnd = ci + (*e)->m_constraintsMaster.getSize();
            for (; ci < ciEnd; ci++) {
                if (ci->m_unk1B & 1) {
                    in.unk40 = HK_CI_CONSTRAINT(ci);
                    in.m_bodyA = (const hkVelocityAccumulator*)((char*)accumulators + HK_CI_CONSTRAINT(ci)->m_entities[0]->m_solverData);
                    in.m_bodyB = (const hkVelocityAccumulator*)((char*)accumulators + HK_CI_CONSTRAINT(ci)->m_entities[1]->m_solverData);
                    in.unk44 = 0;
                    in.m_transformA = (const hkTransform*)HK_CI_CONSTRAINT(ci)->m_entities[0]->m_collidable.m_motion;
                    in.m_transformB = (const hkTransform*)HK_CI_CONSTRAINT(ci)->m_entities[1]->m_collidable.m_motion;
                    fn_802DDAFC(HK_CI_CONSTRAINT(ci)->m_data, &in, *(void**)((char*)HK_CI_CONSTRAINT(ci)->m_data + 0x2C));
                }
                if ((int)ci->m_unk12 >= 3) {
                    lateConstraints.pushBack(ci);
                    continue;
                }
                if ((char*)(hkJacobianElement*)out.m_jacobians >= jacobiansEnd) {
                    out.m_jacobians = (hkJacobianElement*)jacobianBuffer2;
                    jacobiansEnd = (char*)-1;
                }
                hkConstraintSolverSetup_buildJacobian(ci, (char*)accumulators, in, out);
            }
        }
        for (int i = 0; i < lateConstraints.getSize(); i++) {
            hkConstraintInternal* ci = lateConstraints[i];
            if ((char*)(hkJacobianElement*)out.m_jacobians >= jacobiansEnd) {
                out.m_jacobians = (hkJacobianElement*)jacobianBuffer2;
                jacobiansEnd = (char*)-1;
            }
            hkConstraintSolverSetup_buildJacobian(ci, (char*)accumulators, in, out);
        }
        *(u32*)(hkJacobianSchema*)out.m_jacobianSchemas = 0;
    }

    {
        HK_TIMER_SPLIT_LIST("solve");
        int ok = hkSolveConstraints(solverInfo, schemas, accumulators, jacobians, temps);
        HK_MONITOR_ADD_VALUE("NumJacobians", (hkReal)island->m_constraintInfo.m_numSolverResults);
        HK_MONITOR_ADD_VALUE("NumEntities", (hkReal)numEntities);
        HK_TIMER_SPLIT_LIST("WriteBack");
        if (ok == 1) {
            fn_8029F334(solverInfo, schemas, accumulators, jacobians, temps);
            HK_TIMER_SPLIT_LIST("Integrate");
            ((hkConstraintSolverSetup*)&stepInfo)->integrate(entities, (void*)numEntities, accumulators);
        }
        HK_TIMER_END_LIST();
    }
    if (buffer2) {
        hkThreadMemory::s_instance->deallocateStack(buffer2);
    }
    hkThreadMemory::s_instance->deallocateStack(buffer);
    return;

overflow:
    if (jacobians >= bufferEnd) {
        // even the accumulators do not fit: move everything
        int size = base - buffer;
        buffer2 = (char*)hkThreadMemory::s_instance->allocateStack(size);
        base = buffer2;
        bufferEnd = buffer2 + size;
        goto allocAccumulators;
    }
    if (jacobiansEnd >= bufferEnd) {
        // the Jacobians overflow: keep the ones that fit, the rest and everything after them go to the new block
        int maxJac = island->m_constraintInfo.m_maxSizeOfJacobians;
        int left = (bufferEnd - jacobians) - maxJac;
        extra = island->m_constraintInfo.m_sizeOfJacobians + maxJac - left;
        int size = tempsSize + extra + island->m_constraintInfo.m_sizeOfSchemas + 4;
        buffer2 = (char*)hkThreadMemory::s_instance->allocateStack(size);
        jacobianBuffer2 = buffer2;
        base = buffer2 + extra;
        jacobiansEnd = bufferEnd - island->m_constraintInfo.m_maxSizeOfJacobians;
        bufferEnd = buffer2 + size;
        goto allocTemps;
    }
    {
        int size = tempsSize + island->m_constraintInfo.m_sizeOfSchemas + 4;
        buffer2 = (char*)hkThreadMemory::s_instance->allocateStack(size);
        base = buffer2;
        bufferEnd = buffer2 + size;
        goto allocTemps;
    }
}

// Splits the solver buffer into its regions (see hkConstraintSolverResources) and resets the write cursors. Every
// region starts on a 16 byte boundary; the sizes are 64ths of the buffer.
void hkConstraintSolverSetup::initializeSolverState(const hkStepInfo& stepInfo, const hkSolverInfo& solverInfo,
                                                    const hkConstraintQueryIn& constraintQueryIn, char* buffer,
                                                    int bufferSize, hkConstraintSolverResources& s) {
    // MATCH-ONLY: the aligned local only switches copy propagation off, as in the original.
    int dummy __attribute__((aligned(16))) = 0;
    int size = bufferSize - bufferSize % 16;
    int accumulatorSize = size * 10 / 64; // also the size of the schema region
    char* region0 = (char*)(((u32)buffer + 15) & ~15);
    s.m_region0Begin = region0;
    s.m_stepInfo = &stepInfo;
    s.m_solverInfo = &solverInfo;
    s.m_constraintQueryIn = &constraintQueryIn;
    region0 += accumulatorSize;
    char* region1 = (char*)(((u32)region0 + 15) & ~15);
    s.m_region0End = region1;
    s.m_region1Begin = region1;
    region1 += size * 4 / 64;
    char* region2 = (char*)(((u32)region1 + 15) & ~15);
    s.m_region1End = region2;
    s.m_region2Begin = region2;
    region2 += size * 30 / 64;
    char* region3 = (char*)(((u32)region2 + 15) & ~15);
    s.m_region2End = region3;
    s.m_region3Begin = region3;
    region3 += accumulatorSize;
    char* region4 = (char*)(((u32)region3 + 15) & ~15);
    s.m_region3End = region4;
    s.m_region4Begin = region4;
    // Region 4 gets six tenths of the last ten 64ths, region 5 the rest.
    hkReal region4Share = 0.6f;
    region4 += (u32)(region4Share * (size * 10) / 64.0f);
    char* region5 = (char*)(((u32)region4 + 15) & ~15);
    s.m_region4End = region5;
    s.m_region5Begin = region5;
    s.m_region5End = buffer + size;
    s.m_region0Cursor = s.m_region0Begin;
    s.m_region2Cursor = s.m_region2Begin;
    s.m_region3Cursor = s.m_region3Begin;
    s.m_region3Cursor2 = s.m_region3Begin;
    s.m_region4Cursor = s.m_region4Begin;
    s.m_region4Cursor2 = s.m_region4Begin;
    s.m_region5Cursor = s.m_region5Begin;
    s.m_region5Cursor2 = s.m_region5Begin;
}
