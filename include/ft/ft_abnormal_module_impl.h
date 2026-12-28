#pragma once

// The fighter abnormal (status ailment) module of sora_melee. Vtable order from its vtable in sora_melee's data:
// isNull, the destructor, activate, update, getAttackPowerMul, getDamageReactionMul, isStatus, set, clear, clearAll.
// (ft/builder/ft_dol_types.h keeps an opaque copy of this class for the fighter RELs; a unit includes one or the other.)

#include <StaticAssert.h>
#include <so/so_null.h>
#include <types.h>

#define FT_ABNORMAL_MODULE_IMPL_FULL

// MATCH-ONLY (opt-in, the unit with these bodies): the table and type information belong to another object. Pure
// virtuals are never the key function, so isStatus (defined elsewhere) becomes it; slot order is unchanged.
#ifdef FT_ABNORMAL_MODULE_UNIT
#define FT_ABNORMAL_UNIT_PURE = 0
#else
#define FT_ABNORMAL_UNIT_PURE
#endif

class soModuleAccesser;

// HYPOTHESIS: the names. Parameters of ailment 0 (the power and reaction multipliers it applies).
struct ftAbnormalParam0 {
    float m_attackPowerMul;      // 0x0
    float m_damageReactionMul;   // 0x4
    float m_8;
    float m_c;
    float m_10;

    ftAbnormalParam0& operator=(const ftAbnormalParam0& other) {
        m_attackPowerMul = other.m_attackPowerMul;
        m_damageReactionMul = other.m_damageReactionMul;
        m_8 = other.m_8;
        m_c = other.m_c;
        m_10 = other.m_10;
        return *this;
    }
};
static_assert(sizeof(ftAbnormalParam0) == 0x14, "Class is wrong size!");

// HYPOTHESIS: the weights of the six actions update picks from (set copies them as one block).
struct ftAbnormalWeights {
    int m_weights[6];
};

// HYPOTHESIS: the names. Parameters of ailment 1 (a timed random effect; update picks one of six weighted actions).
struct ftAbnormalParam1 {
    int m_interval;      // 0x0: frames between rolls
    int m_4;
    float m_rateFirst;   // 0x8: the roll probability after a set
    float m_rate;        // 0xC: the roll probability afterwards
    int m_10;
    float m_14;
    int m_18;
    int m_1c;
    ftAbnormalWeights m_weights; // 0x20

    ftAbnormalParam1& operator=(const ftAbnormalParam1& other) {
        m_interval = other.m_interval;
        m_4 = other.m_4;
        m_rateFirst = other.m_rateFirst;
        m_rate = other.m_rate;
        m_10 = other.m_10;
        m_14 = other.m_14;
        m_18 = other.m_18;
        m_1c = other.m_1c;
        m_weights = other.m_weights;
        return *this;
    }
};
static_assert(sizeof(ftAbnormalParam1) == 0x38, "Class is wrong size!");

// HYPOTHESIS: the names. The kind and sub kind an ailment slot was set with (-1: off).
struct ftAbnormalSlot {
    s8 m_kind;
    s8 m_subKind;
};

class ftAbnormalModuleImpl : public soNull, public soNullable {
public:
    ftAbnormalModuleImpl(soModuleAccesser* moduleAccesser);
    virtual ~ftAbnormalModuleImpl() FT_ABNORMAL_UNIT_PURE;
    virtual void activate() FT_ABNORMAL_UNIT_PURE;
    virtual void update() FT_ABNORMAL_UNIT_PURE;
    virtual float getAttackPowerMul() FT_ABNORMAL_UNIT_PURE;
    virtual float getDamageReactionMul() FT_ABNORMAL_UNIT_PURE;
    virtual bool isStatus(int index);
    virtual void set(int index, int kind, int subKind, void* param);
    virtual void clear(int index, int subKind);
    virtual void clearAll();

    soModuleAccesser* m_moduleAccesser; // 0xC
    ftAbnormalParam0 m_param0;          // 0x10
    ftAbnormalParam1 m_param1;          // 0x24
    int m_count;                        // 0x5C
    float m_rate;                       // 0x60
    ftAbnormalSlot m_slots[2];          // 0x64
};
static_assert(sizeof(ftAbnormalModuleImpl) == 0x68, "Class is wrong size!");
