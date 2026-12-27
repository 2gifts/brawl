#pragma once

#include <so/resource/so_resource_module_impl.h>
#include <types.h>
#ifdef IT_RESOURCE_MODULE_REF_BASE
#include <so/resource/so_resource_module_ref.h>

class itArchive;

// BYTES: the item resource module is a resource-module reference (the embedded impl at 0xC is the default target).
// Gated: other units still see the original (impl-based) layout.
struct itResourceModuleAllParam {
    void* first;
    void** table;
};

struct itResourceModuleParam34 {
    float unk0[42];
    u8 unkA8[0x40];
    void* unkE8;
    void* unkEC;
};

class itResourceModuleImpl : public soResourceModuleRef {
public:
    itResourceModuleAllParam* unk2C;
    void* unk30;
    itResourceModuleParam34* unk34;
    void* unk38;

    itResourceModuleImpl(itArchive* archive, u8 group, soResourceIdAccesser* accesser);
    virtual ~itResourceModuleImpl();
    void reset(itArchive* archive, u8 group);
};
#else
// HYPOTHESIS: the item's own parameter block: the node it turns around, then the per-variation tables of its extended parameters.
struct itSubParam {
    u8 unk0[4];
    s32 m_rotateNodeIndex; // 0x4
    s32* m_ints;           // 0x8
    u32 m_intNum;          // 0xC
    float* m_floats;       // 0x10
    u32 m_floatNum;        // 0x14
};

class itResourceModuleImpl : public soResourceModuleImpl {
public:
    // HYPOTHESIS: resource parameter layouts inferred from the item constant lookups.
    u8 unk18[0x18];
    struct {
        float unk0[16];
        s32 unk40[8];
        void** unk60;
    }* unk30;
    struct {
        float unk0[42];
        s32 unkA8[14];
        u8 unkE0[0xC];
        itSubParam* unkEC;
    }* unk34;
    struct {
        void* unk0;
        s32 unk4; // the number of motions
        void* unk8;
        s32 unkC; // the number of statuses
        void* unk10;
        void* unk14;
        void* unk18;
        void* unk1C;
        void* unk20;
        void* unk24;
        void* unk28;
        void* unk2C;
        void* unk30;
        void* unk34;
        void* unk38;
        s32 unk3C; // the model flag
    }* unk38;
};
#endif
