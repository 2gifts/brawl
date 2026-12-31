#pragma once

#include <havok/hkArray.h>
#include <havok/hkConstraintAtom.h>
#include <havok/hkConstraintData.h>
#include <havok/hkMemory.h>
#include <havok/hkVector4.h>

// Element of the chain array (32 bytes; the dtor deallocates capacity * 0x20 bytes): the link's pivots in the
// frames of its two bodies.
struct hkBallSocketChainElement {
    hkVector4 m_pivotInA; // 0x00
    hkVector4 m_pivotInB; // 0x10
};

// Ball-and-socket chain constraint data. The array at 0x18 is the chain: its m_size (0x1C) is the chain
// length read by getConstraintInfo/getRuntimeInfo, its capacity word sits at 0x20.
// HYPOTHESIS: the bridge atom at 0x0C is the same bridge layout as hkGenericConstraintData.
struct hkBallSocketChainData : hkConstraintData {
    hkBridgeConstraintAtom m_bridgeAtom;      // 0x0C
    hkArray<hkBallSocketChainElement> m_chain; // 0x18
    hkReal m_tau;                             // 0x24 HYPOTHESIS: names of 0x24-0x30 (the chain builder's parameters)
    hkReal m_damping;                         // 0x28
    hkReal m_cfm;                             // 0x2C
    hkReal m_maxErrorDistance;                // 0x30 handed to the stabilized ball-socket rows
    u8 m_unk34[0xC];                          // 0x34

    HK_DECLARE_REF_ALLOCATOR(0x2A)

    hkBallSocketChainData();
    hkBallSocketChainData(hkFinishLoadedObjectFlag flag) __attribute__((never_inline));
    virtual ~hkBallSocketChainData();

    static void finishLoadedObjecthkBallSocketChainData(void* p);
    static const void* getVtablehkBallSocketChainData();

    virtual hkBool isValid() const { return true; }
    virtual int getType() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, hkConstraintRuntimeInfo& infoOut) const;
    virtual void buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out);
    virtual void getConstraintInfo(hkConstraintInfo* info) const; // slot 10
    // HYPOTHESIS: the name (slot 11, the chain datas' own virtual: the number of links).
    virtual int getNumConstraintInfos() { return m_chain.m_size; }
};
