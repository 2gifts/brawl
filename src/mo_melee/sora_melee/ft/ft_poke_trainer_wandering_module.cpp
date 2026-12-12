// TODO: clean up - MATCH-ONLY (compiler workaround): MWCC hits an internal compiler error (CTemplateTools.c:256) on the
// explicit builder instantiations of ft_builder_noinline.h depending on how many preprocessor names the unit has seen
// (adding or removing an unused #ifdef name flips it). This unused name keeps the unit compiling; change it if the ICE returns.
#ifdef FT_POKETRAINER_ICE_DODGE_0
#endif
#ifdef FT_POKETRAINER_ICE_DODGE_WAND_X0
#endif
#ifdef FT_POKETRAINER_ICE_DODGE_WAND_X1
#endif
#ifdef FT_POKETRAINER_ICE_DODGE_WAND_X2
#endif
#ifdef FT_POKETRAINER_ICE_DODGE_HX0
#endif
#define FT_FIGHTER_ANIMCMD_LONG
#define FT_POKETRAINER_DISGUISE_PUSH_RANGE
#define FT_POKETRAINER_ARTICLE_POOLS
#define FT_ANIMCMD_ARRAY_NULL_INLINE_CTOR
#define WN_WEAPON_ANIMCMD_LONG
#define WN_ARTICLE_MANAGE_BUILDER_OUT_OF_LINE
#define SO_EVENT_PRESENTER_STORE_NULL_LIST
#define FT_PRESENTER_RELOAD_MANAGE_ID
#define FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
#define FT_NULL_TAIL_MODULES
#define FT_SOUND_GENERATOR_DTOR_INLINE
#define FT_GIMMICK_POOL_INLINE_DTOR
#define FT_VIRTUAL_NODE_POOL_INLINE_DTOR
#define FT_GENERAL_WORK_ABSTRACT_DTOR_INLINE
#define FT_TEAM_INLINE_DTOR
#define FT_MODULE_BUILDER
#define FT_POKETRAINER_NULL_SHAKE
#define FT_POKETRAINER_AREA_CONFIG
#define FT_POKETRAINER_MOTION
#define FT_POKETRAINER_HIT_CATEGORY
#define FT_POKETRAINER_ARRAY_NULL_INLINE
#define FT_POKETRAINER_MOTION_DTOR
#define FT_POKETRAINER_ATTACK_SEVEN
#define SO_OTHER_ANIM_CTOR
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_DTOR
#define SO_COLLISION_GROUP_ALIGNED
#define WN_WEAPON_BUILDER
#define SO_NULLABLE_INLINE_CTOR
#define SO_GENERAL_WORK_BOUNDED_CLEAR
#define FT_EXTEND_PARAM_EX_SETUP_OUT_OF_LINE
#define SO_GENERAL_WORK_SIMPLE_CTOR_INLINE
#define FT_EXTEND_PARAM_EX_DTOR_OUT_OF_LINE
#include <ft/builder/ft_dol_array_list.h>
#include <ft/ft_event_unit_instance.h>
#include <ft/poke/ft_poke_trainer.h>
#pragma force_active on
#pragma force_active off
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <so/so_slow.h>
#include <so/motion/so_motion_change_param.h>
#include <mt/mt_prng.h>
#include <so/article/so_article.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_external_value_accesser.h>
#include <gf/gf_task_scheduler.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <st/stage.h>
#include <ai/ai_mgr.h>
#include <types.h>
#include <so/templates/so_array_value_wnPokeTrainerMBall_BallInfo.h>
#define FT_NOINLINE_SKIP_SHARED_DEFS
#define FT_BC ftPokeTrainerBuildConfig
#include <ft/builder/ft_builder_noinline.h>
#include <cm/cm_camera_controller.h>
#include <nw4r/math/math_arithmetic.h>
#include <ai/ai_cl_block.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_line.h>
#include <gr/collision/gr_collision_test_types.h>
#include <so/ground/so_ground_util.h>
#include <so/so_module_accesser.h>
#include <types.h>

// ftPokeTrainerWanderingModule pieces (sora_melee 0x387594..0x389D54): the Pokemon Trainer walking beside the stage. The
// constructor (0x387594, a virtual class with two arrays the header does not model yet), start and the helpers that read
// the literal pool through one base register (0x388068, 0x388298, 0x388674, 0x388FA8) and 0x388B04 are not decompiled yet.

// TODO: clean up - MATCH-ONLY: the unit's literal pool is not split, so the literals are read through their pool
// labels (0.0f, 57.29578f degrees per radian, 5.0f, 200.0f) to keep the relocations equal.
extern "C" {
extern const float lbl_27_rodata_7C8C;
extern const float lbl_27_rodata_7CB0[];
extern const float lbl_27_rodata_7CA0;
extern const float lbl_27_rodata_7CE8[];
}

// TODO: clean up - placeholder fn_ names (no map names) for the module's helpers that are not decompiled yet.
extern "C" void fn_27_388068(ftPokeTrainerWanderingModule* module, ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc);
extern "C" void fn_27_388298(ftPokeTrainerWanderingModule* module, soModuleAccesser* acc, float left, float right, float unk);
extern "C" void fn_27_388674(ftPokeTrainerWanderingModule* module, ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc);
extern "C" void fn_27_388FA8(ftPokeTrainerWanderingModule* module, ftPokeTrainer* trainer, soModuleAccesser* acc);

// Puts the trainer on its stage position again: the stage's trainer line, split in fifths by the slot.
void ftPokeTrainerWanderingModule::replace(u8 index, ftPokeTrainer* trainer, soModuleAccesser* acc) {
    Vec3f pos = acc->getPostureModule().getPos();
    if (g_Stage->m_stageKind == Stages::Emblem) {
        ftManager* manager = g_ftManager;
        m_posIndex = index + manager->getPlayerNo(acc->getWorkManageModule().getInt(0x10000000)) / 2;
    } else {
        m_posIndex = index;
    }
    Vec3f left;
    Vec3f right;
    g_Stage->getPokeTrainerPos(&left, &right, m_posIndex);
    pos.m_x = left.m_x + ((m_slot + 1) / lbl_27_rodata_7CA0) * (right.m_x - left.m_x);
    pos.m_y = left.m_y;
    pos.m_z = left.m_z;
    acc->getPostureModule().initPos(&pos);
    acc->getGroundModule().setZ(pos.m_z);
    if (acc->getGroundModule().attachGround(0) == true) {
        acc->getSituationModule().setKind(Situation_Ground, false);
    } else {
        acc->getSituationModule().setKind(Situation_Air, false);
    }
}

// TODO: clean up - placeholder fn_ name (no map name) for the module's helper at 0x38851C: over the joint lines of the
// AI block (left from the start line, then right), the nearest floor ends left and right of the position. The module
// itself is not read.
extern "C" void fn_27_38851C(ftPokeTrainerWanderingModule* module, AiClBlock* block, Vec3f* pos, Vec2f* left, Vec2f* right) {
    for (tag_AiClJointList* list = block->m_joint; list != NULL; list = list->m_next) {
        if (list->m_collision.isValid()) {
            grCollision* coll = list->m_collision.getCollision();
            grCollisionLine* line = list->m_line;
            bool isRight = false;
            while (line != NULL) {
                if (line->m_isUnder == true && !line->m_isTargetOther) {
                    grCollSegmentEx seg;
                    coll->getSegment(&seg, line, 0);
                    if (seg.m_segment.m_p1Pos.m_x <= pos->m_x) {
                        if (left->m_x < seg.m_segment.m_p1Pos.m_x) {
                            left->m_x = seg.m_segment.m_p1Pos.m_x;
                        }
                    } else if (seg.m_segment.m_p0Pos.m_x >= pos->m_x) {
                        if (right->m_x > seg.m_segment.m_p0Pos.m_x) {
                            right->m_x = seg.m_segment.m_p0Pos.m_x;
                        }
                    }
                }
                grCollisionLine* next;
                if (!isRight) {
                    if (line == list->m_leftLine) {
                        if (list->m_line == list->m_rightLine) {
                            next = NULL;
                        } else {
                            next = coll->getRightLine(list->m_line);
                            isRight = true;
                        }
                    } else {
                        next = coll->getLeftLine(line);
                    }
                } else if (line == list->m_rightLine) {
                    next = NULL;
                } else {
                    next = coll->getRightLine(line);
                }
                line = next;
            }
        }
    }
}

// TODO: clean up - placeholder fn_ name for the one-line accessor at 0x388920 (whether the AI manager is enabled).
extern "C" u8 fn_27_388920() {
    return g_aiMgr->m_enable;
}

Vec3f ftPokeTrainerWanderingModule::getTargetUpperPos(soModuleAccesser* acc) {
    Vec3f pos;
    pos.m_x = acc->getWorkManageModule().getFloat(0x11000013);
    pos.m_y = CameraController::getInstance()->m_stageCameraBounds.m_up;
    if (acc->getWorkManageModule().isFlag(0x1200003f) == true) {
        pos.m_z = lbl_27_rodata_7C8C;
    } else {
        pos.m_z = acc->getPostureModule().getPos().m_z;
    }
    return pos;
}

static inline float clampAngle(float value, float min, float max) {
    float result = nw4r::math::FSelect(value - min, value, min);
    return nw4r::math::FSelect(result - max, max, result);
}

void ftPokeTrainerWanderingModule::setDirectionTarget(soModuleAccesser* acc) {
    Vec3f pos = acc->getPostureModule().getPos();
    float targetX = acc->getWorkManageModule().getFloat(0x11000013);
    float targetY = acc->getWorkManageModule().getFloat(0x11000014);
    float dy = targetY - pos.m_y;
    float dx = targetX - pos.m_x;
    float angle = lbl_27_rodata_7CB0[0] * (float)atan2(dx, dy);
    float limit = soValueAccesser::getConstantFloat(acc, 0xfa3, 0);
    float clamped = clampAngle(angle, -limit, limit);
    acc->getWorkManageModule().setFloat(clamped, 0x11000018);
    acc->getStageObject().updateNodeSRT();
}

// Counts the frames the trainer spends in a dead area (state 1) or off camera (state 2); with flag bit 0 set, a trainer
// that keeps out of the area it may leave falls out of the stage.
void ftPokeTrainerWanderingModule::preprocessFixPosition(ftPokeTrainer* trainer, soModuleAccesser* acc) {
    switch (m_state) {
    case 1: {
        Vec3f pos = acc->getPostureModule().getPos();
        soGroundUtil::DeadAreaCheckResult area = soGroundUtil::checkDeadArea(&pos, lbl_27_rodata_7C8C, lbl_27_rodata_7C8C);
        s32 count = acc->getWorkManageModule().getInt(0x10000044);
        if (area != soGroundUtil::Dead_Area_Check_Result_None) {
            acc->getWorkManageModule().setInt(count + 1, 0x10000044);
        } else {
            acc->getWorkManageModule().setInt(0, 0x10000044);
        }
        if (m_flags & 1) {
            if (acc->getSituationModule().getKind() != Situation_Outfield && area != soGroundUtil::Dead_Area_Check_Result_None) {
                bool fall = true;
                if ((m_flags & 2) && (area == soGroundUtil::Dead_Area_Check_Result_Outside_Left ||
                                      area == soGroundUtil::Dead_Area_Check_Result_Outside_Right)) {
                    fall = false;
                }
                if ((m_flags & 4) && (area == soGroundUtil::Dead_Area_Check_Result_Outside_Up ||
                                      area == soGroundUtil::Dead_Area_Check_Result_Outside_Down)) {
                    fall = false;
                }
                if (fall == true && count > acc->getWorkManageModule().getInt(0x10000044)) {
                    acc->getSituationModule().setKind(Situation_Outfield, false);
                    acc->getGroundModule().setCorrect(soGroundShapeImpl::Correct_None, 0);
                }
            }
        }
        break;
    }
    case 2: {
        s32 count = acc->getWorkManageModule().getInt(0x10000044);
        if (!acc->getCameraModule().isClipIn(false)) {
            acc->getWorkManageModule().setInt(count + 1, 0x10000044);
        } else {
            acc->getWorkManageModule().setInt(0, 0x10000044);
        }
        break;
    }
    }
}

// HYPOTHESIS: an inline of the original (its two positions take the last stack slots, after the caller's own locals):
// the walking range is the stage's trainer line at the position index.
static inline void setStageRange(ftPokeTrainerWanderingModule* module, soModuleAccesser* acc) {
    Vec3f left;
    Vec3f right;
    g_Stage->getPokeTrainerPos(&left, &right, module->m_posIndex);
    fn_27_388298(module, acc, left.m_x, right.m_x, lbl_27_rodata_7C8C);
}

// The trainer's walk for the frame: state 1 keeps it on its stage position (or on the line of positions, or above the
// stage when it fell out), state 2 follows the partner and falls back to the stage after 120 frames in a dead area.
void ftPokeTrainerWanderingModule::processFixPosition(ftPokeTrainer* trainer, Fighter* partner, soModuleAccesser* acc) {
    switch (m_state) {
    case 1:
        acc->getWorkManageModule().onFlag(0x12000040);
        if (acc->getWorkManageModule().isFlag(0x1200003e) == true) {
            fn_27_388068(this, trainer, partner, acc);
        }
        if (g_Stage != NULL) {
            setStageRange(this, acc);
        }
        if (m_flags & 8) {
            Vec3f pos;
            g_Stage->getPokeTrainerPos(&pos, &pos, m_slot);
            acc->getPostureModule().setPos(&pos);
            Vec3f target(acc->getWorkManageModule().getFloat(0x11000013), acc->getWorkManageModule().getFloat(0x11000014), lbl_27_rodata_7C8C);
            float dz = __fabs(target.m_z - pos.m_z);
            if (dz < lbl_27_rodata_7CE8[0]) {
                float dy = __fabs(target.m_y - pos.m_y);
                if (dy < lbl_27_rodata_7CE8[0]) {
                    acc->getWorkManageModule().offFlag(0x1200003f);
                    break;
                }
            }
            // The original reads the flag here and drops the result.
            acc->getWorkManageModule().isFlag(0x1200003f);
            acc->getWorkManageModule().onFlag(0x1200003f);
        } else if (acc->getSituationModule().getKind() == Situation_Outfield) {
            Vec3f upper = getTargetUpperPos(acc);
            acc->getPostureModule().setPos(&upper);
            acc->getWorkManageModule().onFlag(0x1200003f);
        } else {
            acc->getWorkManageModule().offFlag(0x1200003f);
        }
        break;
    case 2:
        fn_27_388674(this, trainer, partner, acc);
        if (acc->getSituationModule().getKind() == Situation_Outfield) {
            Vec3f upper = getTargetUpperPos(acc);
            acc->getPostureModule().setPos(&upper);
            acc->getWorkManageModule().onFlag(0x1200003f);
        } else {
            if (acc->getWorkManageModule().getInt(0x10000044) > 120) {
                if (!acc->getWorkManageModule().isFlag(0x12000040)) {
                    fn_27_388FA8(this, trainer, acc);
                }
            }
            acc->getWorkManageModule().offFlag(0x1200003f);
        }
        break;
    }
}
