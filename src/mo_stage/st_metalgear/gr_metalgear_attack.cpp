#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_DATA_INLINE_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define YK_STAGE_NO_BIND_TAIL // BYTES: this REL's soDamageTransactorNull vtable stops at checkDownDamage
#define IP_NULL_INPUT_CONT_NO // BYTES: this REL's null input vtable has the contact query (see ip/ip_null.h)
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
#include <gf/gf_task.h>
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
#include <gf/gf_model.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_joint.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <types.h>
#include <yk/yk_no_hit_normal.h>
#include <st_metalgear/gr_metalgear.h>


grMetalgearAttack* grMetalgearAttack::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grMetalgearAttack* ground = new (Heaps::StageInstance) grMetalgearAttack(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grMetalgearAttack::grMetalgearAttack(const char* taskName) : grMetalgear(taskName) {
    m_posWork = NULL;
    m_posLimitWork = NULL;
    m_rotWork = NULL;
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_stateWork = NULL;
    m_type = 9;
    m_hasYakumono = 0;
    m_attackEnabled = 0;
    m_work = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
}

grMetalgearAttack::~grMetalgearAttack() {
    if (m_work != NULL) {
        delete m_work;
    }
    m_work = NULL;
}

void grMetalgearAttack::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateCollision(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

void grMetalgearAttack::updateYakumono(float deltaFrame) {
    if (m_hasYakumono != 1) {
        setHit();
        if (m_yakumono != NULL) {
            m_hasYakumono = 1;
        }
    }
}

// The collision line of the wall tower follows the tower while it breaks (the wall gives how far it is) and the attack is on
// while the tower is in its movement.
static inline grCollData::VtxData* getVtx(grCollisionJoint* j, u32 i) { return &j->m_vtxDatas[i]; }
void grMetalgearAttack::updateCollision(float deltaFrame) {
    if (m_collision != NULL) {
        grCollisionJoint* joint = m_collision->getJoint(0);
        if (joint != NULL) {
            grCollisionLine* line = joint->getLine(0);
            if (line != NULL) {
                joint->m_0x49 = 3;
                u32 point = static_cast<u16>(line->m_point0Index);
grCollData::VtxData* vtxA = getVtx(joint, point); grCollData::VtxData* vtxB = getVtx(joint, static_cast<u16>(point + 1));
                switch (m_type) {
                case 7: {
                    float x = m_posWork[0].m_x - (1.0f - m_posWork[0].m_z) * (m_posWork[0].m_x - m_posLimitWork[0].m_x);
                    m_pos.m_x = x;
                    vtxA->m_pos.m_x = x;
                    vtxA->m_pos.m_y = m_posLimitWork[0].m_y;
                    vtxB->m_pos.m_x = m_pos.m_x;
                    vtxB->m_pos.m_y = m_posLimitWork[1].m_y;
                    break;
                }
                case 8: {
                    float x = m_posWork[0].m_x + (1.0f - m_posWork[0].m_z) * (m_posLimitWork[1].m_x - m_posWork[0].m_x);
                    m_pos.m_x = x;
                    vtxA->m_pos.m_x = x;
                    vtxA->m_pos.m_y = m_posLimitWork[1].m_y;
                    vtxB->m_pos.m_x = m_pos.m_x;
                    vtxB->m_pos.m_y = m_posLimitWork[0].m_y;
                    break;
                }
                }
                bool active;
                if (m_posWork[0].m_z == 0.0f) {
                    active = false;
                } else {
                    active = m_posWork[0].m_y != 1.0f;
                }
                if (active != m_isEnableCollisionStatus) {
                    if (active == true) {
                        setEnableCollisionStatus(true);
                    } else {
                        setEnableCollisionStatus(false);
                    }
                }
            }
        }
    }
}

void grMetalgearAttack::updateCallBack(float deltaFrame) {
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
            calcWorldCallBack->m_nodeCallbackDatas[0].m_pos.m_x = m_pos.m_x;
            calcWorldCallBack->m_nodeCallbackDatas[0].m_pos.m_y = 0.0f;
            calcWorldCallBack->m_nodeCallbackDatas[0].m_pos.m_z = 0.0f;
            calcWorldCallBack->m_nodeCallbackDatas[0].m_rot.m_z = *m_rotWork;
        }
    }
}

// The attack's hit object: one attack part and one collision group (the Yakumono has no hit module).
void grMetalgearAttack::setHit() {
    m_work = new (Heaps::StageInstance) ykData;
    m_work->m_dataGroupNum = 0;
    m_work->m_dataGroups = NULL;

    ykInitInfo info = {NULL, NULL, 0x10, NULL, NULL};
    info.m_ground = this;
    nw4r::g3d::ScnMdl* model = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_node = model;
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_work;

    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true> Config;
    ykNoHitNormal<Config>* yakumono = new (Heaps::StageInstance) ykNoHitNormal<Config>(&info);
    setYakumono(yakumono);
    if (false) { // MATCH-ONLY: dead code of the original; it makes this unit emit the destructor here (as in gr_dxonett_car.cpp)
        soCollisionAttackAbsolute absolute;
    }
}

// A hit box that hurts the fighters a bit (power 0, knockback 135 degrees) while the roof is moving.
void grMetalgearAttack::setAttack() {
    if (m_attackEnabled != 1) {
        soCollisionAttackData attack(1.0f);
        Vec3f offset;
        offset.m_x = 0.0f;
        offset.m_y = 150.0f;
        offset.m_z = 0.0f;
        setAttackGimmickDetails(&attack, 17.0f, 1.0f, 1.0f, 1.0f,
            0, &offset, 135, 55, 100, 70, 0,
            0x3FF, 7, false, 15,
            soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Medium,
            soCollisionAttackData::Sound_Attribute_None,
            false, false, false, false, false, false, 0, 60,
            false, true, true, soCollisionAttackData::Lr_Check_Pos,
            false, true, true, true, true, soCollisionAttackData::Region_None, true);
        m_yakumono->setAttack(0, 0, &attack);
        m_attackEnabled = 1;
    }
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off
