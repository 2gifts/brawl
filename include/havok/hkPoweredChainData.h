#pragma once

#include <havok/hkArray.h>
#include <havok/hkBase.h>
#include <havok/hkConstraintAtom.h>
#include <havok/hkConstraintData.h>
#include <havok/hkQuaternion.h>

// The destructor releases the three motors at +0x40 and deallocates 0x50 bytes per link.
struct hkPoweredChainElement {
    // HYPOTHESIS: member names inferred from the per-link transforms in buildJacobian.
    hkVector4 m_pivotInA;
    hkVector4 m_pivotInB;
    hkQuaternion m_target;
    hkQuaternion m_rotation;
    hkConstraintMotor* m_motors[3];
    hkBool m_switchBodies;
    u8 m_unk4D[3];
};

struct hkPoweredChainData : hkConstraintData {
    hkBridgeConstraintAtom m_bridgeAtom; // 0x0C
    hkArray<hkPoweredChainElement> m_chain; // 0x18
    hkReal m_tau;                       // 0x24
    hkReal m_damping;                   // 0x28
    hkReal m_cfm[4];                    // 0x2C
    hkReal m_maxErrorDistance;          // 0x3C

    HK_DECLARE_REF_ALLOCATOR(0x2A)

    hkPoweredChainData(hkFinishLoadedObjectFlag flag) __attribute__((never_inline));
    virtual ~hkPoweredChainData();

    static void finishLoadedObjecthkPoweredChainData(void* p);
    static void cleanupLoadedObjecthkPoweredChainData(void* p);
    static const void* getVtablehkPoweredChainData();

    virtual hkBool isValid() const { return true; }
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, hkConstraintRuntimeInfo& out) const;
    virtual hkSolverResults* getSolverResults(hkConstraintRuntime* runtime) const;
    virtual void buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
    virtual void getConstraintInfo(hkConstraintInfo* info) const;
    // HYPOTHESIS: slot 11 names the link count, as in hkBallSocketChainData.
    virtual int getNumConstraintInfos() { return m_chain.m_size; }

    void* getConstraintFlags(void* base) const;
    void* getMotorRuntimeQuaternions(void* base) const;
};
