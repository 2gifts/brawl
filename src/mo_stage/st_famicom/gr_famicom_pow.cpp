#define GR_UNIT_CLASS_FIRST // BYTES: the stage class is defined before the so/yk classes (their weak vtables and RTTI come first in .data)
#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the hit-object arrays (see so_collision_hit_module_impl.h)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define YK_DAMAGE_ARRAY_TOP_LEVEL // BYTES: weak order of the damage records (see yk_normal.h)
#define IP_NULL_INPUT_CONT_NO // IpNull inherits Input's inline getContNo here (map: Input__getContNo), so Input's vtable is local
#define YK_STAGE_NO_BIND_TAIL // the damage transactor vtables stop at checkDownDamage in this unit (as in the Rumble Falls grounds)
#define SO_DAMAGE_IMPLICIT_DTOR // BYTES: the damage record's destructor is generated late (see so_damage.h)
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances (see so_event_presenter.h)
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders (weak copy order of the hit-object arrays)
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates

#include <types.h>
template <u32 N> struct ykDamageArray; // BYTES: declared first, so the damage array comes last in the pending-template sweep

#include <st_famicom/gr_famicom.h>
#include <so/so_array.h>

// BYTES: never called (no code). The original instantiates these array classes ahead of the vectors that derive from
// them (their RTTI follow the vector instances in .data, in reverse order of these uses, and the isEmpty copies of the
// vector sweep follow the same order): the group, part and hit group arrays before the hit part class (which
// instantiates its target vector), the damage array after it (template instantiation order, as
// so_motion_module_impl's instantiateMotionChangeParams).
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soDamage;
inline s32 instantiateGroupArray(soArray<soCollisionGroup>* array) { return array->size(); }
inline s32 instantiateHitPartArray(soArray<soCollisionHitPart>* array) { return array->size(); }
inline s32 instantiateHitGroupArray(soArray<soCollisionHitGroup>* array) { return array->size(); }
#include <so/collision/so_collision_hit_part.h>
inline s32 instantiateDamageArray(soArray<soDamage>* array) { return array->size(); }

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
// BYTES: never called (no code). The anim command observer's event unit wrapper RTTI sits right after Yakumono's in
// .data (type record order, as so_motion_module_impl's instantiateMotionChangeParams).
inline bool isAnimCmdEventUnit(soEventUnit* unit) { return dynamic_cast<soEventUnitWrapper<soAnimCmdEventObserver>*>(unit) != NULL; }
#include <cm/cm_quake.h>
#include <ft/fighter.h>
#include <ft/ft_manager.h>
#include <gf/gf_model.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_joint.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <snd/snd_system.h>
#include <types.h>
#include <yk/yk_normal.h>

#include <st_famicom/gr_famicom.h>
#include <st_famicom/gr_famicom_anim.h>
#include <st_famicom/st_famicom.h>

grFamicomPow* grFamicomPow::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grFamicomPow* ground = new (Heaps::StageInstance) grFamicomPow(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grFamicomPow::grFamicomPow(const char* taskName) : grFamicom(taskName), m_snd() {
    m_posWork = NULL;
    m_blink = 0.0f;
    m_stateWork = NULL;
    m_hits = 0;
    m_nodeColl[0] = 0;
    m_nodeColl[1] = 0;
    memset(m_cooldown, 0, sizeof(m_cooldown));
    m_hasHit = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_hitSet = NULL;
    m_dataGroup = NULL;
    m_data = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
    callback->m_nodeCallbackDatas[0].m_flags |= 4;
}

grFamicomPow::~grFamicomPow() {
    if (m_hitData != NULL) {
        delete m_hitData;
    }
    m_hitData = NULL;
    if (m_hitSimple != NULL) {
        delete m_hitSimple;
    }
    m_hitSimple = NULL;
    if (m_hitSet != NULL) {
        delete m_hitSet;
    }
    m_hitSet = NULL;
    if (m_dataGroup != NULL) {
        delete m_dataGroup;
    }
    m_dataGroup = NULL;
    if (m_data != NULL) {
        delete m_data;
    }
    m_data = NULL;
}

bool grFamicomPow::setNode() {
    bool result = grGimmick::setNode();
    getNodeIndex(&m_nodeColl[0], 0, "PowCol01");
    getNodeIndex(&m_nodeColl[1], 0, "PowCol02");
    return result;
}

void grFamicomPow::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updatePow(deltaFrame);
        updatePreBuild(deltaFrame);
        updateColl(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The hit object is made the first time this is called.
void grFamicomPow::updateYakumono(float deltaFrame) {
    if (m_hasHit != 1) {
        setHit();
        if (m_yakumono != NULL) {
            m_hasHit = 1;
        }
    }
}

// The block comes back (state 1), can be hit (2) until it was hit three times, then it is gone (3) for the time of the
// stage data.
void grFamicomPow::updatePow(float deltaFrame) {
    m_timer = m_timer - deltaFrame;
    if (m_timer < 0.0f) {
        m_timer = 0.0f;
    }
    switch (m_state) {
    case 0:
        m_state = 1;
        break;
    case 1:
        if (m_timer == 0.0f) {
            setVisibility(1);
            setEnableCollisionStatus(true);
            enableHit(0, 0);
            m_state = 2;
        }
        break;
    case 2:
        for (u8 i = 0; i < 7; i++) {
            m_cooldown[i] = m_cooldown[i] - deltaFrame;
            if (m_cooldown[i] < 0.0f) {
                m_cooldown[i] = 0.0f;
            }
        }
        break;
    case 3:
        if (m_timer < 60.0f) {
            m_hits = 0;
            m_state = 1;
        }
        break;
    }
}

// The block blinks while it comes back.
void grFamicomPow::updatePreBuild(float deltaFrame) {
    if (m_state == 2 || (m_hits == 3 && m_timer > 60.0f)) {
        m_blink = 4.0f;
    } else {
        m_blink = m_blink - deltaFrame;
        if (m_blink < 0.0f) {
            m_blink = 0.0f;
        }
        if (m_blink > 2.0f) {
            setVisibility(1);
        } else {
            setVisibility(0);
        }
        if (m_blink == 0.0f) {
            m_blink = 4.0f;
        }
    }
}

// The line under the block follows its nodes and gets lower with every hit (the block is hit from below, so it gets
// flatter).
void grFamicomPow::updateColl(float deltaFrame) {
    if (m_collision != NULL) {
        grCollisionJoint* joint = m_collision->getJoint(0);
        if (joint != NULL) {
            grCollData::VtxData* vtx = joint->m_vtxDatas;
            if (vtx != NULL) {
                joint->m_0x49 = 3;
                grCollisionLine* line = joint->getLine(1);
                if (line != NULL) {
                    line->m_noAttach = true;
                }
                line = joint->getLine(3);
                if (line != NULL) {
                    line->m_noAttach = true;
                }
                for (u16 i = 0; i < 2; i++) {
                    u16 bottom;
                    Vec3f pos;
                    getNodePosition(&pos, 0, m_nodeColl[i]);
                    grCollData::VtxData* top = &vtx[i];
                    top->m_pos.m_x = pos.m_x;
                    top->m_pos.m_y = pos.m_y;
                    if (i == 0) {
                        bottom = 3;
                    }
                    if (i == 1) {
                        bottom = 1;
                    }
                    float scale;
                    switch (m_hits) {
                    case 0:
                        scale = 1.0f;
                        break;
                    case 1:
                        scale = 0.7f;
                        break;
                    case 2:
                        scale = 0.35f;
                        break;
                    default:
                        scale = 0.001f;
                        break;
                    }
                    // The bottom vertex is counted from this top vertex: vertex 3 under vertex 0, vertex 2 under vertex 1.
                    top[bottom].m_pos.m_x = pos.m_x;
                    top[bottom].m_pos.m_y = pos.m_y - 11.0f * scale;
                }
            }
        }
    }
}

void grFamicomPow::updateCallBack(float deltaFrame) {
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
            Vec3f* posWork = m_posWork;
            if (posWork != NULL) {
                float scale;
                switch (m_hits) {
                case 0:
                    scale = 1.0f;
                    break;
                case 1:
                    scale = 0.7f;
                    break;
                case 2:
                    scale = 0.35f;
                    break;
                default:
                    scale = 0.001f;
                    break;
                }
                Vec3f pos;
                pos.m_x = posWork->m_x;
                pos.m_y = posWork->m_y;
                pos.m_z = posWork->m_z;
                pos.m_y = pos.m_y + (1.0f - scale) * 5.5f;
                grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
                data->m_pos.m_x = pos.m_x;
                data->m_pos.m_y = pos.m_y;
                data->m_pos.m_z = pos.m_z;
                data = calcWorldCallBack->m_nodeCallbackDatas;
                data->m_scale.m_x = 1.0f;
                data->m_scale.m_y = scale;
                data->m_scale.m_z = 1.0f;
            }
        }
    }
}

// The hit object of the block: a hit module with one hit sphere (size 6) and a damage module that reports the hits to onDamage.
void grFamicomPow::setHit() {
    m_hitData = new (Heaps::StageInstance) soCollisionHitData;
    m_hitSimple = new (Heaps::StageInstance) soCollisionHitData::Simple;
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;

    m_hitData->m_startOffsetPos.m_x = 0.0f;
    m_hitData->m_startOffsetPos.m_y = 0.0f;
    m_hitData->m_startOffsetPos.m_z = 0.0f;
    m_hitData->m_endOffsetPos.m_x = 0.0f;
    m_hitData->m_endOffsetPos.m_y = 0.0f;
    m_hitData->m_endOffsetPos.m_z = 0.0f;
    m_hitData->m_size = 6.0f;
    m_hitData->m_shapeType = soCollision::Shape_Capsule;
    *m_hitSimple = *m_hitData;
    m_hitSimple->m_height = soCollisionHitData::Height_Low;
    m_hitSimple->m_nodeIndex = m_nodeIndex;
    m_hitSet->m_elements = m_hitSimple;
    m_hitSet->m_size = 1;
    m_dataGroup->m_hitDataSimpleSet = m_hitSet;
    m_dataGroup->m_hitGroupIndex = 0;
    m_data->m_dataGroupNum = 1;
    m_data->m_dataGroups = m_dataGroup;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_data;
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Wall, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

// A fighter hit the block: the stage shakes, and the third hit uses the block up.
void grFamicomPow::pow() {
    switch (m_state) {
    case 2:
        if (*m_stateWork != 8) {
            stFamicomData* data = static_cast<stFamicomData*>(getStageData());
            if (data != NULL) {
                *m_stateWork = 8;
                Vec3f quakePos;
                quakePos.m_x = 0.0f;
                quakePos.m_y = 0.0f;
                quakePos.m_z = 0.0f;
                cmReqQuake(cmQuake::Amplitude_Large, &quakePos);
                m_snd.playSE(static_cast<SndID>(0x1CE2), 0, 0, -1);
                m_hits++;
                if (m_hits >= 3) {
                    m_hits = 3;
                }
                if (m_hits == 3) {
                    m_timer = data->powBlockRespawnFrames;
                    setVisibility(0);
                    setEnableCollisionStatus(false);
                    disableHit(0, 0);
                    m_state = 3;
                }
            }
        }
        break;
    }
}

void grFamicomPow::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    pow();
}

void grFamicomPow::receiveCollMsg_Heading(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    static u32 sOwnerFlags = 1;
    if (isCollisionStatusOwnerTask(collStatus, reinterpret_cast<CollCategoryFlag*>(&sOwnerFlags)) &&
        collStatus->m_unk9 == 2) {
        Fighter* fighter = static_cast<Fighter*>(gfTask::getTask(collStatus->m_taskId));
        if (fighter != NULL) {
            int playerNo = g_ftManager->getPlayerNo(fighter->m_entryId);
            if (playerNo >= 0 && playerNo <= 7) {
                if (m_cooldown[playerNo] == 0.0f) {
                    pow();
                }
                m_cooldown[playerNo] = 5.0f;
            }
        }
    }
}
