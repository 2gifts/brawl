#define YK_STAGE_NO_BIND_TAIL // BYTES: the vtable of soDamageTransactorNull stops at checkDownDamage in this REL (see so_damage_transactor_actor.h)
#define IP_NULL_INPUT_CONT_NO // IpNull inherits Input's inline getContNo in this REL, so the vtable of Input is local
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates

#define GR_UNIT_CLASS_FIRST // BYTES: the stage class is defined before the so/yk classes (their weak vtables and RTTI come first in .data)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_ARRAY_NULL_IN_CLASS // BYTES: the null array's members come out before the vectors' (see so_array.h)
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays (see so_collision_attack_module_impl.h)
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances (see so_event_presenter.h)
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all

#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS
#define YK_DAMAGE_ARRAY_TOP_LEVEL
#define SO_DAMAGE_IMPLICIT_DTOR
// BYTES: the original declares these two array templates first: the template sweep then emits the array base
// destructors (referenced only by their vtables) with the other destructors, template by template.
template <class T> class soArrayFixed;
template <class T> class soArrayContractible;

#include <types.h>
template <u32 N> struct ykDamageArray;
#include <st_mansion/gr_mansion_pillar.h>
#include <so/so_array.h>

// MATCH-ONLY: never called. The original instantiates these array classes first, in this order: their RTTI follow the
// vector instances in .data in reverse order, and the isEmpty copies of the fixed arrays come out in the same order.
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class clTarget;
class soDamage;
inline s32 instantiateGroupArray(soArray<soCollisionGroup>* array) { return array->size(); }
inline s32 instantiateHitPartArray(soArray<soCollisionHitPart>* array) { return array->size(); }
inline s32 instantiateHitGroupArray(soArray<soCollisionHitGroup>* array) { return array->size(); }
inline s32 instantiateTargetArray(soArray<clTarget>* array) { return array->size(); }
#include <so/collision/so_collision_hit_part.h> // BYTES: the hit part (its target vector) between the hit and attack arrays
inline s32 instantiatePartArray(soArray<soCollisionAttackPart>* array) { return array->size(); }
inline s32 instantiateAbsoluteArray(soArrayNull<soCollisionAttackAbsolute>* array) { return static_cast<soArray<soCollisionAttackAbsolute>*>(array)->size(); }
#include <so/collision/so_collision_attack_part.h> // BYTES: ... the attack part (its target vector) before the damage array
inline s32 instantiateDamageArray(soArray<soDamage>* array) { return array->size(); }

// BYTES: the so classes in the original's definition order (their RTTI and vtables are placed in reverse order)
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
// MATCH-ONLY: never called. The event unit's RTTI name follows the anim command observer's in .data.
inline soEventUnit* toEventUnit(soEventObserver<soAnimCmdEventObserver>* observer) { return dynamic_cast<soEventUnit*>(observer); }

#include <yk/yk_normal.h>
#include <cm/cm_quake.h>
#include <ec/ec_mgr.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <mt/mt_trig.h>
#include <snd/snd_system.h>
#include <types.h>
#include <so/damage/so_damage.h>

#include <st_mansion/gr_mansion_pillar.h>
#include <st_mansion/gr_mansion_util.h>

grMansionPillar* grMansionPillar::create(int modelIndex, const char* nodeName, const char* taskName) {
    grMansionPillar* ground = new (Heaps::StageInstance) grMansionPillar(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(modelIndex);
        ground->setTgtNode(nodeName);
    }
    return ground;
}

grMansionPillar::grMansionPillar(const char* taskName) : grMansion(taskName), unk1A8() {
    unk158 = 0;
    unk15C = 0.0f;
    unk160 = 0;
    unk164 = NULL;
    unk168 = NULL;
    unk16C = NULL;
    unk170 = 0.0f;
    unk174 = 0.0f;
    unk178 = 0.0f;
    unk17C = 0.0f;
    unk180 = 0.875f;
    unk184 = 0;
    unk188 = 0.0f;
    unk18C = 1;
    unk190 = 0.0f;
    unk194 = NULL;
    unk198 = NULL;
    unk19C = NULL;
    unk1A0 = NULL;
    unk1A4 = NULL;
    unk1B0 = 0;
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(0x15);
    if (g_GameGlobal->m_modeMelee == NULL) {
        return;
    }
    if (mansionMeleeInitData()->m_gameMode != MANSION_MODE_EVENT) {
        return;
    }
    if (mansionMeleeInitData()->m_event == MANSION_EVENT_ID) {
        unk1B0 = 1;
    }
}

grMansionPillar::~grMansionPillar() {
    if (unk194 != NULL) {
        delete unk194;
    }
    unk194 = NULL;
    if (unk198 != NULL) {
        delete unk198;
    }
    unk198 = NULL;
    if (unk19C != NULL) {
        delete unk19C;
    }
    unk19C = NULL;
    if (unk1A0 != NULL) {
        delete unk1A0;
    }
    unk1A0 = NULL;
    if (unk1A4 != NULL) {
        delete unk1A4;
    }
    unk1A4 = NULL;
}

void grMansionPillar::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    setNode();
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateShake(deltaFrame);
        updateDestroy(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The hit object is made when the pillar is first updated (the stage data is there); after that it follows the place of the
// pillar.
void grMansionPillar::updateYakumono(float deltaFrame) {
    if (unk164 != NULL && getStageData() != NULL) {
        if (unk158 == 1) {
            setPos(unk164->m_x, unk164->m_y, unk164->m_z);
        } else {
            setHit();
            if (m_yakumono != NULL) {
                setPos(unk164->m_x, unk164->m_y, unk164->m_z);
                disableHit(0, 0);
                setHP();
                unk158 = 1;
            }
        }
    }
}

// MATCH-ONLY: the angle is multiplied at run time (degrees to radians)
static inline float mansionDegToRad(float deg) {
    return deg * 0.017453292f;
}

// While the pillar shakes (after a hit) the model is moved a bit every third frame, in a direction that is drawn at random.
void grMansionPillar::updateShake(float deltaFrame) {
    unk170 -= deltaFrame;
    if (unk170 <= 0.0f) {
        unk170 = 0.0f;
    }
    if (unk170 > 0.0f) {
        u32 frame = static_cast<u32>(unk170);
        float rem = frame % 3;
        if (rem == 0.0f) {
            float sin;
            float cos;
            float toRad;
            float deg = 90.0f;
            toRad = 0.017453292f;
            mtSinCosf(toRad * deg, &sin, &cos);
            float amount = 0.5f + randf() * 0.8f;
            unk174 = amount * cos;
            unk178 = amount * sin;
            unk17C = 0.0f;
        }
    } else {
        unk174 = 0.0f;
        unk178 = 0.0f;
        unk17C = 0.0f;
    }
}

// The pillar waits to be broken (the hit points are gone), falls (with a crash) and comes back later.
void grMansionPillar::updateDestroy(float deltaFrame) {
    unk154 -= deltaFrame;
    if (unk154 < 0.0f) {
        unk154 = 0.0f;
    }
    unk188 -= deltaFrame;
    if (unk188 < 0.0f) {
        unk188 = 0.0f;
    }
    switch (unk150) {
    case 0:
        setMotion(0, false, true, &unk190);
        setVisibility(1);
        setHP();
        unk150 = 1;
        break;
    case 1:
        setMotionFrame(0.0f, 0);
        enableHit(0, 0);
        unk150 = 2;
        break;
    case 2:
        setMotionFrame(0.0f, 0);
        if (*unk168 == 1) {
            disableHit(0, 0);
            u32 effect = g_ecMgr->setEffect(ef_ptc_stg_mansion_pillar);
            g_ecMgr->setParent(effect, m_sceneModels[0], "StgManshon00pillar01", true);
            Vec3f offset(0.0f, 0.0f, 0.0f);
            cmReqQuake(cmQuake::Amplitude_XL, &offset);
            float random = randf();
            if (random < 0.25f) {
                unk1A8.playSE(snd_se_stage_Mansion_08, 0, 0, -1);
            } else if (random < 0.5f) {
                unk1A8.playSE(snd_se_stage_Mansion_09, 0, 0, -1);
            } else if (random < 0.75f) {
                unk1A8.playSE(snd_se_stage_Mansion_10, 0, 0, -1);
            } else {
                unk1A8.playSE(snd_se_stage_Mansion_11, 0, 0, -1);
            }
            unk150 = 4;
        }
        break;
    case 4:
        unk190 -= deltaFrame;
        if (unk190 < 0.0f) {
            unk190 = 0.0f;
        }
        if (unk190 == 0.0f) {
            setVisibility(0);
            unk150 = 5;
        }
        break;
    case 5:
        if (*unk168 == 4) {
            setMotion(0, false, true, &unk190);
            setVisibility(1);
            unk150 = 6;
        }
        break;
    case 6:
        setMotionFrame(0.0f, 0);
        if (*unk168 == 0) {
            unk150 = 0;
        }
        break;
    }
}

// The node of the pillar is moved by the shake and scaled by how far the collapse is.
// BYTES: the node data of the callback is written through inline setters (the callback pointer takes the
// top saved register only that way). HYPOTHESIS: their names and where they are declared.
static inline void pillarSetPos(grCalcWorldCallBack* cb, int index, const Vec3f* pos) {
    grNodeCallbackData* data = &cb->m_nodeCallbackDatas[index];
    data->m_pos.m_x = pos->m_x;
    data->m_pos.m_y = pos->m_y;
    data->m_pos.m_z = pos->m_z;
}
static inline void pillarSetOffset(grCalcWorldCallBack* cb, int index, const Vec3f* offset) {
    grNodeCallbackData* data = &cb->m_nodeCallbackDatas[index];
    data->m_offsetPos.m_x = offset->m_x;
    data->m_offsetPos.m_y = offset->m_y;
    data->m_offsetPos.m_z = offset->m_z;
}
static inline void pillarSetScale(grCalcWorldCallBack* cb, int index, float x, float y, float z) {
    grNodeCallbackData* data = &cb->m_nodeCallbackDatas[index];
    data->m_scale.m_x = x;
    data->m_scale.m_y = y;
    data->m_scale.m_z = z;
}

void grMansionPillar::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        Vec3f soundPos;
        float scale;
        float rate;
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[m_unk1];
        if (scnMdl != NULL) {
            calcWorldCallBack->m_index = 0;
            calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
            scnMdl->m_calcWorldCallBack = calcWorldCallBack;
            scnMdl->EnableScnMdlCallbackTiming(1);
            scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
        }
        Vec3f pos = getPos();
        pillarSetPos(calcWorldCallBack, 0, &pos);
        pillarSetOffset(calcWorldCallBack, 0, reinterpret_cast<const Vec3f*>(&unk174)); // the three floats of the shake
        if (unk184 == 1) {
            rate = 1.0f - *unk16C;
        } else {
            rate = *unk16C;
        }
        scale = unk180;
        float clamped = mansionClamp(rate, 0.001f, 1.0f);
        pillarSetScale(calcWorldCallBack, 0, scale, scale * clamped, scale);
        Vec3f soundPos2 = getPos();
        float soundZ;
        float soundY;
        float soundX;
        soundX = soundPos2.m_x;
        soundY = soundPos2.m_y;
        soundZ = soundPos2.m_z;
        soundPos.m_x = soundX;
        soundPos.m_y = soundY;
        soundPos.m_z = soundZ;
        unk1A8.setPos(&soundPos);
    }
}

// The hit object of the pillar: a capsule (from 2.5 over the foot of the pillar to 32.5, 5 wide) that fighters and attacks
// hit; it has no attack of its own.
void grMansionPillar::setHit() {
    unk194 = new (Heaps::StageInstance) soCollisionHitData;
    unk198 = new (Heaps::StageInstance) soCollisionHitData::Simple;
    unk19C = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    unk1A0 = new (Heaps::StageInstance) ykDataGroup;
    unk1A4 = new (Heaps::StageInstance) ykData;

    unk194->m_startOffsetPos.m_x = 0.0f;
    unk194->m_startOffsetPos.m_y = 2.5f;
    unk194->m_startOffsetPos.m_z = -unk164->m_z;
    unk194->m_endOffsetPos.m_x = 0.0f;
    unk194->m_endOffsetPos.m_y = 32.5f;
    unk194->m_endOffsetPos.m_z = -unk164->m_z;
    unk194->m_size = 5.0f;
    unk194->m_shapeType = soCollision::Shape_Capsule;
    *unk198 = *unk194;
    unk198->m_height = soCollisionHitData::Height_Low;
    unk198->m_nodeIndex = m_nodeIndex;
    unk19C->m_elements = unk198;
    unk19C->m_size = 1;
    unk1A0->m_hitDataSimpleSet = unk19C;
    unk1A0->m_hitGroupIndex = 0;
    unk1A4->m_dataGroupNum = 1;
    unk1A4->m_dataGroups = unk1A0;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = unk1A4;
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    if (false) { soCollisionAttackAbsolute absolute; } // BYTES: places the destructor of the absolute attack right after this function
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

// The hit points of the pillar: the stage data says how many a pillar of that kind has; in the event mode the number follows
// the level of the event.
void grMansionPillar::setHP() {
    float* data = static_cast<float*>(getStageData());
    if (data != NULL) {
        switch (unk160) {
        case 0:
            unk15C = data[8];
            break;
        case 1:
            unk15C = data[9];
            break;
        }
        if (unk1B0 == 1 && g_GameGlobal->m_modeMelee != NULL && mansionMeleeInitData()->m_gameMode == MANSION_MODE_EVENT) {
            switch (mansionMeleeInitData()->m_level) {
            case 0:
                unk15C *= data[24];
                break;
            case 1:
                unk15C *= data[25];
                break;
            case 2:
                unk15C *= data[26];
                break;
            }
        }
    }
}

void grMansionPillar::setMotion(u32 animId, bool loop, bool force, float* frameCount) {
    MANSION_SET_MOTION(unk18C, animId, loop, force, frameCount)
}

// A hit shakes the pillar and takes the damage off its hit points; the pillar breaks when they are gone.
void grMansionPillar::onDamage(int index, soDamage* __restrict damage, soDamageAttackerInfo* attackerInfo) {
    // HYPOTHESIS: the second float of the damage is what a hit takes off the pillar
    float power = damage->unk4;
    m_yakumono->getDamage();
    float random = randf();
    if (random < 0.25f) {
        unk1A8.playSE(snd_se_stage_Mansion_post_dmg_a, 0, 0, -1);
    } else if (random < 0.5f) {
        unk1A8.playSE(snd_se_stage_Mansion_post_dmg_b, 0, 0, -1);
    } else if (random < 0.75f) {
        unk1A8.playSE(snd_se_stage_Mansion_post_dmg_c, 0, 0, -1);
    } else {
        unk1A8.playSE(snd_se_stage_Mansion_post_dmg_d, 0, 0, -1);
    }
    switch (unk160) {
    case 0:
        if (unk168[-1] != 2) {
            if (unk188 == 0.0f) {
                u32 effect = g_ecMgr->setEffect(ef_ptc_stg_mansion_pillar_hit);
                g_ecMgr->setParent(effect, m_sceneModels[0], "StgManshon00pillar01", true);
            }
            break;
        }
    default:
        if (unk188 == 0.0f) {
            u32 effect = g_ecMgr->setEffect(ef_ptc_stg_mansion_pillar_damage);
            g_ecMgr->setParent(effect, m_sceneModels[0], "StgManshon00pillar01", true);
            unk188 = randf() * 5.0f + 10.0f;
        }
        unk15C -= power;
        if (unk15C < 0.0f) {
            unk15C = 0.0f;
        }
        if (unk15C == 0.0f) {
            *unk168 = 1;
        } else {
            unk170 = randf() * 2.5f + 2.5f;
        }
        break;
    }
}

// TODO: clean up, give variables real names
namespace jj_3CBC {
extern "C" s32 fn_47_3CBC(void) {
    return -0x1;
}
}

// TODO: clean up, give variables real names
namespace jj_4CB4 {
extern "C" s32 fn_47_4CB4(void) {
    return 0x1;
}
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off
