#define SO_ARRAY_FIXED_PURE_IS_NULL // BYTES: fixed array vtables leave the isNull slot empty.
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_ADD_OPERAND_ORDER_REGS // BYTES: the flight of the chef colours its sum in operand order
#define MT_VEC3F_SUB_FRESH_REGS // BYTES: ... and of its difference
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define YK_STAGE_NO_BIND_TAIL // BYTES: the vtable of soDamageTransactorNull stops at checkDownDamage in this REL (see so_damage_transactor_actor.h)
#define IP_NULL_INPUT_CONT_NO // BYTES: Input and IpNull share the controller-number slot in this REL.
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
#include <st_gw/gr_gw_chef_etc.h>
#include <so/so_array.h>

// BYTES: instantiate the array interfaces in this order to preserve the RTTI and isEmpty order.
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class soDamage;
static_assert(sizeof(soArray<soCollisionGroup>) == 4, "soArray<soCollisionGroup> interface size");
static_assert(sizeof(soArray<soCollisionHitPart>) == 4, "soArray<soCollisionHitPart> interface size");
static_assert(sizeof(soArray<soCollisionHitGroup>) == 4, "soArray<soCollisionHitGroup> interface size");
#include <so/collision/so_collision_hit_part.h> // BYTES: the hit part (its target vector) between the hit and attack arrays
static_assert(sizeof(soArray<soCollisionAttackPart>) == 4, "soArray<soCollisionAttackPart> interface size");
static_assert(sizeof(soArrayNull<soCollisionAttackAbsolute>) == 4, "soArrayNull<soCollisionAttackAbsolute> interface size");
#include <so/collision/so_collision_attack_part.h> // BYTES: ... the attack part (its target vector) before the damage array
static_assert(sizeof(soArray<soDamage>) == 4, "soArray<soDamage> interface size");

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

#include <yk/yk_normal.h>
#include <ai/ai_mgr.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <string.h>
#include <st_gw/gr_gw_item.h>

grGWChefEtc* grGWChefEtc::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grGWChefEtc* ground = new (Heaps::StageInstance) grGWChefEtc(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grGWChefEtc::grGWChefEtc(const char* taskName) : grGW(taskName) {
    m_sceneWork = NULL;
    m_sceneNo = 4;
    memset(m_nodeMeal, 0, sizeof(m_nodeMeal));
    memset(m_nodeChef, 0, sizeof(m_nodeChef));
    memset(m_meal, 0, sizeof(m_meal));
    // MATCH-ONLY: clears the chef timer, hp and the three place bytes in one memset, as the original does
    memset(&m_timerChef, 0, 0xc);
    m_posLimitWork = NULL;
    m_posEnd.m_x = 0.0f;
    m_posEnd.m_y = 0.0f;
    m_posEnd.m_z = 0.0f;
    m_posStart.m_x = 0.0f;
    m_posStart.m_y = 0.0f;
    m_posStart.m_z = 0.0f;
    m_posNow.m_x = 0.0f;
    m_posNow.m_y = 0.0f;
    m_posNow.m_z = 0.0f;
    m_rot.m_x = 0.0f;
    m_rot.m_y = 0.0f;
    m_rot.m_z = 0.0f;
    m_flying = 0;
    m_nodeFly = -1;
    m_played = 0;
    m_yakumonoMade = 0;
    _27e[0] = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_hitSet = NULL;
    m_dataGroup = NULL;
    m_data = NULL;
    m_dangerZone[0] = -1;
    m_dangerZone[1] = -1;
    m_dangerZone[2] = -1;
    m_dangerZone[3] = -1;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->clearAll();
    callback->m_numNodeCallbackData = 2;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 4;
    callback->m_nodeCallbackDatas[1].m_flags |= 1;
    callback->m_nodeCallbackDatas[1].m_flags |= 2;
    callback->m_nodeCallbackDatas[1].m_flags |= 4;
}

grGWChefEtc::~grGWChefEtc() {
    if (m_hitData != NULL) {
        // MATCH-ONLY: the hit array is allocated as raw bytes, so its delete[] has no element cookie
        delete[] reinterpret_cast<u8*>(m_hitData);
    }
    m_hitData = NULL;
    if (m_hitSimple != NULL) {
        delete[] reinterpret_cast<u8*>(m_hitSimple);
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

void grGWChefEtc::update(float deltaFrame) {
    grGW::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateScaleBase(deltaFrame);
        updateActive(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The nodes of the model are looked up and the hit object is made the first time the ground is updated.
void grGWChefEtc::updateYakumono(float deltaFrame) {
    if (m_yakumonoMade != 1) {
        m_nodeCooking = getNodeIndex(0, "_CHIF_COOKING");
        m_nodeMeal[0] = getNodeIndex(0, "Chif_A_Cooking_01");
        m_nodeMeal[1] = getNodeIndex(0, "Chif_A_Cooking_02");
        m_nodeMeal[2] = getNodeIndex(0, "Chif_A_Cooking_03");
        m_nodeMeal[3] = getNodeIndex(0, "Chif_A_Cooking_04");
        m_nodeMeal[4] = getNodeIndex(0, "Chif_A_Cooking_05");
        m_nodeMeal[5] = getNodeIndex(0, "Chif_B_Cooking_01");
        m_nodeMeal[6] = getNodeIndex(0, "Chif_B_Cooking_02");
        m_nodeMeal[7] = getNodeIndex(0, "Chif_B_Cooking_03");
        m_nodeMeal[8] = getNodeIndex(0, "Chif_B_Cooking_04");
        m_nodeMeal[9] = getNodeIndex(0, "Chif_B_Cooking_05");
        m_nodeMeal[10] = getNodeIndex(0, "Chif_C_Cooking_01");
        m_nodeMeal[11] = getNodeIndex(0, "Chif_C_Cooking_02");
        m_nodeMeal[12] = getNodeIndex(0, "Chif_C_Cooking_03");
        m_nodeMeal[13] = getNodeIndex(0, "Chif_C_Cooking_04");
        m_nodeMeal[14] = getNodeIndex(0, "Chif_C_Cooking_05");
        m_nodeMeal[15] = getNodeIndex(0, "Chif_D_Cooking_01");
        m_nodeMeal[16] = getNodeIndex(0, "Chif_D_Cooking_02");
        m_nodeMeal[17] = getNodeIndex(0, "Chif_D_Cooking_03");
        m_nodeMeal[18] = getNodeIndex(0, "Chif_D_Cooking_04");
        m_nodeMeal[19] = getNodeIndex(0, "Chif_D_Cooking_05");
        m_nodeChara = getNodeIndex(0, "_CHIF_CHARA");
        m_nodeChef[0][0] = getNodeIndex(0, "Chif_A_Body");
        m_nodeChef[0][1] = getNodeIndex(0, "_CHIF_A_HAND_01");
        m_nodeChef[0][2] = getNodeIndex(0, "_CHIF_A_HAND_02");
        m_nodeChef[1][0] = getNodeIndex(0, "Chif_B_Body");
        m_nodeChef[1][1] = getNodeIndex(0, "Chif_B_Hand_01");
        m_nodeChef[1][2] = getNodeIndex(0, "Chif_B_Hand_02");
        m_nodeChef[2][0] = getNodeIndex(0, "Chif_C_Body");
        m_nodeChef[2][1] = getNodeIndex(0, "Chif_C_Hand_01");
        m_nodeChef[2][2] = getNodeIndex(0, "Chif_C_Hand_02");
        m_nodeChef[3][0] = getNodeIndex(0, "Chif_D_Body");
        m_nodeChef[3][1] = getNodeIndex(0, "Chif_D_Hand_01");
        m_nodeChef[3][2] = getNodeIndex(0, "Chif_D_Hand_02");
        setHit();
        if (m_yakumono != NULL) {
            m_yakumonoMade = 1;
        }
    }
}

void grGWChefEtc::updateActive(float deltaFrame) {
    float* data = static_cast<float*>(getStageData());
    if (data != NULL) {
        m_timer -= deltaFrame;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
        switch (m_state) {
        case 0:
            setMotion(1, false, true, NULL);
            setVisibility(0);
            if (m_attackOnChef == 1) {
                disableAttack(4);
            }
            if (m_meal[0].m_attackOn == 1) {
                disableAttack(0);
            }
            if (m_meal[1].m_attackOn == 1) {
                disableAttack(1);
            }
            if (m_meal[2].m_attackOn == 1) {
                disableAttack(2);
            }
            if (m_meal[3].m_attackOn == 1) {
                disableAttack(3);
            }
            if (m_nodeFly != -1) {
                setNodeVisibility(true, 0, m_nodeFly, true, false);
                m_flying = 1;
                m_posNow.m_x = 0.0f;
                m_posNow.m_y = 0.0f;
                m_posNow.m_z = 0.0f;
                m_rot.m_x = 0.0f;
                m_rot.m_y = 0.0f;
                m_rot.m_z = 0.0f;
            }
            setNodeVisibility(false, 0, m_nodeChara, true, true);
            setNodeVisibility(false, 0, m_nodeCooking, true, true);
            disableHit(0, 0);
            disableHit(1, 0);
            disableHit(2, 0);
            disableHit(3, 0);
            m_state = 1;
            break;
        case 1:
            if (*m_sceneWork == m_sceneNo) {
                selectPosChef();
                m_timerChef = data[28];
                m_hpChef = data[30];
                m_stateChef = 6;
                m_attackOnChef = 0;
                m_meal[0].m_timer = data[33];
                m_meal[0].m_state = 2;
                m_meal[0].m_stage = 0;
                m_meal[0].m_attackOn = 0;
                m_meal[1].m_timer = data[33];
                m_meal[1].m_state = 2;
                m_meal[1].m_stage = 0;
                m_meal[1].m_attackOn = 0;
                m_meal[2].m_timer = data[33];
                m_meal[2].m_state = 2;
                m_meal[2].m_stage = 0;
                m_meal[2].m_attackOn = 0;
                m_meal[3].m_timer = data[33];
                m_meal[3].m_state = 2;
                m_meal[3].m_stage = 0;
                m_meal[3].m_attackOn = 0;
                setMotion(0, true, true, &m_frameCount);
                setMotionFrame(m_frameCount, 0);
                m_frameLast = m_frameCount;
                if (m_motionRatio > 0.0f) {
                    m_motionRatio *= -1.0f;
                }
                m_played = 0;
                m_nodeFly = -1;
                m_state = 3;
            }
            break;
        case 3:
            if (*m_sceneWork != m_sceneNo) {
                setMotion(0, false, true, &m_frameCount);
                if (m_motionRatio < 0.0f) {
                    m_motionRatio *= -1.0f;
                }
                disableHit(0, 0);
                disableAttack(0);
                m_meal[0].m_attackOn = 0;
                disableHit(1, 0);
                disableAttack(1);
                m_meal[1].m_attackOn = 0;
                disableHit(2, 0);
                disableAttack(2);
                m_meal[2].m_attackOn = 0;
                disableHit(3, 0);
                disableAttack(3);
                m_meal[3].m_attackOn = 0;
                disableHit(m_posChef, 0);
                m_state = 4;
            } else {
                if (!m_isVisible) {
                    setVisibility(1);
                }
                if (m_played == 0) {
                    if (getMotionFrame(0) > m_frameLast) {
                        setMotion(1, false, false, NULL);
                        m_played = 1;
                    } else {
                        m_frameLast = getMotionFrame(0);
                    }
                }
                updateChef(deltaFrame);
                updateMeal(deltaFrame);
            }
            break;
        case 4:
            if (getMotionFrame(0) >= m_frameCount) {
                if (m_dangerZone[0] != -1) {
                    g_aiMgr->delDangerZone(m_dangerZone[0]);
                }
                if (m_dangerZone[1] != -1) {
                    g_aiMgr->delDangerZone(m_dangerZone[1]);
                }
                if (m_dangerZone[2] != -1) {
                    g_aiMgr->delDangerZone(m_dangerZone[2]);
                }
                if (m_dangerZone[3] != -1) {
                    g_aiMgr->delDangerZone(m_dangerZone[3]);
                }
                m_dangerZone[0] = -1;
                m_dangerZone[1] = -1;
                m_dangerZone[2] = -1;
                m_dangerZone[3] = -1;
                m_state = 0;
            }
            break;
        }
    }
}

// The chef moves to another place now and then; after the player hit him enough he flies away (state 8) along a line.
void grGWChefEtc::updateChef(float deltaFrame) {
    float* data = static_cast<float*>(getStageData());
    if (data != NULL) {
        m_timerChef -= deltaFrame;
        if (m_timerChef < 0.0f) {
            m_timerChef = 0.0f;
        }
        switch (m_stateChef) {
        case 6:
            if (m_timerChef == 0.0f) {
                selectPosChef();
                if (m_attackOnChef == 1) {
                    disableAttack(4);
                    m_attackOnChef = 0;
                }
                m_timerChef = data[28];
            }
            break;
        case 7:
            if (m_timerChef == 0.0f) {
                u32 node = m_posChef * 3;
                setNodeVisibility(false, 0, getNodeChef(node + 1), true, false);
                setNodeVisibility(true, 0, getNodeChef(node + 2), true, false);
                m_timerChef = data[28];
                m_stateChef = 6;
            }
            break;
        case 8: {
            m_rot.m_z += 25.0f;
            if (m_rot.m_z > 360.0f) {
                m_rot.m_z = m_rot.m_z - 360.0f;
            }
            float t = 1.0f - m_timerChef / 120.0f;
            if (t < 0.0f) {
                t = 0.0f;
            }
            if (t > 1.0f) {
                t = 1.0f;
            }
            if (t == 1.0f) {
                setNodeVisibility(false, 0, m_nodeFly, true, false);
                *m_sceneWork = 4;
            }
            Vec3f dir;
            Vec3f diff = m_posEnd - m_posStart;
            dir.m_x = diff.m_x;
            dir.m_y = diff.m_y;
            dir.m_z = diff.m_z;
            float len = gwLength(dir);
            dir.normalize();
            dir.scale(len * t);
            Vec3f pos = m_posStart + dir;
            m_flying = 1;
            m_posNow.m_x = pos.m_x;
            m_posNow.m_y = pos.m_y;
            m_posNow.m_z = pos.m_z;
            break;
        }
        }
    }
}

// The AI is told to keep away from the square of 40 around the pan's current model.
inline void grGWChefEtc::setDangerZoneMeal(u8 i) {
    Vec2f zone[2]; // the corners
    Vec3f pos;
    getNodePosition(&pos, 0, m_nodeMeal[m_meal[i].m_stage + i * 5]);
    float minY = 20.0f + pos.m_y;
    float minX = pos.m_x - 20.0f;
    float maxY = pos.m_y - 20.0f;
    float maxX = 20.0f + pos.m_x;
    zone[0].m_x = minX;
    zone[0].m_y = minY;
    zone[1].m_x = maxX;
    zone[1].m_y = maxY;
    m_dangerZone[i] = g_aiMgr->setDangerZone(&zone[0], &zone[1], m_dangerZone[i], false, false);
}

// The pans: each one burns through its five models (stage 0 - 4), hurting fighters on the way, and then blinks and starts again.
void grGWChefEtc::updateMeal(float deltaFrame) {
    float* data = static_cast<float*>(getStageData());
    if (data != NULL) {
        for (u8 i = 0; i < 4; i++) {
            Meal& meal = m_meal[i];
            m_meal[i].m_timer -= deltaFrame;
            if (m_meal[i].m_timer < 0.0f) {
                m_meal[i].m_timer = 0.0f;
            }
            switch (meal.m_state) {
            case 2:
                if (meal.m_timer == 0.0f) {
                    float r = randf();
                    if (r < data[34]) {
                        setNodeVisibility(true, 0, m_nodeMeal[meal.m_stage + i * 5], true, false);
                        setDangerZoneMeal(i);
                        meal.m_timer = data[31];
                        meal.m_state = 4;
                    } else {
                        meal.m_timer = data[33];
                    }
                }
                break;
            case 4:
                if (m_played == 1) {
                    setAttackMeal(i);
                    meal.m_attackOn = 1;
                }
                if (meal.m_timer == 0.0f) {
                    if (meal.m_stage == 4 && isTurnMeal(i) == 1) {
                        meal.m_timer = data[31];
                        meal.m_state = 3;
                    } else {
                        setNodeVisibility(false, 0, m_nodeMeal[meal.m_stage + i * 5], true, false);
                        disableAttack(i);
                        meal.m_attackOn = 0;
                        meal.m_stage++;
                        if (meal.m_stage == 5) {
                            disableAttack(i);
                            meal.m_state = 5;
                            meal.m_stage = 4;
                            meal.m_repeat = 15;
                            meal.m_timer = 4.0f;
                            meal.m_attackOn = 0;
                        } else {
                            setNodeVisibility(true, 0, m_nodeMeal[meal.m_stage + i * 5], true, false);
                            setAttackMeal(i);
                            meal.m_attackOn = 1;
                            setDangerZoneMeal(i);
                            meal.m_timer = data[31];
                        }
                    }
                }
                break;
            case 3:
                if (meal.m_timer == 0.0f) {
                    if (meal.m_stage == 0) {
                        meal.m_timer = data[32];
                        meal.m_state = 4;
                    } else {
                        setNodeVisibility(false, 0, m_nodeMeal[meal.m_stage + i * 5], true, false);
                        disableAttack(i);
                        meal.m_attackOn = 0;
                        meal.m_stage--;
                        setNodeVisibility(true, 0, m_nodeMeal[meal.m_stage + i * 5], true, false);
                        setAttackMeal(i);
                        meal.m_attackOn = 1;
                        setDangerZoneMeal(i);
                        meal.m_timer = data[31];
                    }
                }
                break;
            case 5:
                if (meal.m_timer > 2.0f) {
                    setNodeVisibility(true, 0, m_nodeMeal[meal.m_stage + i * 5], true, false);
                } else {
                    setNodeVisibility(false, 0, m_nodeMeal[meal.m_stage + i * 5], true, false);
                }
                if (m_dangerZone[i] != -1) {
                    g_aiMgr->delDangerZone(m_dangerZone[i]);
                    m_dangerZone[i] = -1;
                }
                if (meal.m_timer == 0.0f) {
                    if (meal.m_repeat == 0) {
                        meal.m_stage = 0;
                        meal.m_timer = data[33];
                        meal.m_state = 2;
                    } else {
                        meal.m_repeat--;
                        meal.m_timer = 4.0f;
                    }
                }
                break;
            }
        }
    }
}

void grGWChefEtc::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_numNodeCallbackData = 1;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            calcWorldCallBack->m_numNodeCallbackData = 1;
            Vec3f scale = m_scale * 0.9f;
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_scale.m_x = scale.m_x;
            data->m_scale.m_y = scale.m_y;
            data->m_scale.m_z = scale.m_z;
            if (m_flying == 1) {
                calcWorldCallBack->m_numNodeCallbackData = 2;
                calcWorldCallBack->m_nodeCallbackDatas[1].m_nodeIndex = m_nodeFly;
                data = calcWorldCallBack->m_nodeCallbackDatas;
                data[1].m_pos.m_x = m_posNow.m_x;
                data[1].m_pos.m_y = m_posNow.m_y;
                data[1].m_pos.m_z = m_posNow.m_z;
                data = calcWorldCallBack->m_nodeCallbackDatas;
                data[1].m_rot.m_x = m_rot.m_x;
                data[1].m_rot.m_y = m_rot.m_y;
                data[1].m_rot.m_z = m_rot.m_z;
                Vec3f flyScale = m_scale * 0.9f;
                data = calcWorldCallBack->m_nodeCallbackDatas;
                data[1].m_scale.m_x = flyScale.m_x;
                data[1].m_scale.m_y = flyScale.m_y;
                data[1].m_scale.m_z = flyScale.m_z;
                m_flying = 0;
            }
        }
    }
}

// The hit object: a capsule for each of the four chefs (the chef of the current place is the only one that is on), and the
// attacks of the pans and of the chef.
void grGWChefEtc::setHit() {
    // The hit data arrays are raw allocations (no constructor runs), as in grDxGreensBlockPos::setHit.
    m_hitData = reinterpret_cast<soCollisionHitData*>(new (Heaps::StageInstance) u8[sizeof(soCollisionHitData) * 4]);
    m_hitSimple = reinterpret_cast<soCollisionHitData::Simple*>(new (Heaps::StageInstance) u8[sizeof(soCollisionHitData::Simple) * 4]);
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;
    Vec3f origin;
    getNodePosition(&origin, 0, static_cast<u32>(2));

    for (int i = 0; i < 4; i++) {
        m_hitData[i].m_startOffsetPos.m_x = 0.0f;
        m_hitData[i].m_startOffsetPos.m_y = 8.0f;
        m_hitData[i].m_startOffsetPos.m_z = 0.0f;
        m_hitData[i].m_endOffsetPos.m_x = 0.0f;
        m_hitData[i].m_endOffsetPos.m_y = -8.0f;
        m_hitData[i].m_endOffsetPos.m_z = 0.0f;
        m_hitData[i].m_size = 12.0f;
        m_hitData[i].m_shapeType = soCollision::Shape_Capsule;
        m_hitSimple[i] = m_hitData[i];
        m_hitSimple[i].m_height = soCollisionHitData::Height_Low;
        m_hitSimple[i].m_nodeIndex = m_nodeChef[i][0];
    }
    m_hitSet->m_elements = m_hitSimple;
    m_hitSet->m_size = 4;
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
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 5, 0, soCollisionAttackModuleImpl, 1, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 4, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    // MATCH-ONLY: instantiate the absolute attack before the embedded arrays, in the original weak symbol order.
    if (false) {
        soCollisionAttackAbsolute absolute;
    }
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

// The attack of the chef (his second hand): 10 percent, knocks fighters away at an angle of 90 degrees.
void grGWChefEtc::setAttackChef(u32 index) {
    soCollisionAttackData attack(1.0f);
    Vec3f offset;
    offset.m_x = 0.0f;
    offset.m_y = 0.0f;
    offset.m_z = 0.0f;
    // MATCH-ONLY: a [pos][2] subscript folds the +2 into the load displacement; a flat index keeps it in the index
    u32 nodeIndex = m_posChef * 3 + 2;
    setAttackGimmickDetails(&attack, 10.0f, 1.0f, 1.0f, 1.0f, 0, &offset, 90, 70, 100, 70, getNodeChef(nodeIndex),
                            0x3FF, 7, false, 15, soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Small,
                            soCollisionAttackData::Sound_Attribute_None, false, false, false, true, false, false, 0, 60, false,
                            false, false, soCollisionAttackData::Lr_Check_Pos, false, false, false, false, false,
                            soCollisionAttackData::Region_None, true);
    m_yakumono->setAttack(index, 0, &attack);
}

// The attack of a pan: 4 percent, from the node of the stage of the pan.
void grGWChefEtc::setAttackMeal(u32 index) {
    soCollisionAttackData attack(1.0f);
    Vec3f offset;
    offset.m_x = 0.0f;
    offset.m_y = 0.0f;
    offset.m_z = 0.0f;
    setAttackGimmickDetails(&attack, 4.0f, 1.0f, 1.0f, 1.0f, 8, &offset, 70, 70, 0, 50, m_nodeMeal[index * 5 + m_meal[index].m_stage],
                            0x3FF, 7, false, 15, soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Medium,
                            soCollisionAttackData::Sound_Attribute_Kick, false, false, false, true, false, false, 0, 60, false,
                            false, false, soCollisionAttackData::Lr_Check_Pos, false, false, false, false, false,
                            soCollisionAttackData::Region_None, true);
    m_yakumono->setAttack(index, 0, &attack);
}

// The chef goes to a place next to the one he is at (the places are in a row); the pan and the hit are moved with him.
void grGWChefEtc::selectPosChef() {
    u32 node = m_posChef * 3;
    setNodeVisibility(false, 0, getNodeChef(node + 0), true, false);
    setNodeVisibility(false, 0, getNodeChef(node + 1), true, false);
    setNodeVisibility(false, 0, getNodeChef(node + 2), true, false);
    disableHit(m_posChef, 0);
    float r = randf();
    switch (m_posChef) {
    case 0:
        if (r < 0.5f) {
            m_posChef = 0;
        } else {
            m_posChef = 1;
        }
        break;
    case 1:
        if (r < 1.0f / 3.0f) {
            m_posChef = 0;
        } else if (r < 2.0f / 3.0f) {
            m_posChef = 1;
        } else {
            m_posChef = 2;
        }
        break;
    case 2:
        if (r < 1.0f / 3.0f) {
            m_posChef = 1;
        } else if (r < 2.0f / 3.0f) {
            m_posChef = 2;
        } else {
            m_posChef = 3;
        }
        break;
    case 3:
        if (r < 0.5f) {
            m_posChef = 2;
        } else {
            m_posChef = 3;
        }
        break;
    }
    node = m_posChef * 3;
    setNodeVisibility(true, 0, getNodeChef(node + 0), true, false);
    setNodeVisibility(true, 0, getNodeChef(node + 1), true, false);
    if (m_played == 1) {
        enableHit(m_posChef, 0);
    }
}

// The pan of the place that the chef is at is turned (the chef flips the meal); this is true once for each time.
bool grGWChefEtc::isTurnMeal(u32 index) {
    float* data = static_cast<float*>(getStageData());
    if (data == NULL) {
        return false;
    }
    if (m_stateChef != 6) {
        return false;
    }
    if (m_posChef == index) {
        m_stateChef = 7;
        m_timerChef = data[31];
        return true;
    }
    return false;
}

// A pan burned a fighter: the flames of that pan go out for a while.
void grGWChefEtc::onInflict(const soCollisionLog* log, u32 unk, float damage) {
    m_meal[log->m_damageIndex].m_state = 5;
    disableAttack(log->m_damageIndex);
    m_meal[log->m_damageIndex].m_timer = 4.0f;
    m_meal[log->m_damageIndex].m_attackOn = 0;
    m_meal[log->m_damageIndex].m_repeat = 15;
}

// The chef was hit: when his strength is used up he flies away from his place to a random place of the border of the camera.
void grGWChefEtc::onDamage(int index, soDamage* __restrict damage, soDamageAttackerInfo* attackerInfo) {
    float power = damage->unk4;
    m_yakumono->getDamage();
    m_hpChef = m_hpChef - power;
    if (m_hpChef < 0.0f) {
        m_stateChef = 8;
        m_timerChef = 120.0f;
        disableHit(m_posChef, 0);
        if (damage->unk7c == -1.0f) {
            Vec3f* limit = m_posLimitWork;
            float y = limit[0].m_y - limit[1].m_y * randf();
            float x = limit[0].m_x;
            m_posEnd.m_x = x;
            m_posEnd.m_y = y;
            m_posEnd.m_z = 0.0f;
        } else {
            Vec3f* limit = m_posLimitWork;
            float y = limit[0].m_y - limit[1].m_y * randf();
            float x = limit[1].m_x;
            m_posEnd.m_x = x;
            m_posEnd.m_y = y;
            m_posEnd.m_z = 0.0f;
        }
        m_nodeFly = getNodeChef(m_posChef * 3);
        getNodePosition(&m_posNow, 0, m_nodeFly);
        m_posStart.m_x = m_posNow.m_x;
        m_posStart.m_y = m_posNow.m_y;
        m_posStart.m_z = m_posNow.m_z;
        setNodeVisibility(false, 0, getNodeChef(m_posChef * 3 + 1), true, false);
        setNodeVisibility(false, 0, getNodeChef(m_posChef * 3 + 2), true, false);
    }
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off
