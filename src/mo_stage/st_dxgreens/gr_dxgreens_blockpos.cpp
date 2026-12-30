#define YK_DAMAGE_NULL_TRANSACTOR_LATE
#define YK_DAMAGE_NULL_TRANSACTOR_FREE
#define SO_ARRAY_FIXED_PURE_IS_NULL
#define SO_COLLISION_ATTACK_ABSOLUTE_DTOR_OUT_OF_LINE
#define SO_ARRAY_NULL_IN_CLASS
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS
#define YK_STAGE_NO_BIND_TAIL // BYTES: the original soDamageTransactorNull vtable of this REL has no isBindStatus/isBuryStatus/isSpeedDamage slots
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the stage RELs that also hold the damage module
#define SO_COLLISION_GROUP_ALIGNED // soArrayVector<soCollisionGroup, 30> places its elements 4-aligned
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies it member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates
#define GR_UNIT_CLASS_FIRST // BYTES: the stage class is defined before the so/yk classes (their weak vtables and RTTI come first in .data)
#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the hit-object arrays (see so_collision_hit_module_impl.h)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define YK_DAMAGE_ARRAY_TOP_LEVEL // BYTES: weak order of the damage records (see yk_normal.h)
#define IP_NULL_INPUT_CONT_NO // IpNull inherits Input's inline getContNo here, so Input's vtable is local
#define SO_DAMAGE_IMPLICIT_DTOR // BYTES: the damage record's destructor is generated late (see so_damage.h)
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances (see so_event_presenter.h)
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: emit the attack observer wrapper last
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders (weak copy order of the hit-object arrays)

// BYTES: declare both bases first so each template's destructors stay together.
template <class T> class soArrayFixed;
template <class T> class soArrayContractible;
#include <types.h>
template <u32 N> struct ykDamageArray; // BYTES: declared first, so the damage array comes last in the pending-template sweep

#include <st_dxgreens/gr_dxgreens.h>
#include <so/so_array.h>

// BYTES: the interfaces instantiate before the target vectors. RTTI is emitted in reverse order.
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soDamage;
static_assert(sizeof(soArray<soCollisionGroup>) == 4, "Array interface size");
static_assert(sizeof(soArray<soCollisionHitPart>) == 4, "Array interface size");
static_assert(sizeof(soArray<soCollisionHitGroup>) == 4, "Array interface size");
#include <so/collision/so_collision_hit_part.h>
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
static_assert(sizeof(soArray<soCollisionAttackPart>) == 4, "Array interface size");
static_assert(sizeof(soArrayNull<soCollisionAttackAbsolute>) == 4, "Null array size");
#include <so/collision/so_collision_attack_part.h>
static_assert(sizeof(soArray<soDamage>) == 4, "Array interface size");

#include <gm/gm_global.h>
#include <so/event/so_event_system.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <ip/input.h>
#include <ip/ip_null.h>
#include <so/link/so_link_event_presenter.h>
#include <so/stageobject.h>
#include <so/damage/so_damage_transactor_actor.h>
#include <so/damage/so_damage_transactor_null.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/so_module_accesser.h>
#include <yk/yakumono.h>
#include <cm/cm_quake.h>
#include <ec/ec_mgr.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <snd/snd_system.h>
#include <string.h>
#include <so/collision/so_collision_hit_module_impl.h>

// BYTES: the no-hit specialization emits its methods before the hit object's destructor.
template <class TAttackConfig, class THitConfig> class ykNormal;
template <class TAttackConfig, soCollision::Category Cat, u32 P, u32 G, class M, u32 Mask, bool b1>
class ykNormal<TAttackConfig, soCollisionHitModuleBuildConfig<Cat, P, G, M, Mask, b1> >;
#include <yk/yk_no_hit_normal.h>
#include <yk/yk_normal.h>

#include <st_dxgreens/st_dxgreens.h>

// MATCH-ONLY: a flag of the Yakumono the gimmick switches on after creating it
struct dxgreensYakumonoFlags {
    u8 _pad[0xA4];
    unsigned char m_flag : 1;
    unsigned char m_rest : 7;
};

grDxGreensBlockPos* grDxGreensBlockPos::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grDxGreensBlockPos* ground = new (Heaps::StageInstance) grDxGreensBlockPos(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grDxGreensBlockPos::grDxGreensBlockPos(const char* taskName) : grDxGreens(taskName) {
    m_blockData = NULL;
    m_posBlock = NULL;
    m_posMade = 0;
    memset(m_attackOn, 0, sizeof(m_attackOn));
    memset(m_posX, 0, sizeof(m_posX));
    m_yakumonoMade = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_simpleSets = NULL;
    m_dataGroups = NULL;
    m_data = NULL;
    m_workAttack = NULL;
    m_yakumonoAttack = NULL;
    memset(m_node, 0, sizeof(m_node));
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
}

grDxGreensBlockPos::~grDxGreensBlockPos() {
    if (m_hitData != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitData);
    }
    m_hitData = NULL;
    if (m_hitSimple != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitSimple);
    }
    m_hitSimple = NULL;
    if (m_simpleSets != NULL) {
        delete[] reinterpret_cast<u8*>(m_simpleSets);
    }
    m_simpleSets = NULL;
    if (m_dataGroups != NULL) {
        delete[] m_dataGroups;
    }
    m_dataGroups = NULL;
    if (m_data != NULL) {
        delete m_data;
    }
    m_data = NULL;
    if (m_workAttack != NULL) {
        delete m_workAttack;
    }
    m_workAttack = NULL;
}

void grDxGreensBlockPos::preExit() {
    if (m_yakumonoAttack != NULL) {
        m_yakumonoAttack->deactivate();
    }
    grYakumono::preExit();
}

void grDxGreensBlockPos::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updatePos(deltaFrame);
    }
}

// Creates the hit objects the first time (and switches the hit spheres off) and afterwards follows the state of the blocks:
// a block that was hit (3) breaks (4) and, when it is a hard one, attacks; a block at rest (2) can be hit; a block that
// is gone (7) takes its attack away.
void grDxGreensBlockPos::updateYakumono(float deltaFrame) {
    if (m_yakumonoMade == 1) {
        for (u8 column = 0; column < 6; column++) {
            for (u8 row = 0; row < 5; row++) {
                stDxGreensBlockData* block = &m_blockData[row + column * 5];
                switch (block->m_state) {
                case 2:
                    enableHit(block->m_index + column * 5, 0);
                    break;
                case 3:
                    block->m_state = 4;
                    if (block->m_hard == 1) {
                        setAttack(column, row);
                        m_attackOn[column * 5 + row] = 1;
                        Vec3f offset(0.0f, 0.0f, 0.0f);
                        cmReqQuake(cmQuake::Amplitude_L, &offset);
                    } else {
                        Vec3f offset(0.0f, 0.0f, 0.0f);
                        cmReqQuake(cmQuake::Amplitude_S, &offset);
                        g_sndSystem->playSE(SndID(0x1DBA), 0, 0, 0, -1);
                    }
                    break;
                case 7:
                    if (m_attackOn[column * 5 + row] == 1) {
                        m_yakumonoAttack->clearAttack(row + column * 5);
                        m_attackOn[column * 5 + row] = 0;
                    }
                    break;
                }
            }
        }
    } else {
        setHit();
        if (m_yakumono != NULL) {
            m_yakumonoMade = 1;
            for (u8 column = 0; column < 6; column++) {
                for (u8 row = 0; row < 5; row++) {
                    disableHit(row + column * 5, 0);
                }
            }
        }
    }
}

// Publishes the positions of the blocks (the node plus a few units) to the stage the first time.
void grDxGreensBlockPos::updatePos(float deltaFrame) {
    if (m_posMade != 1) {
        for (u8 column = 0; column < 6; column++) {
            for (u8 row = 0; row < 5; row++) {
                Vec3f pos;
                getNodePosition(&pos, 0, m_nodeGrid[column][row]);
                pos.m_y += 3.75f;
                Vec3f* dst = &m_posBlock[row + column * 5];
                dst->m_x = pos.m_x;
                dst->m_y = pos.m_y;
                dst->m_z = pos.m_z;
                m_posXGrid[column][row] = pos.m_x;
            }
        }
        m_posMade = 1;
    }
}

bool grDxGreensBlockPos::setNode() {
    if (!grGimmick::setNode()) {
        return false;
    }
    m_node[0] = getNodeIndex(0, "BlockN3");
    m_node[1] = getNodeIndex(0, "BlockN4");
    m_node[2] = getNodeIndex(0, "BlockN9");
    m_node[3] = getNodeIndex(0, "BlockN10");
    m_node[4] = getNodeIndex(0, "BlockN15");
    m_node[5] = getNodeIndex(0, "BlockN2");
    m_node[6] = getNodeIndex(0, "BlockN5");
    m_node[7] = getNodeIndex(0, "BlockN8");
    m_node[8] = getNodeIndex(0, "BlockN11");
    m_node[9] = getNodeIndex(0, "BlockN14");
    m_node[10] = getNodeIndex(0, "BlockN1");
    m_node[11] = getNodeIndex(0, "BlockN6");
    m_node[12] = getNodeIndex(0, "BlockN7");
    m_node[13] = getNodeIndex(0, "BlockN12");
    m_node[14] = getNodeIndex(0, "BlockN13");
    m_node[15] = getNodeIndex(0, "BlockN28");
    m_node[16] = getNodeIndex(0, "BlockN27");
    m_node[17] = getNodeIndex(0, "BlockN22");
    m_node[18] = getNodeIndex(0, "BlockN21");
    m_node[19] = getNodeIndex(0, "BlockN16");
    m_node[20] = getNodeIndex(0, "BlockN29");
    m_node[21] = getNodeIndex(0, "BlockN26");
    m_node[22] = getNodeIndex(0, "BlockN23");
    m_node[23] = getNodeIndex(0, "BlockN20");
    m_node[24] = getNodeIndex(0, "BlockN17");
    m_node[25] = getNodeIndex(0, "BlockN30");
    m_node[26] = getNodeIndex(0, "BlockN25");
    m_node[27] = getNodeIndex(0, "BlockN24");
    m_node[28] = getNodeIndex(0, "BlockN19");
    m_node[29] = getNodeIndex(0, "BlockN18");
    return true;
}

// Builds the hit objects: the first one has a hit sphere on every block node (and the damage module that tells which one
// was hit), the second one holds the attacks of the blocks and follows the first one.
void grDxGreensBlockPos::setHit() {
    // BYTES: raw storage (no element construction, no array cookie). grEarthPelletFlower and grGWChefEtc
    // array-construct the same types, so this unit's original allocated untyped bytes.
    m_hitData = reinterpret_cast<soCollisionHitData*>(new (Heaps::StageInstance) u8[sizeof(soCollisionHitData) * 30]);
    m_hitSimple = reinterpret_cast<soCollisionHitData::Simple*>(new (Heaps::StageInstance) u8[sizeof(soCollisionHitData::Simple) * 30]);
    m_simpleSets = reinterpret_cast<soSet<soCollisionHitData::Simple>*>(new (Heaps::StageInstance) u8[sizeof(soSet<soCollisionHitData::Simple>) * 30]);
    m_dataGroups = new (Heaps::StageInstance) ykDataGroup[30];
    m_data = new (Heaps::StageInstance) ykData;
    Vec3f pos(0.0f, 0.0f, 0.0f);
    u8 column, row;
    u8 index = 0;
    for (column = 0; column < 6; column++) {
        for (row = 0; row < 5; row++, index++) {
            u8 idx = index;
            m_hitData[idx].m_startOffsetPos.m_x = 0.0f;
            m_hitData[idx].m_startOffsetPos.m_y = 3.75f;
            m_hitData[idx].m_startOffsetPos.m_z = 0.0f;
            m_hitData[idx].m_endOffsetPos.m_x = 0.0f;
            m_hitData[idx].m_endOffsetPos.m_y = 3.75f;
            m_hitData[idx].m_endOffsetPos.m_z = 0.0f;
            m_hitData[idx].m_size = 6.0f;
            m_hitData[idx].m_shapeType = soCollision::Shape_Capsule;
            m_hitSimple[idx] = m_hitData[idx];
            m_hitSimple[idx].m_height = soCollisionHitData::Height_Low;
            m_hitSimple[idx].m_nodeIndex = m_nodeGrid[column][row];
            m_simpleSets[idx].m_elements = &m_hitSimple[idx];
            m_simpleSets[idx].m_size = 1;
            m_dataGroups[idx].m_hitDataSimpleSet = m_simpleSets + idx;
            m_dataGroups[idx].m_hitGroupIndex = idx;
        }
    }
    m_data->m_dataGroups = m_dataGroups;
    m_data->m_dataGroupNum = 30;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_pos = &pos;
    info.m_work = m_data;
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 30, 30, soCollisionHitModuleImpl, 0x3FF, true> >
        HitConfig;
    HitConfig* yakumono = new (Heaps::StageInstance) HitConfig(&info);
    setYakumono(yakumono);

    m_workAttack = new (Heaps::StageInstance) grDxGreensWork;
    m_workAttack->unk0 = 0;
    m_workAttack->unk4 = 0;
    ykInitInfo infoAttack = { 0, 0, 0x11, 0, 0 };
    infoAttack.m_ground = this;
    infoAttack.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    infoAttack.m_pos = &pos;
    infoAttack.m_work = m_workAttack;
    typedef ykNoHitNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 30, 0, soCollisionAttackModuleImpl, 1, false, true> >
        AttackConfig;
    AttackConfig* attack = new (Heaps::StageInstance) AttackConfig(&infoAttack);
    m_yakumonoAttack = attack;
    reinterpret_cast<dxgreensYakumonoFlags*>(attack)->m_flag = 1;
    m_yakumonoAttack->initAttackPosXWork(reinterpret_cast<int>(m_posX), 30);
    gfTask* attackTask = m_yakumonoAttack;
    attackTask->m_connectedTask = this;
    if (m_attachedTask == NULL) {
        m_attachedTask = attackTask;
    } else {
        gfTask* last = m_attachedTask;
        while (last->m_nextTask != NULL) {
            last = last->m_nextTask;
        }
        last->m_nextTask = attackTask;
    }
}

// The block breaks: it makes the stage shake and burns an attack of its own when it is a hard one.
// BYTES: the two transactor destructors follow the absolute attack destructor.
soCollisionAttackAbsolute::~soCollisionAttackAbsolute() { }

inline soDamageTransactor* ykGetNullDamageTransactor() {
    static soDamageTransactorNull sNull;
    return &sNull;
}

void grDxGreensBlockPos::setAttack(u8 column, u8 row) {
    if (reinterpret_cast<u8(*)[5]>(m_attackOn)[column][row] != 1) {
        soCollisionAttackData attack(1.0f);
        u32 idx = column * 5 + row;
        stDxGreensBlockData* block = &m_blockData[idx];
        if (block != NULL) {
            Vec3f offset(block->m_pos.m_x, block->m_pos.m_y, 0.0f);
            setAttackGimmickDetails(&attack, 20, &offset, 15.0f, 361,
                50, 0, 78, 1.0f, 1.0f, 1.0f, 0,
                0x3FF, 7, false, 15,
                soCollisionAttackData::Attribute_Fire, soCollisionAttackData::Sound_Level_Large,
                soCollisionAttackData::Sound_Attribute_Fire,
                false, false, false, true, false, false, 0, 60,
                false, false, false, soCollisionAttackData::Lr_Check_Pos,
                false, false, false, false, false, soCollisionAttackData::Region_None, false);
            m_yakumonoAttack->setAttack(idx, 0, &attack);
            reinterpret_cast<u8(*)[5]>(m_attackOn)[column][row] = 1;
        }
    }
}

// A fighter hit one of the blocks (the index of the hit sphere tells which one): it breaks, the stage shakes and the hit
// sphere is switched off.
void grDxGreensBlockPos::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    m_yakumono->getDamage();
    disableHit(index, 0);
    u8 column;
    u8 row;
    if (index < 5) {
        column = 0;
        row = index;
    } else if (index < 10) {
        column = 1;
        row = index - 5;
    } else if (index < 15) {
        column = 2;
        row = index - 10;
    } else if (index < 20) {
        column = 3;
        row = index - 15;
    } else if (index < 25) {
        column = 4;
        row = index - 20;
    } else {
        column = 5;
        row = index - 25;
    }
    stDxGreensBlockData* block;
    for (u8 i = 0; i < 5; i++) {
        block = &m_blockData[i + column * 5];
        if (block->m_index == row) {
            switch (block->m_state) {
            case 2:
                block->m_state = 4;
                if (block->m_hard == 1) {
                    setAttack(column, row);
                    Vec3f offset(0.0f, 0.0f, 0.0f);
                    cmReqQuake(cmQuake::Amplitude_L, &offset);
                    g_ecMgr->setEffect(static_cast<EfID>(0x5E0003), &block->m_posTgt);
                    g_sndSystem->playSE(SndID(0x50), 0, 0, 0, -1);
                } else {
                    Vec3f offset(0.0f, 0.0f, 0.0f);
                    cmReqQuake(cmQuake::Amplitude_S, &offset);
                    g_ecMgr->setEffect(static_cast<EfID>(0x5E0004), &block->m_posTgt);
                    g_sndSystem->playSE(SndID(0x1DBA), 0, 0, 0, -1);
                }
                break;
            }
        }
    }
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off
