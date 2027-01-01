#pragma once

// SHADOW of BrawlHeaders so/collision/so_collision_log.h (-I include comes first): the task category is a plain byte,
// not BrawlHeaders' enum bit-field (which loads with lwz/extract and builds logs through a word on the stack).

#include <StaticAssert.h>
#include <types.h>
#ifndef SO_STATUS_MODULE_IMPL_DEFINE_CTOR // The status module includes gfTask after its observers for RTTI order.
#include <gf/gf_task.h>
#endif
#include <mt/mt_vector.h>

#ifdef YK_YAKUMONO_PARTS
// MATCH-ONLY: the Yakumono copies the log with unsigned halves and no tail byte (word/half/byte layout of the stage RELs).
class soCollisionLog {
public:
    u32 unk0, unk4, unk8, unkc, unk10, unk14, unk18;
    u16 unk1c, unk1e;
    u8 unk20, unk21, unk22, unk23, unk24, unk25, unk26, unk27, unk28, unk29, unk2a;
};
#elif defined(SO_ATTACK_PLAIN_OFFSET)
// BYTES: the damage module copies a log part by part (the first two words, then every member; the position as words
// and no tail byte), and fills a log through a pointer to the part that starts at offset 8: the attacker's task id
// and category are read before the first store and kept in registers. So a log is two parts.
struct soCollisionLogLink {
    int _0; // HYPOTHESIS: the log's link in the collision manager's lists (never written by the damage module)
    int _4;
};

class soCollisionLogInfo {
public:
    int _8; // HYPOTHESIS: the id of the collision group (soCollision.cpp writes it)
    int m_taskId;
    float m_pos[3];
    u16 m_life; // BYTES: copied with lhz
    u16 m_30;
    s8 m_teamNo;
    // HYPOTHESIS: what the collision touched: 0 a hurtbox, 1 a target with its own reaction frame, 2 a shield, 3 a
    // reflector (every reader compares it unsigned).
    u8 m_kind;
    u8 m_taskCategory; // a gfTask::Category kept in a byte (every reader loads it with lbz)
    u8 _35; // HYPOTHESIS: nonzero for a valid collision part (ftUtil::isCounterShield)
    u8 m_collsionIndex;
    u8 m_damageIndex;
    char _38;
    bool m_isAbsolute;
    char _40;
    bool _41; // HYPOTHESIS: a flag (soSoundModuleImpl tests it against true)
    char _42;

    // The same member order as the collision unit's log writer (so_collision.cpp).
    void set(int groupId, int taskId, u8 taskCategory, s8 teamNo, int kind, u8 groupIndex, u8 collisionIndex,
             u8 damageIndex, const Vec3f& pos, bool isAbsolute, char unk40, bool unk41, u8 unk42) {
        _8 = groupId;
        m_taskId = taskId;
        m_taskCategory = taskCategory;
        m_teamNo = teamNo;
        m_kind = kind;
        _35 = groupIndex;
        m_life = 0;
        m_collsionIndex = collisionIndex;
        m_damageIndex = damageIndex;
        m_30 = 0;
        _38 = 0;
        m_pos[0] = pos.m_x;
        m_pos[1] = pos.m_y;
        m_pos[2] = pos.m_z;
        m_isAbsolute = isAbsolute;
        _40 = unk40;
        _41 = unk41;
        _42 = unk42;
    }
};

class soCollisionLog : public soCollisionLogLink, public soCollisionLogInfo { }; // size 44
#else
class soCollisionLog {
public:
#ifdef SO_COLLISION_MANAGER_IMPL
    ~soCollisionLog();
#endif
#ifdef SO_ATTACK_PLAIN_OFFSET
    // BYTES: the damage module copies a log memberwise: these three and the position as words, and no tail byte.
    int _0;
    int _4;
    int _8; // HYPOTHESIS: the id of the collision group (soCollision.cpp writes it)
#else
    char _spacer[12];
#endif
    int m_taskId;
#if defined(SO_COLLISION_MANAGER_IMPL) || defined(SO_ATTACK_PLAIN_OFFSET)
    // BYTES: the log pool has no per-element constructor. Vec3f's default constructor is nontrivial.
    float m_pos[3];
#else
    Vec3f m_pos;
#endif
#ifdef SO_ATTACK_PLAIN_OFFSET
    u16 m_life; // BYTES: copied with lhz
    u16 m_30;
#else
    short m_life;
    short m_30;
#endif
    s8 m_teamNo;
    // HYPOTHESIS: what the collision touched: 0 a hurtbox, 1 a target with its own reaction frame, 2 a shield, 3 a
    // reflector (every reader compares it unsigned).
    u8 m_kind;
    u8 m_taskCategory; // a gfTask::Category kept in a byte (every reader loads it with lbz)
    u8 _35; // HYPOTHESIS: nonzero for a valid collision part (ftUtil::isCounterShield)
    u8 m_collsionIndex;
    u8 m_damageIndex;
    char _38;
    bool m_isAbsolute;
    char _40;
    bool _41; // HYPOTHESIS: a flag (soSoundModuleImpl tests it against true)
    char _42;
#ifndef SO_ATTACK_PLAIN_OFFSET
    char _43[1];
#endif

}; // size 44
#endif
static_assert(sizeof(soCollisionLog) == 44, "Class is wrong size!"); // size 44
