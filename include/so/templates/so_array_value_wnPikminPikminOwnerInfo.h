#pragma once
#include <StaticAssert.h>
#include <types.h>
#include <mt/mt_vector.h>

// A spot of the line of Pikmin: where the Pikmin walks to, which way it faces and the condition it has to be in.
// HYPOTHESIS: the member names, and the slot as a small class of its own. The compiler-made copy of the info copies the word of
// the condition and then the slot's byte again, which it only does when the slot has a copy or a destructor of its own.
class wnPikminPikminOwnerSlot {
public:
    u8 m_index;

    wnPikminPikminOwnerSlot() { }
    wnPikminPikminOwnerSlot(u8 index) : m_index(index) { }
    wnPikminPikminOwnerSlot& operator=(const wnPikminPikminOwnerSlot& other) {
        m_index = other.m_index;
        return *this;
    }
};

class wnPikminPikminOwnerInfo {
public:
    Vec2fPlainBase m_pos; // 0x0
    float m_lr;           // 0x8
    s32 m_condition : 5;  // 0xC
    wnPikminPikminOwnerSlot m_slot; // 0xD

#ifdef WN_PIKMIN_OWNER_INFO_CTOR
    wnPikminPikminOwnerInfo() {
        m_pos.m_x = 1.0f;
        m_pos.m_y = 1.0f;
        m_lr = 0.0f;
        m_condition = -1;
        m_slot.m_index = 0;
    }
#endif
    // The article reads the facing and the slot through these (the values are loaded before the call's `this`).
    float getLr() const { return m_lr; }
    u8 getSlot() const { return m_slot.m_index; }
#ifdef FT_PIKMIN_FULL_ARTICLES
    wnPikminPikminOwnerInfo() { }
    wnPikminPikminOwnerInfo(const Vec2f& pos, float lr, int condition, const u8& slot) :
        m_pos(pos), m_lr(lr), m_condition(condition), m_slot(slot) { }
#ifdef FT_PIKMIN_OWNER_INFO_DTOR_OUT_OF_LINE
    ~wnPikminPikminOwnerInfo() __attribute__((never_inline)); // BYTES, link order: the fighter unit defines it after its vector helpers
#else
    ~wnPikminPikminOwnerInfo() __attribute__((never_inline)) { } // the fighter unit emits the destructor out of line
#endif
#elif defined(FT_PIKMIN_OWNER_INFO_DTOR)
    ~wnPikminPikminOwnerInfo() { }
#endif
};
static_assert(sizeof(wnPikminPikminOwnerInfo) == 16, "Class is wrong size!");
