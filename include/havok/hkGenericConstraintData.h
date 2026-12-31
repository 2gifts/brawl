#pragma once

#include <havok/hkBase.h>
#include <havok/hkConstraintAtom.h>
#include <havok/hkConstraintData.h>
#include <havok/hkArray.h>
#include <havok/hkMatrix3.h>
#include <havok/hkVector4.h>
#include <havok/hkTransform.h>

struct hkConstraintModifier;
struct hkConstraintMotor;
struct hkConstraintQueryIn;
struct hkConstraintQueryOut;
struct hkConstraintQueryIn;
struct hkConstraintQueryOut;

// Scheme block embedded in the generic constraint data (0x40 bytes, hkGenericConstraintSchemeClass.cpp).
// The first four words are the constraint info summary copied out by getConstraintInfo.
struct hkGenericConstraintDataScheme {
    hkConstraintInfo m_info;                    // 0x00
    hkArray<hkVector4> m_data;                  // 0x10
    hkArray<int> m_commands;                    // 0x1C
    hkArray<hkConstraintModifier*> m_modifiers; // 0x28
    hkArray<hkConstraintMotor*> m_motors;       // 0x34

    // Finish-loading form: the member arrays are not default-constructed (the loader owns them).
    hkGenericConstraintDataScheme(hkFinishLoadedObjectFlag flag)
        : m_data(flag), m_commands(flag), m_modifiers(flag), m_motors(flag) {}
};

// Generic constraint data (0x58 bytes, hkGenericConstraintDataClass.cpp). The atoms (a single bridge atom that
// points back at this object) sit at 0x0C; the scheme follows at 0x18.
struct hkGenericConstraintData : hkConstraintData {
    hkBridgeAtoms m_atoms;                  // 0x0C
    hkGenericConstraintDataScheme m_scheme; // 0x18

    HK_DECLARE_REF_ALLOCATOR(0x2A)

    hkGenericConstraintData(hkFinishLoadedObjectFlag flag) __attribute__((never_inline));

    static void finishLoadedObjecthkGenericConstraintData(void* p);
    static void cleanupLoadedObjecthkGenericConstraintData(void* p);
    static const void* getVtablehkGenericConstraintData();

    virtual ~hkGenericConstraintData();

    void getConstraintInfo(hkConstraintInfo* info);
    void getRuntimeInfo(void* unusedA, hkConstraintRuntimeInfo* out);
    // HYPOTHESIS: two-argument buildJacobian; hides the base no-argument virtual.
    void buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
    // Runs the scheme's command stream (see the definition for the opcodes). HYPOTHESIS: the query types.
    void hatchScheme(hkGenericConstraintDataScheme* scheme, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
    hkBool isValid() const;
    int getType() const;
};

// Working state of hatchScheme (built on its stack, 0xBC bytes, empty constructor). The command handlers read the
// world pivots, the constraint basis and the two body bases from it and advance the solver result index.
// HYPOTHESIS: the member names (layout from the handlers and hatchScheme's stores).
struct hkGenericConstraintDataParameters {
    hkVector4 m_pivotAw;                 // 0x00
    hkVector4 m_pivotBw;                 // 0x10
    hkMatrix3 m_constraintBasisW;        // 0x20 (columns indexed by the axis commands)
    hkMatrix3 m_basisAw;                 // 0x50
    hkMatrix3 m_basisBw;                 // 0x80
    const hkTransform* m_rbA;     // 0xB0
    const hkTransform* m_rbB;     // 0xB4
    int m_currentResult;                 // 0xB8 solver result index of the next row

    hkGenericConstraintDataParameters();

    // Angle between two 0x10-byte records selected by a table lookup on the axis index (HYPOTHESIS: layout and table).
    static float calcDeltaAngleAroundAxis(int axis, const u8* base);
};
