// Havok translation unit hkGenericConstraintData.o (main.dol 0x802DBC80-0x802DD570).
// Functions in address order:
//   0x802DBC80    52  finishLoadedObjecthkGenericConstraintData
//   0x802DBCB4    20  cleanupLoadedObjecthkGenericConstraintData
//   0x802DBCC8    72  getVtablehkGenericConstraintData
//   0x802DBD10    88  __ct
//   0x802DBD68   416  __dt
//   0x802DBF08    76  getConstraintInfo
//   0x802DBF54    20  getRuntimeInfo
//   0x802DBF68   104  buildJacobian
//   0x802DBFD0   260  constrainAllLinearW
//   0x802DC0D4   112  calcDeltaAngleAroundAxis
//   0x802DC144   248  setLinearFrictionW
//   0x802DC23C  1212  hatchScheme
//   0x802DC6F8   108  _setRotatedDir
//   0x802DC764   208  constrainLinearW
//   0x802DC834   100  __as
//   0x802DC898   404  constrainToAngularW
//   0x802DCA2C   428  constrainAllAngularW
//   0x802DCBD8   240  setLinearLimitW
//   0x802DCCC8   344  setAngularLimitW
//   0x802DCE20   452  setConeLimitW
//   0x802DCFE4   228  setTwistLimitW
//   0x802DD0C8   512  setAngularMotorW
//   0x802DD2C8   404  setLinearMotorW
//   0x802DD45C   152  setAngularFrictionW
//   0x802DD4F4     4  __ct
//   0x802DD4F8     8  begin
//   0x802DD500     8  begin
//   0x802DD508     8  begin
//   0x802DD510     8  isValid
//   0x802DD518     8  getType
//   0x802DD520    80  __sinit_\hkGenericConstraintData_cpp

#include <havok/hkGenericConstraintData.h>
#include <havok/hkRegistry.h>
#include <havok/hkMath.h>
#include <havok/hkConstraintQueryIn.h>
#include <havok/hk1dConstraintInfo.h>
#include <havok/hkContactPointMaterial.h>
#include <havok/hkMotorBuildJacobian.h>

// Next-axis table: entries axis + 1 and axis + 2 give the two other axes.
static int s_axisTable[5] = { 0, 1, 2, 0, 1 };

// Command handlers of hatchScheme. Each reads its operands from the command stream (the axis index follows the
// command word) and the data stream (one hkVector4 per command), builds one Jacobian row and advances the solver
// result index. HYPOTHESIS: the parameter names; the first argument is the constraint data (not read).
// TODO: clean up: make these static members of hkGenericConstraintData named as in the map (setLinearFrictionW,
// setTwistLimitW, setAngularFrictionW, ...) once their mangled signatures are settled; the fn_ labels stay until then.

extern "C" void fn_802DBFD0(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DC144(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DC764(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DC898(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DCA2C(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DCBD8(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DCCC8(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DCE20(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DCFE4(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DD0C8(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DD2C8(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
extern "C" void fn_802DD45C(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

// Weak copies called by hatchScheme (defined below).
extern "C" void fn_802DC6F8(float* out, const float* m, const float* v);
extern "C" void fn_802DC834(float* d, const float* s);
extern "C" void* fn_802DD4F8(void* const* p);
extern "C" void* fn_802DD500(void* const* p);
extern "C" void* fn_802DD508(void* const* p);

void hkGenericConstraintData::finishLoadedObjecthkGenericConstraintData(void* p) {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 1;
    ::new (p) hkGenericConstraintData(flag);
}

void hkGenericConstraintData::cleanupLoadedObjecthkGenericConstraintData(void* p) {
    ((hkBaseObject*)p)->~hkBaseObject();
}

#pragma push
#pragma auto_inline off
const void* hkGenericConstraintData::getVtablehkGenericConstraintData() {
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = 0;
    char buf[0x58] __attribute__((aligned(16)));
    ::new (buf) hkGenericConstraintData(flag);
    return *(const void**)buf;
}
#pragma pop

hkGenericConstraintData::hkGenericConstraintData(hkFinishLoadedObjectFlag flag)
    : hkConstraintData(flag), m_scheme(flag) {
    m_atoms.m_bridgeAtom.init(m_atoms.m_bridgeAtom.m_constraintData);
    m_atoms.m_bridgeAtom.init(this);
}

// Releases the motors (reference counted), then the member arrays are destroyed in reverse order.
hkGenericConstraintData::~hkGenericConstraintData() {
    for (int i = 0; i < m_scheme.m_motors.m_size; i++) {
        ((hkReferencedObject**)m_scheme.m_motors.m_data)[i]->removeReference();
    }
}

void hkGenericConstraintData::getConstraintInfo(ConstraintInfo& infoOut) const {
    infoOut.m_atoms = &m_atoms.m_bridgeAtom;
    infoOut.m_sizeOfAllAtoms = (u32)((u8*)&m_scheme - (u8*)&m_atoms.m_bridgeAtom);
    infoOut.m_maxSizeOfJacobians = 0;
    infoOut.m_sizeOfJacobians = 0;
    infoOut.m_sizeOfSchemas = 0;
    infoOut.m_numSolverResults = 0;
    infoOut.m_maxSizeOfJacobians = m_scheme.m_info.m_maxSizeOfJacobians;
    infoOut.m_sizeOfJacobians = m_scheme.m_info.m_sizeOfJacobians;
    infoOut.m_sizeOfSchemas = m_scheme.m_info.m_sizeOfSchemas;
    infoOut.m_numSolverResults = m_scheme.m_info.m_numSolverResults;
}

void hkGenericConstraintData::getRuntimeInfo(hkBool wantRuntime, hkConstraintRuntimeInfo& infoOut) const {
    u32 numResults = m_scheme.m_info.m_numSolverResults;
    infoOut.unk04 = numResults;
    infoOut.unk00 = numResults * 8;
}

void hkGenericConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkBeginConstraints(in, out, in.unk44, 8);
    hatchScheme(&m_scheme, in, out);
}

// constrainAllLinearW: fixes the two pivots to each other along the three world axes.
extern "C" void fn_802DBFD0(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk1dLinearBilateralInfo info;
    info.m_pivotA = params->m_pivotAw;
    info.m_pivotB = params->m_pivotBw;
    info.m_constrainedDofW.y = info.m_constrainedDofW.z = info.m_constrainedDofW.w = 0.0f;
    info.m_constrainedDofW.x = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    info.m_constrainedDofW.x = 0.0f;
    info.m_constrainedDofW.y = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    info.m_constrainedDofW.y = 0.0f;
    info.m_constrainedDofW.z = 1.0f;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    params->m_currentResult += 3;
}

// The two axes after the given one; the result is atan2 of two dot products.
#pragma push
#pragma auto_inline off // MATCH-ONLY: kept out of line for fn_802DCCC8, which calls it
float hkGenericConstraintDataParameters::calcDeltaAngleAroundAxis(int axis, const u8* base) {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    // TODO: clean up (the basis types at 0x50/0x80 are guesses).
    int i1 = s_axisTable[axis + 1];
    int i2 = s_axisTable[axis + 2];
    const hkVector4& a1 = ((const hkVector4*)(base + 0x50))[i1];
    const hkVector4& b1 = ((const hkVector4*)(base + 0x80))[i1];
    const hkVector4& b2 = ((const hkVector4*)(base + 0x80))[i2];
    float a = b2.dot3(a1);
    float b = b1.dot3(a1);
    return hkMathTypes::hkMath_atan2fApproximation(a, b);
}
#pragma pop

// setLinearFrictionW: friction along a column of the constraint basis, between the two pivots.
extern "C" void fn_802DC144(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkSolverResults* results = (hkSolverResults*)(void*)in.unk44;
    hk1dLinearFrictionInfo info;
    int axis = *++(*commands);
    info.m_constrainedDofW = params->m_constraintBasisW.getColumn(axis);
    info.m_pivot.setSub4(params->m_pivotAw, params->m_pivotBw);
    hkVector4* v = (*values)++;
    info.m_maxFrictionForce = v->x;
    info.m_solverResults = results + params->m_currentResult;
    fn_8028E080(info, in, out);
    params->m_currentResult++;
}

// hatchScheme: runs the scheme's command stream. The commands are words (the first is the opcode, operands
// follow); data commands take their vectors from the scheme's data array, constraint commands hand the cursors to
// the row builders above. Opcode 0 ends the stream.
// TODO: clean up (the function is compiled without inlining: the weak accessor copies are called under their fn_
// names, the query copy goes through the weak copy constructor, and the modifiers' slots are a stand-in class).
extern "C" void fn_8028965C(void* dst, const void* src);
extern "C" void* fn_802DBBB8(const void* p);
extern "C" hkVector4* fn_802DB8A0(hkMatrix3* m, int column);
extern "C" const hkMatrix3* getRotation__11hkTransformCFv(const hkTransform* t);
extern "C" hkReal fn_80295128(const void* p);
extern "C" void fn_8029873C(void* p, hkReal v);
extern "C" void fn_802DBB28(void* dst, const void* src);
void hkReplacePreviousRhs(const hkConstraintQueryIn& in, hkConstraintQueryOut& out, int rowsBack, hkReal rhs);

// HYPOTHESIS: the two virtual slots of the scheme's modifiers (0x0C: adjusts the parameters, 0x10: returns the new
// right-hand side of the last row).
struct hkGenericSchemeModifier {
    virtual ~hkGenericSchemeModifier();
    virtual void modifyParameters(hkGenericConstraintDataParameters* params, int operand);
    virtual hkReal getRhs(hkGenericConstraintDataParameters* params, int operand);
};

#pragma push
#pragma dont_inline on
void hkGenericConstraintData::hatchScheme(hkGenericConstraintDataScheme* scheme, const hkConstraintQueryIn& in,
                                          hkConstraintQueryOut& out) {
    u8 inCopy[sizeof(hkConstraintQueryIn)] __attribute__((aligned(16)));
    fn_8028965C(inCopy, &in);
    hkGenericConstraintDataParameters params;
    params.m_currentResult = 0;
    params.m_rbA = (const hkTransform*)fn_802DBBB8(&((hkConstraintQueryIn*)inCopy)->m_transformA);
    params.m_rbB = (const hkTransform*)fn_802DBBB8(&((hkConstraintQueryIn*)inCopy)->m_transformB);
    const int* commands = (const int*)fn_802DD4F8((void* const*)&scheme->m_commands);
    hkVector4* data = (hkVector4*)fn_802DD500((void* const*)&scheme->m_data);
    hkGenericSchemeModifier** modifiers = (hkGenericSchemeModifier**)fn_802DD508((void* const*)&scheme->m_modifiers);
#define q (*(const hkConstraintQueryIn*)inCopy)
    for (;; commands++) {
        switch (*commands) {
        case 3: {
            hkVector4* column = fn_802DB8A0(&params.m_constraintBasisW, *++commands);
            fn_802DC6F8((float*)column, (const float*)getRotation__11hkTransformCFv(params.m_rbA), (const float*)data);
            data++;
            break;
        }
        case 4: {
            hkVector4* column = fn_802DB8A0(&params.m_constraintBasisW, *++commands);
            fn_802DC6F8((float*)column, (const float*)getRotation__11hkTransformCFv(params.m_rbB), (const float*)data);
            data++;
            break;
        }
        case 5:
            *fn_802DB8A0(&params.m_constraintBasisW, *++commands) = *data;
            data++;
            break;
        case 6:
            fn_802DC764(this, &commands, &data, scheme, &params, q, out);
            break;
        case 7:
            fn_802DBFD0(this, &commands, &data, scheme, &params, q, out);
            break;
        case 8: {
            const hkMatrix3* m = (const hkMatrix3*)data;
            data += 3;
            params.m_basisAw.setMul(*getRotation__11hkTransformCFv(params.m_rbA), *m);
            break;
        }
        case 9: {
            const hkMatrix3* m = (const hkMatrix3*)data;
            data += 3;
            params.m_basisBw.setMul(*getRotation__11hkTransformCFv(params.m_rbB), *m);
            break;
        }
        case 10:
            fn_802DC834((float*)&params.m_basisAw, (const float*)getRotation__11hkTransformCFv(params.m_rbA));
            break;
        case 11:
            fn_802DC834((float*)&params.m_basisBw, (const float*)getRotation__11hkTransformCFv(params.m_rbB));
            break;
        case 12:
            fn_802DC898(this, &commands, &data, scheme, &params, q, out);
            break;
        case 13:
            fn_802DCA2C(this, &commands, &data, scheme, &params, q, out);
            break;
        case 16:
            fn_802DCBD8(this, &commands, &data, scheme, &params, q, out);
            break;
        case 17:
            fn_802DCCC8(this, &commands, &data, scheme, &params, q, out);
            break;
        case 18:
            fn_802DCE20(this, &commands, &data, scheme, &params, q, out);
            break;
        case 19:
            fn_802DCFE4(this, &commands, &data, scheme, &params, q, out);
            break;
        case 14:
            fn_802DD0C8(this, &commands, &data, scheme, &params, q, out);
            break;
        case 15:
            fn_802DD2C8(this, &commands, &data, scheme, &params, q, out);
            break;
        case 20:
            fn_802DD45C(this, &commands, &data, scheme, &params, q, out);
            break;
        case 21:
            fn_802DC144(this, &commands, &data, scheme, &params, q, out);
            break;
        case 1:
            params.m_pivotAw.setTransformedPos(*params.m_rbA, *data);
            data++;
            break;
        case 2:
            params.m_pivotBw.setTransformedPos(*params.m_rbB, *data);
            data++;
            break;
        case 22: {
            hkReal scale = (*data)(0);
            data++;
            fn_8029873C(inCopy + 0x20, scale * fn_80295128(inCopy + 0x20));
            break;
        }
        case 23:
            fn_802DBB28(inCopy + 0x20, (const u8*)&in + 0x20);
            break;
        case 24: {
            int operand = *++commands;
            (*modifiers)->modifyParameters(&params, operand);
            modifiers++;
            break;
        }
        case 25: {
            int operand = *++commands;
            hkReplacePreviousRhs(q, out, 1, (*modifiers)->getRhs(&params, operand));
            modifiers++;
            break;
        }
        case 0:
            return;
        }
    }
#undef q
}
#pragma pop

// Shape from https://github.com/jj-link/brawl src/havok/fn_802DC6F8.cpp.
// hkVector4::_setRotatedDir(const hkRotation&, const hkVector4&)
// TODO: cleanup (shape from jj-link/brawl fn_802DC6F8)
extern "C" void fn_802DC6F8(float* out, const float* m, const float* v) {
    float a, b, c;
    float y = v[1];
    float z = v[2];
    float x = v[0];
    a = (z * m[8]) + ((x * m[0]) + (y * m[4]));
    b = (z * m[9]) + ((x * m[1]) + (y * m[5]));
    c = (z * m[10]) + ((x * m[2]) + (y * m[6]));
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = 0.0f;
}

// constrainLinearW: fixes the pivots along one column of the constraint basis.
extern "C" void fn_802DC764(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk1dLinearBilateralInfo info;
    int axis = *++(*commands);
    info.m_constrainedDofW = params->m_constraintBasisW.getColumn(axis);
    info.m_pivotA = params->m_pivotAw;
    info.m_pivotB = params->m_pivotBw;
    hk1dLinearBilateralConstraintBuildJacobian(info, in, out);
    params->m_currentResult++;
}

// Shape from https://github.com/jj-link/brawl src/havok/fn_802DC834.cpp.
// hkRotation::operator=
// TODO: cleanup (shape from jj-link/brawl fn_802DC834)
extern "C" void fn_802DC834(float* d, const float* s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
}

#pragma push
#pragma opt_propagation off // BYTES: register choice of the axis table loads, as in setAngularMotorW
// constrainToAngularW: keeps one column of the two bases aligned (two rows, the second one a quarter turn on).
extern "C" void fn_802DC898(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk1dAngularBilateralInfo info;
    int axis = *++(*commands);
    int axis1 = s_axisTable[axis + 1];
    int axis2 = s_axisTable[axis + 2];
    info.m_perpZeroErrorAxisAinW = params->m_basisAw.getColumn(axis1);
    info.m_zeroErrorAxisAinW = params->m_basisAw.getColumn(axis2);
    info.m_constrainedDofBinW = params->m_basisBw.getColumn(axis);
    hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
    hkVector4 negated;
    negated.setNeg4(info.m_perpZeroErrorAxisAinW);
    info.m_perpZeroErrorAxisAinW = info.m_zeroErrorAxisAinW;
    info.m_zeroErrorAxisAinW = negated;
    hk1dAngularBilateralConstraintBuildJacobian(info, in, out);
    params->m_currentResult += 2;
}
#pragma pop

// constrainAllAngularW: keeps the two bases aligned (three rows).
extern "C" void fn_802DCA2C(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk1dAngularBilateralInfo first;
    hk1dAngularBilateralInfo second;
    first.m_zeroErrorAxisAinW = params->m_basisAw.m_col0;
    first.m_constrainedDofBinW = params->m_basisBw.m_col1;
    first.m_perpZeroErrorAxisAinW = params->m_basisAw.m_col2;
    hk1dAngularBilateralConstraintBuildJacobian(first, in, out);
    second.m_zeroErrorAxisAinW = params->m_basisAw.m_col1;
    second.m_constrainedDofBinW = params->m_basisBw.m_col2;
    second.m_perpZeroErrorAxisAinW = first.m_zeroErrorAxisAinW;
    hk1dAngularBilateralConstraintBuildJacobian(second, in, out);
    second.m_constrainedDofBinW = params->m_basisBw.m_col0;
    second.m_perpZeroErrorAxisAinW = second.m_zeroErrorAxisAinW;
    second.m_zeroErrorAxisAinW = first.m_perpZeroErrorAxisAinW;
    hk1dAngularBilateralConstraintBuildJacobian(second, in, out);
    params->m_currentResult += 3;
}

// setLinearLimitW: limits the distance of the pivots along one column of the constraint basis.
extern "C" void fn_802DCBD8(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk1dLinearLimitInfo info;
    int axis = *++(*commands);
    info.m_constrainedDofW = params->m_constraintBasisW.getColumn(axis);
    info.m_pivotA = params->m_pivotAw;
    info.m_pivotB = params->m_pivotBw;
    hkVector4* v = (*values)++;
    info.m_min = v->x;
    info.m_max = v->y;
    hk1dLinearLimitBuildJacobian(info, in, out);
    params->m_currentResult++;
}

// setAngularLimitW: limits the angle around one column of base A. The data vector keeps the last angle (z), so an
// angle that crosses half a turn goes on counting.
extern "C" void fn_802DCCC8(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk1dAngularLimitInfo info;
    int axis = *++(*commands);
    info.m_tau = 0.5f;
    info.m_constrainedDofW = params->m_basisAw.getColumn(axis);
    info.m_computedAngle = hkGenericConstraintDataParameters::calcDeltaAngleAroundAxis(axis, (const u8*)params);
    hkVector4* v = (*values)++;
    info.m_min = v->x;
    info.m_max = v->y;
    if (info.m_computedAngle < 0.0f && v->z > 0.0f && v->z - info.m_computedAngle > 3.1415927f) {
        info.m_computedAngle += 6.2831855f;
    }
    if (info.m_computedAngle > 0.0f && v->z < 0.0f && info.m_computedAngle - v->z > 3.1415927f) {
        info.m_computedAngle -= 6.2831855f;
    }
    v->z = info.m_computedAngle;
    fn_80287FE8(info, in, out);
    params->m_currentResult++;
}

// setConeLimitW: limits the angle between the same column of the two bases. The row axis is their normalized
// cross product; when the columns are (nearly) parallel no row is built and neither the data stream nor the solver
// result index advances.
extern "C" void fn_802DCE20(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk1dAngularLimitInfo info;
    int axis = *++(*commands);
    info.m_tau = 0.5f;
    hkVector4 axisA = params->m_basisAw.getColumn(axis);
    hkVector4 axisB = params->m_basisBw.getColumn(axis);
    info.m_tau = 0.5f;
    info.m_constrainedDofW.setCross(axisA, axisB);
    if (info.m_constrainedDofW.lengthSquared3() < 1.1920929e-7f) {
        return;
    }
    {
        info.m_constrainedDofW.normalize3();
        info.m_computedAngle = axisA.dot3(axisB);
        hkVector4* v = (*values)++;
        info.m_min = v->x;
        info.m_max = v->y;
        fn_80287FE8(info, in, out);
        params->m_currentResult++;
    }
}

// hkInternalConstraintUtils.o. HYPOTHESIS: the parameter names.
void hkInternalConstraintUtils_calcRelativeAngle(const hkVector4& twistAxisA, const hkVector4& twistAxisB,
                                                 const hkVector4& refAxisA, const hkVector4& refAxisB,
                                                 hkVector4& axisOut, hkReal& angleOut);

// setTwistLimitW: limits the twist angle around one axis, measured against a reference axis.
extern "C" void fn_802DCFE4(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hk1dAngularLimitInfo info;
    int twistAxis = *++(*commands);
    int refAxis = *++(*commands);
    info.m_tau = 0.5f;
    hkInternalConstraintUtils_calcRelativeAngle(params->m_basisAw.getColumn(twistAxis), params->m_basisBw.getColumn(twistAxis),
                params->m_basisAw.getColumn(refAxis), params->m_basisBw.getColumn(refAxis), info.m_constrainedDofW,
                info.m_computedAngle);
    hkVector4* v = (*values)++;
    info.m_min = v->x;
    info.m_max = v->y;
    fn_80287FE8(info, in, out);
    params->m_currentResult++;
}

// setAngularMotorW: drives the angle around a column of base A with the scheme motor whose index is the data x.
// The data vector keeps the last angle (y) and the number of whole turns (z), so the motor sees a continuous
// angle.
// TODO: clean up: same hkMotorBuildJacobian cast as setLinearMotorW.
#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" void fn_802DD0C8(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkSolverResults* results = (hkSolverResults*)(void*)in.unk44;
    int axis = *++(*commands);
    hkVector4* v = *values;
    *values = v + 1;
    hkReal lastAngle = v->y;
    hkReal turns = v->z;
    hkConstraintMotor* motor = scheme->m_motors[(int)v->x];
    const hkVector4& axisA = params->m_basisAw.getColumn(axis);
    int axis1 = s_axisTable[axis + 1];
    int axis2 = s_axisTable[axis + 2];
    const hkVector4& refA = params->m_basisAw.getColumn(axis1);
    const hkVector4& refB = params->m_basisBw.getColumn(axis1);
    const hkVector4& perpB = params->m_basisBw.getColumn(axis2);
    hkReal sinAngle = perpB.dot3(refA);
    hkReal cosAngle = refB.dot3(refA);
    hkReal angle = hkMathTypes::hkMath_atan2fApproximation(-sinAngle, -cosAngle) + 3.1415927f;
    hkReal delta = angle - lastAngle;
    if (delta < -3.1415927f) {
        turns += 1.0f;
    } else if (delta > 3.1415927f) {
        turns -= 1.0f;
    }
    lastAngle = angle;
    angle += 6.2831855f * turns;
    v->y = lastAngle;
    v->z = turns;
    v->w = 0.0f;
    if (motor != NULL) {
        hkConstraintMotorInput input;
        hk1dAngularVelocityMotorInfo output;
        input.m_lastResults.m_impulseApplied = 0.0f;
        input.m_lastResults.m_internalSolverData = 0.0f;
        fn_802887A8(axisA, in, out.m_jacobians, &input);
        input.m_stepInfo = &in;
        input.m_lastResults = results[params->m_currentResult];
        input.m_deltaTarget = 0.0f;
        input.m_positionError = -angle;
        ((hkMotorBuildJacobian*)motor)->hkCalcMotorData((const u8*)&input, (float*)&output);
        hk1dAngularVelocityMotorCommitJacobian(output, in, out);
    }
    params->m_currentResult++;
}
#pragma pop

// hk1dLinearVelocityMotorBeginJacobian (hkMotorBuildJacobian.o). HYPOTHESIS: the parameters.
// TODO: clean up: declare it in hkMotorBuildJacobian.h and name it in symbols.txt.
extern "C" void fn_80295374(const hkVector4& dir, const hkVector4& pivot, const hkConstraintQueryIn& in,
                            hkJacobianElement* jac, hkConstraintMotorInput* motorInput);

// setLinearMotorW: drives the pivots' distance along a column of the constraint basis with the scheme motor whose
// index is the data word. Without a motor only the solver result index advances.
// TODO: clean up: hkMotorBuildJacobian's members are declared on the wrong classes (hkCalcMotorData is called on
// the motor, CommitJacobian on the 0x18-byte motor output and takes the query input/output); fix the header and
// drop the casts below.
extern "C" void fn_802DD2C8(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkSolverResults* results = (hkSolverResults*)(void*)in.unk44;
    int axis = *++(*commands);
    hkVector4* v = (*values)++;
    hkConstraintMotor* motor = scheme->m_motors[(int)v->x];
    hkVector4 dir;
    hkVector4 diff;
    dir = params->m_constraintBasisW.getColumn(axis);
    diff.setSub4(params->m_pivotAw, params->m_pivotBw);
    hkReal position = diff.dot3(dir);
    if (motor != NULL) {
        hkConstraintMotorInput input;
        hkMotorBuildJacobian output;
        input.m_lastResults.m_impulseApplied = 0.0f;
        input.m_lastResults.m_internalSolverData = 0.0f;
        fn_80295374(dir, params->m_pivotBw, in, out.m_jacobians, &input);
        input.m_lastResults = results[params->m_currentResult];
        input.m_deltaTarget = 0.0f;
        input.m_positionError = -position;
        input.m_stepInfo = &in;
        ((hkMotorBuildJacobian*)motor)->hkCalcMotorData((const u8*)&input, (float*)&output);
        output.hk1dLinearVelocityMotorCommitJacobian((const hkVector4*)&in, (hkMotorJacobianCursor*)&out);
    }
    params->m_currentResult++;
}

// setAngularFrictionW: friction around one column of base A.
extern "C" void fn_802DD45C(hkGenericConstraintData* data, const int** commands, hkVector4** values,
                            hkGenericConstraintDataScheme* scheme, hkGenericConstraintDataParameters* params,
                            const hkConstraintQueryIn& in, hkConstraintQueryOut& out) {
    hkSolverResults* results = (hkSolverResults*)(void*)in.unk44;
    hk1dAngularFrictionInfo info;
    int axis = *++(*commands);
    info.m_constrainedDofW = &params->m_basisAw.getColumn(axis);
    hkVector4* v = (*values)++;
    info.m_maxFrictionTorque = v->x;
    info.m_numFriction = 1;
    info.m_solverResults = results + params->m_currentResult;
    hk1dAngularFrictionBuildJacobian(info, in, out);
    params->m_currentResult++;
}

hkGenericConstraintDataParameters::hkGenericConstraintDataParameters() {
}

// Weak inline copies emitted in this unit; extern "C" placeholders under their fn_ names until the
// instantiating callers are written (shape from https://github.com/jj-link/brawl src/havok/fn_<addr>.cpp).
// hkArray<int>::begin, hkArray<hkVector4>::begin, hkArray<hkConstraintModifier*>::begin
// TODO: cleanup (shape from jj-link/brawl fn_802DD4F8)
extern "C" void* fn_802DD4F8(void* const* p) { return *p; }
// TODO: cleanup (shape from jj-link/brawl fn_802DD500)
extern "C" void* fn_802DD500(void* const* p) { return *p; }
// TODO: cleanup (shape from jj-link/brawl fn_802DD508)
extern "C" void* fn_802DD508(void* const* p) { return *p; }

hkBool hkGenericConstraintData::isValid() const {
    return hkBool(true);
}

int hkGenericConstraintData::getType() const {
    return 10;
}

hkStaticTypeInfo hkGenericConstraintDataTypeInfo("hkGenericConstraintData", hkGenericConstraintData::finishLoadedObjecthkGenericConstraintData, hkGenericConstraintData::cleanupLoadedObjecthkGenericConstraintData,
                                      hkGenericConstraintData::getVtablehkGenericConstraintData());
