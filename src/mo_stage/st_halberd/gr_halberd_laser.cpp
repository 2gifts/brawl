#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates
#define MT_VEC3F_SUB_ASCENDING // MATCH-ONLY: the laser subtracts its node position with ascending registers

#define IP_NULL_INPUT_CONT_NO // BYTES: this REL's null input inherits the contact query of Input (see ip/ip_null.h)
#define YK_STAGE_NO_BIND_TAIL // BYTES: the original soDamageTransactorNull vtable of this REL has no isBindStatus/isBuryStatus/isSpeedDamage slots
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
#include <st_halberd/gr_halberd.h>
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
inline s32 instantiatePartArray(soArray<soCollisionAttackPart>* array) { return array->size(); }
inline s32 instantiateAbsoluteArray(soArrayNull<soCollisionAttackAbsolute>* array) { return static_cast<soArray<soCollisionAttackAbsolute>*>(array)->size(); }
inline s32 instantiateTargetArray(soArray<clTarget>* array) { return array->size(); }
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
#include <ai/ai_mgr.h>
#include <cm/cm_quake.h>
#include <gr/gr_calc_world_callback.h>
#include <math.h>
#include <memory.h>
#include <string.h>
#include <yk/yk_no_hit_normal.h>

#include <st_halberd/gr_halberd.h>
#include <st_halberd/st_halberd.h>
#include <st_halberd/gr_halberd_anim.h>

grHalberdLaser* grHalberdLaser::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grHalberdLaser* ground = new (Heaps::StageInstance) grHalberdLaser(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grHalberdLaser::grHalberdLaser(const char* taskName) : grHalberd(taskName) {
    m_mtxWork = NULL;
    m_posTgtWork = NULL;
    m_motion = 3;
    m_timer2 = 0.0f;
    m_length = 0.0f;
    m_yakumonoMade = 0;
    m_attackOn = 0;
    m_work = NULL;
    m_dangerZone = -1;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 8;
}

grHalberdLaser::~grHalberdLaser() {
    if (m_work != NULL) {
        delete m_work;
    }
    m_work = NULL;
}

void grHalberdLaser::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateMotion(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The beam hurts only in the last frames of its motion: it is switched on a while after the laser fires and the final
// shot (a bigger one) is made 2 frames before the beam goes out. The AI is told where the beam hits.
void grHalberdLaser::updateYakumono(float deltaFrame) {
    if (m_yakumonoMade == 1) {
        switch (m_motion) {
        case 1: {
            float elapsed = m_length - m_timer2;
            if (elapsed > 137.0f) {
                disableAttack(0);
                m_attackOn = 0;
                if (m_dangerZone != -1) {
                    g_aiMgr->delDangerZone(m_dangerZone);
                    m_dangerZone = -1;
                }
            } else if (elapsed > 135.0f) {
                disableAttack(0);
                m_attackOn = 0;
                setAttackFinal();
            } else if (elapsed > 10.0f) {
                setAttack();
                Vec3f pos = m_mtxWork->getTranslation();
                pos = *m_posTgtWork - pos;
                float length = grHalberdLength(pos);
                pos.m_x = 0.0f;
                pos.m_y = 0.0f;
                pos.m_z = 1.0f;
                pos.scale(length);
                m_mtxWork->mulPos(&pos, &pos);
                Vec2f zone[2] = {
                    Vec2f(pos.m_x - 20.0f, pos.m_y + 20.0f),
                    Vec2f(pos.m_x + 20.0f, pos.m_y - 20.0f),
                };
                m_dangerZone = g_aiMgr->setDangerZone(&zone[0], &zone[1], m_dangerZone, 0, 0);
            }
            break;
        }
        }
    } else {
        setHit();
        if (m_yakumono != NULL) {
            m_yakumonoMade = 1;
        }
    }
}

void grHalberdLaser::updateMotion(float deltaFrame) {
    if (m_stateWork == NULL) {
        return;
    }
    m_timer2 -= deltaFrame;
    if (m_timer2 < 0.0f) {
        m_timer2 = 0.0f;
    }
    switch (m_state) {
    case 0:
        setMotion(3, 0, 1, NULL);
        setVisibility(0);
        m_state = 2;
        // fall through
    case 2:
        if (*m_stateWork == 9) {
            setMotion(2, 0, 1, &m_timer2);
            setVisibility(1);
            m_state = 7;
        }
        break;
    case 7:
        if (*m_stateWork == 10) {
            setMotion(1, 0, 1, &m_timer2);
            m_state = 8;
            m_length = m_timer2;
        }
        break;
    case 8: {
        Vec3f offset(0.0f, 0.0f, 0.0f);
        cmReqQuake(cmQuake::Amplitude_M, &offset);
        break;
    }
    }
    if (m_timer2 == 0.0f) {
        switch (m_motion) {
        case 2:
            setMotion(0, 1, 1, NULL);
            break;
        case 1:
            *m_stateWork = 0xB;
            m_state = 0;
            break;
        }
    }
}

void grHalberdLaser::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            if (m_mtxWork != NULL) {
                calcWorldCallBack->m_nodeCallbackDatas[0].m_matrix = *m_mtxWork;
            }
        }
    }
}

// The animation of the laser (3 animations).
void grHalberdLaser::setMotion(u32 animId, bool shouldLoop, bool force, float* frameCount) {
    if (m_motion == animId && force == 0) {
        return;
    }

    nw4r::g3d::ScnMdl* sceneMdl = *m_sceneModels;
    if (sceneMdl == NULL) {
        return;
    }

    gfModelAnimation* modelAnim = *m_modelAnims;
    if (modelAnim == NULL) {
        return;
    }

    nw4r::g3d::ResMdl model = sceneMdl->m_resMdl;
    if (!model.IsValid()) {
        return;
    }

    modelAnim->unbindNodeAnim(sceneMdl);
    modelAnim->unbindVisibleAnim(sceneMdl);
    modelAnim->unbindTexAnim(sceneMdl);
    modelAnim->unbindTexSrtAnim(sceneMdl);
    modelAnim->unbindMatColAnim(sceneMdl);
    m_motion = animId;

    if (animId >= 3) {
        return;
    }

    bool result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > animId);
    if (result) {
        grHalberdSetChrAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > animId);
    if (result) {
        grHalberdSetVisibilityAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > animId);
    if (result) {
        grHalberdSetTexPatAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > animId);
    if (result) {
        grHalberdSetTexSrtAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > animId);
    if (result) {
        grHalberdSetColorAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    gfModelAnimation::bind(sceneMdl, modelAnim);
    modelAnim->setFrame(0.0);
    modelAnim->setUpdateRate(1.0);
    modelAnim->setLoop(shouldLoop);

    if (frameCount != NULL) {
        *frameCount = modelAnim->getFrameCount();
    }
}

void grHalberdLaser::setHit() {
    m_work = new (Heaps::StageInstance) grHalberdWork;
    m_work->unk0 = 0;
    m_work->unk4 = 0;

    ykInitInfo info = {NULL, NULL, 0x10, NULL, NULL};
    info.m_ground = this;
    nw4r::g3d::ScnMdl* model = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_node = model;
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_work;

    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 2, 0, soCollisionAttackModuleImpl, 1, false, true> Config;
    if (false) {
        // BYTES: zero code; the absolute attack part destructor is first used here (weak copy order)
        soCollisionAttackAbsolute absolute;
    }
    ykNoHitNormal<Config>* yakumono = new (Heaps::StageInstance) ykNoHitNormal<Config>(&info);
    setYakumono(yakumono);
}

// The beam: 1 damage, kept for 125 frames; the final shot hurts 5.
void grHalberdLaser::setAttack() {
    if (m_attackOn != 1) {
        soCollisionAttackData attack(1.0f);
        Vec3f offset = m_mtxWork->getTranslation();
        offset = *m_posTgtWork - offset;
        float length = grHalberdLength(offset.m_x, offset.m_y, offset.m_z);
        offset.m_x = 0.0f;
        offset.m_y = 0.0f;
        offset.m_z = 1.0f;
        offset.scale(length);

        setAttackGimmickDetails(&attack, 20.0f, 1.0f, 1.0f, 1.0f,
            1, &offset, 45, 100, 10, 0, m_nodeIndex,
            0x3FF, 7, false, 15,
            soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Small,
            soCollisionAttackData::Sound_Attribute_Magic,
            false, false, false, true, false, false, 0, 4,
            false, false, false, soCollisionAttackData::Lr_Check_Pos,
            false, false, false, false, false, soCollisionAttackData::Region_None, false);
        m_yakumono->setAttack(0, 0, &attack);
        m_attackOn = 1;
    }
}

void grHalberdLaser::setAttackFinal() {
    if (m_attackOn != 1) {
        soCollisionAttackData attack(1.0f);
        Vec3f offset = m_mtxWork->getTranslation();
        offset = *m_posTgtWork - offset;
        float length = grHalberdLength(offset.m_x, offset.m_y, offset.m_z);
        offset.m_x = 0.0f;
        offset.m_y = 0.0f;
        offset.m_z = 1.0f;
        offset.scale(length);

        setAttackGimmickDetails(&attack, 30.0f, 1.0f, 1.0f, 1.0f,
            5, &offset, 45, 150, 0, 80, m_nodeIndex,
            0x3FF, 7, false, 15,
            soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Small,
            soCollisionAttackData::Sound_Attribute_Magic,
            false, false, false, true, false, false, 0, 60,
            false, false, false, soCollisionAttackData::Lr_Check_Pos,
            false, false, false, false, false, soCollisionAttackData::Region_None, false);
        m_yakumono->setAttack(0, 0, &attack);
        m_attackOn = 1;
    }
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off
