#define GR_GIMMICK_PATH_DATA_MDL_INDEX_U8 // the model index of a path record is read as an unsigned byte
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_DATA_INLINE_CTOR
#define SO_COLLISION_GROUP_ALIGNED

#define YK_STAGE_NO_BIND_TAIL // BYTES: this REL's soDamageTransactorNull vtable stops at checkDownDamage
#define YK_DAMAGE_NULL_TRANSACTOR_SHARED // BYTES: one null transactor static for every hit object of the REL (see yk_normal.h)
#define IP_NULL_INPUT_CONT_NO // BYTES: this REL's null input vtable has the contact query (see ip/ip_null.h)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define SO_ARRAY_NULL_CTOR_OUT_OF_CLASS // BYTES: the null arrays' destructors come out before the vectors' members, their other members after (see so_array.h)
#define SO_ARRAY_NULL_IN_CLASS // BYTES: the null array's members come out before the vectors' (see so_array.h)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays (see so_collision_attack_module_impl.h)
#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS
#define YK_DAMAGE_ARRAY_TOP_LEVEL
#define SO_DAMAGE_IMPLICIT_DTOR
#define GR_UNIT_CLASS_FIRST // BYTES: lean shared headers, so the so classes below are defined in the original's order (the ground classes still come last here)
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances (see so_event_presenter.h)
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all
// BYTES: the original declares these two array templates first (see gr_kart_kart.cpp).
template <class T> class soArrayFixed;
template <class T> class soArrayContractible;

#include <types.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h> // BYTES: the id tables come first in .bss, ahead of the destructor records of the inline statics
#include <gf/gf_task.h> // BYTES: the task class is defined before the so classes (its RTTI comes after theirs in .data)
#include <so/so_array.h>

// MATCH-ONLY: never called. The original instantiates these array classes first, in this order: their RTTI follow the
// vector instances in .data in reverse order.
class soCollisionGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class clTarget;
class soDamage;
inline s32 instantiateGroupArray(soArray<soCollisionGroup>* array) { return array->size(); }
inline s32 instantiateTargetArray(soArray<clTarget>* array) { return array->size(); }
inline s32 instantiateTargetVector(soArrayVectorAbstract<clTarget>* array) { return array->size(); }
inline s32 instantiatePartArray(soArray<soCollisionAttackPart>* array) { return array->size(); }
inline s32 instantiateAbsoluteArray(soArrayNull<soCollisionAttackAbsolute>* array) { return static_cast<soArray<soCollisionAttackAbsolute>*>(array)->size(); }
#include <so/collision/so_collision_attack_part.h> // BYTES: ... the attack part (its target vector) next
inline s32 instantiateDamageNullArray(soArrayNull<soDamage>* array) { return static_cast<soArray<soDamage>*>(array)->size(); } // BYTES: ... then the null damage array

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
#include <sora_adv_stage/gr_adventure_notify_gimmick_trigger_status.h> // BYTES: defined between the hit object and the ground classes
// MATCH-ONLY: never called. The event unit's RTTI name follows the anim command observer's in .data.
inline soEventUnit* toEventUnit(soEventObserver<soAnimCmdEventObserver>* observer) { return dynamic_cast<soEventUnit*>(observer); }

#include <sora_adv_stage/yk_normal_attack_only.h>
#include <yk/yk_normal.h>
#include <yk/yk_no_hit_normal.h>
#include <gf/gf_model.h>
#include <mt/mt_common.h>
#include <mt/mt_matrix.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_firepillar.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <sora_adv_stage/yk_normal_attack_only.h>

// HYPOTHESIS: start/end motion ids of the two pillar states; only their values are known.
extern int s_motionA0;
extern int s_motionA1;
extern int s_motionB0;
extern int s_motionB1;

grAdventureFirePillar* grAdventureFirePillar::create(s16 mdlIndex, const char* taskName) {
    grAdventureFirePillar* ground = new (Heaps::StageInstance) grAdventureFirePillar(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

void grAdventureFirePillar::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    grGimmickFirePillarData* pillarData = static_cast<grGimmickFirePillarData*>(m_gimmickData);
    m_attackGroundData = pillarData;
    m_data = &pillarData->m_motionGroundData;
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    m_motionRatio = pillarData->m_motionGroundData.m_motionRatios[advGetDifficultyLevel()];
    createSoundWork(11, 1);
    createEffectWork(11);
    for (u32 i = 0; i < 3; i++) {
        if (m_attackGroundData->m_motionGroundData.m_defaultSE[i].m_id > 0) {
            setSoundEffectInfo(this, i, &m_attackGroundData->m_motionGroundData.m_defaultSE[i]);
        }
        if (m_attackGroundData->m_motionGroundData.m_endSE[i].m_id > 0) {
            setSoundEffectInfo(this, i + 8, &m_attackGroundData->m_motionGroundData.m_endSE[i]);
        }
        if (m_attackGroundData->m_motionGroundData.m_defaultEffect[i].m_id > 0) {
            setEffectInfo(this, i, &m_attackGroundData->m_motionGroundData.m_defaultEffect[i]);
        }
        if (m_attackGroundData->m_motionGroundData.m_endEffect[i].m_id > 0) {
            setBlockEffect(this, i + 8, m_attackGroundData->m_motionGroundData.m_endEffect[i].m_id);
        }
    }
    for (u32 i = 0; i < 5; i++) {
        if (m_attackGroundData->m_motionGroundData.m_moveSE[i].m_id > 0) {
            setSoundEffectInfo(this, i + 3, &m_attackGroundData->m_motionGroundData.m_moveSE[i]);
        }
        if (m_attackGroundData->m_motionGroundData.m_moveEffect[i].m_id > 0) {
            setEffectInfo(this, i + 3, &m_attackGroundData->m_motionGroundData.m_moveEffect[i]);
        }
    }
    defaultSE();
    defaultEffect();
    unk184 = pillarData->m_animKind;
    unk178 = pillarData->m_startFrame;
    unk174 = pillarData->m_stopFrame;
    Vec3f pillarPos(pillarData->m_pos.m_x, pillarData->m_pos.m_y, 0.0f);
    Vec3f pillarRot(0.0f, 0.0f, pillarData->m_rotZ);
    setPos(&pillarPos);
    setRot(&pillarRot);
    if (pillarData->m_motionGroundData.m_motionTrigger.m_triggerId != 0) {
        stTrigger* trigger = g_stTriggerMng->createTrigger((Gimmick::AreaKind)0x32, &pillarData->m_motionGroundData.m_motionTrigger);
        createGimmickStatusTrigger(this, trigger, &pillarData->m_motionGroundData.m_motionTrigger, 1, 0);
        createGimmickStatusTrigger(this, trigger, &pillarData->m_motionGroundData.m_motionTrigger, 0, 0);
    }
    // BYTES: the whole byte of the valid bit is tested here (lbz, cmpwi), not the bit alone.
    if (reinterpret_cast<u8*>(&pillarData->m_motionGroundData.m_motionTrigger)[2] != 0) {
        notifyEventOffTrigger(0);
    } else {
        notifyEventOnTrigger(0);
    }

    // HYPOTHESIS: unk158/unk15C are the ykData of the hit object.
    unk158 = 0;
    unk15C = 0;
    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = reinterpret_cast<ykData*>(&unk158);
    typedef ykNormal<
        soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
        soCollisionHitModuleBuildConfigNull>
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
    if (pillarData->m_motionPathData.m_mdlIndex != 0xFF) {
        pillarData->m_motionPathData.m_motionRatio = pillarData->m_pathMotionRatios[advGetDifficultyLevel()];
        grGimmickMotionPathInfo motionPathInfo = { data, &pillarData->m_motionPathData, true, true, NULL, NULL, NULL, NULL, NULL, NULL };
        createAttachMotionPath(&motionPathInfo, &pillarData->m_pathTrigger, "path_locator");
    }
}

#pragma explicit_zero_data on
int s_motionA0 = 1;
int s_motionA1 = 0;
int s_motionB0 = 0;
int s_motionB1 = 1;
#pragma explicit_zero_data off

void grAdventureFirePillar::gimmickStop() {
    unk180 = s_motionB0 + unk184 * 2;
    m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    unk180 = s_motionB1 + unk184 * 2;
    changeNodeAnim(unk180, 0);
    changeTexSrtAnim(0, 0);
    m_modelAnims[0]->setFrame(0.0f);
    for (u32 i = 0; i < 5; i++) {
        stopGimmickSE(i + 3);
    }
    for (u32 i = 0; i < 5; i++) {
        stopGimmickEffect(i + 3);
    }
    endMoveSE();
    endMoveEffect();
    m_state = 2;
    unk17C = 0.0f;
}

void grAdventureFirePillar::update(float deltaFrame) {
    void (grAdventureFirePillar::*frows[4])(float) = {
        &grAdventureFirePillar::frowStarting,
        &grAdventureFirePillar::frowStarted,
        &grAdventureFirePillar::frowStopping,
        &grAdventureFirePillar::frowStopped,
    };
    (this->*frows[m_state])(deltaFrame);
    grGimmick::update(deltaFrame);
    grGimmick::updateCallback(0);
}

void grAdventureFirePillar::frowStarting(float deltaFrame) {
    u16 animLength = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
    if (m_modelAnims[0]->m_anmObjChrRes->GetFrame() >= animLength) {
        m_state = 1;
        unk17C = 0.0f;
    }
    float scale;
    Matrix mtx(true);
    if (getNodeMatrix(&mtx, 0, (u32)0)) {
        Quat res[2];
        Quat q[2];
        res[0].m_x = mtx.m[0][0];
        res[0].m_y = mtx.m[0][1];
        res[0].m_z = mtx.m[0][2];
        res[0].m_w = mtx.m[0][3];
        q[0] = res[0];
        res[1].m_x = mtx.m[1][0];
        res[1].m_y = mtx.m[1][1];
        res[1].m_z = mtx.m[1][2];
        res[1].m_w = mtx.m[1][3];
        q[1] = res[1];
        float sx = mtSqrtf(q[0].m_z * q[0].m_z + (q[0].m_x * q[0].m_x + q[0].m_y * q[0].m_y));
        float sy = mtSqrtf(q[1].m_z * q[1].m_z + (q[1].m_x * q[1].m_x + q[1].m_y * q[1].m_y));
        if (sx < sy) {
            scale = sx;
        } else {
            scale = sy;
        }
    } else {
        scale = 1.0f;
    }
    if (unk194 < scale) {
        Ground::setVisibility(1);
        grGimmickFirePillarData* data = static_cast<grGimmickFirePillarData*>(m_gimmickData);
        if (data->unk24D == 0) {
            grYakumono::setAttackGimmick(0, 0, 0, &data->m_attackData, NULL);
        }
    }
}

void grAdventureFirePillar::frowStarted(float deltaFrame) {
    if (unk178 > 0.0f) {
        if (unk178 > unk17C) {
            unk17C += deltaFrame;
        } else {
            gimmickStop();
        }
    }
}

void grAdventureFirePillar::frowStopping(float deltaFrame) {
    u16 animLength = m_modelAnims[0]->m_anmObjChrRes->m_anmChrFile.ptr()->m_animLength;
    if (m_modelAnims[0]->m_anmObjChrRes->GetFrame() >= animLength) {
        m_state = 3;
        unk17C = 0.0f;
    }
    float scale;
    Matrix mtx(true);
    if (getNodeMatrix(&mtx, 0, (u32)0)) {
        Quat res[2];
        Quat q[2];
        res[0].m_x = mtx.m[0][0];
        res[0].m_y = mtx.m[0][1];
        res[0].m_z = mtx.m[0][2];
        res[0].m_w = mtx.m[0][3];
        q[0] = res[0];
        res[1].m_x = mtx.m[1][0];
        res[1].m_y = mtx.m[1][1];
        res[1].m_z = mtx.m[1][2];
        res[1].m_w = mtx.m[1][3];
        q[1] = res[1];
        float sx = mtSqrtf(q[0].m_z * q[0].m_z + (q[0].m_x * q[0].m_x + q[0].m_y * q[0].m_y));
        float sy = mtSqrtf(q[1].m_z * q[1].m_z + (q[1].m_x * q[1].m_x + q[1].m_y * q[1].m_y));
        if (sx < sy) {
            scale = sx;
        } else {
            scale = sy;
        }
    } else {
        scale = 1.0f;
    }
    if (unk198 > scale) {
        Ground::setVisibility(0);
        grYakumono::disableAttack(0);
    }
}

void grAdventureFirePillar::frowStopped(float deltaFrame) {
    if (unk174 > unk17C) {
        unk17C += deltaFrame;
    } else if (unk188 == 0) {
        unk180 = s_motionA0 + unk184 * 2;
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        unk180 = s_motionA1 + unk184 * 2;
        changeNodeAnim(unk180, 0);
        changeTexSrtAnim(0, 0);
        m_modelAnims[0]->setFrame(0.0f);
        startMoveSE();
        startMoveEffect();
        m_state = 0;
        unk17C = 0.0f;
    }
}

void grAdventureFirePillar::updateStatus() { }

void grAdventureFirePillar::notifyEventOnTrigger(int flag) {
    unk188 = 1;
    if (m_state != 2) {
        gimmickStop();
    }
    unk17C = 0.0f;
}

void grAdventureFirePillar::notifyEventOffTrigger(int flag) {
    unk188 = 0;
    unk180 = s_motionA0 + unk184 * 2;
    m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    unk180 = s_motionA1 + unk184 * 2;
    changeNodeAnim(unk180, 0);
    changeTexSrtAnim(0, 0);
    m_modelAnims[0]->setFrame(0.0f);
    startMoveSE();
    startMoveEffect();
    m_state = 0;
    unk17C = 0.0f;
}

void grAdventureFirePillar::dbDispInvalidatedByCameraClippingSphere() {
    grGimmick::dbDispInvalidatedByCameraClippingSphere();
}

grAdventureFirePillar::~grAdventureFirePillar() { }
