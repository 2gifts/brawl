#pragma once

#include <havok/hkArray.h>
#include <havok/hkClass.h>
#include <havok/hkMap.h>

// Computes member offsets / object sizes of reflected classes for a given target platform layout.
struct hkStructureLayout {
    struct LayoutRules {
        u8 m_bytesInPointer;                 // 0x00
        u8 m_littleEndian;                   // 0x01 (a byte: hkBool would make the ctor copy memberwise)
        u8 m_reusePaddingOptimization;       // 0x02
        u8 m_emptyBaseClassOptimization;     // 0x03
    };

    LayoutRules m_rules;  // 0x00

    // const: the ctor loads all four bytes before storing them. The hkBool(false) initializer is still a dynamic
    // init (the unit's __sinit stores the byte), so the object stays in .sdata.
    static const LayoutRules HostLayoutRules;

    hkStructureLayout();
    void computeMemberOffsetsInplace(hkClass* klass, hkPointerMapBase<hkUlong>& done);
};
