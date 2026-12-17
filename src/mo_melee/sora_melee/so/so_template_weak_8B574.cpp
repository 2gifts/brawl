#define SO_VALUE_ACCESSER_EXTEND_PARAM_TAKES_ACCESSER // the extend accesser slot receives the module accesser
#define SO_VALUE_ACCESSER_8B574 // adds the static isControllerValue / isEnableSpeedOperation entry points
#include <so/so_value_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_common_data_accesser.h>
#include <so/stageobject.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <so/item/so_item_manage_module_impl.h>
#include <so/controller/so_controller_module_impl.h>
#include <so/camera/so_camera_module_simple.h>
#include <so/team/so_team_module.h>
#include <so/team/so_team.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/situation/so_situation_module_impl.h>
#include <st/stage.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <cm/cm_camera_controller.h>
#include <math.h>
#include <string.h>

extern int g_soValueVariation;

// HYPOTHESIS: the table of the registered value accessers, indexed by variation, with its own init flag.
static soValueAccesser* s_valueAccessers[5];
static bool s_valueAccessersInit;

soValueAccesser::soValueAccesser(int variation) {
    if (!s_valueAccessersInit) {
        memset(s_valueAccessers, 0, sizeof(s_valueAccessers));
        s_valueAccessersInit = true;
    }
    s_valueAccessers[variation] = this;
    m_variation = variation;
}

soValueAccesser::~soValueAccesser() {
    s_valueAccessers[m_variation] = NULL;
}

// BYTES: the camera range cases compare the id signed (as isControllerValueCore does).
// The order of the cases is the original's (position z right after y, the ground speed before the camera ranges).
float soValueAccesser::getVariableFloatCore(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    s32 kind = id;
    switch (kind) {
    case Var_Float_Motion_Frame:
        return moduleAccesser->getMotionModule().getFrame();
    case Var_Float_Motion_End_Frame:
        return moduleAccesser->getMotionModule().getEndFrame();
    case Var_Float_Damage:
        return moduleAccesser->getDamageModule().getDamage(0);
    case Var_Float_Posture_Pos_X:
        return moduleAccesser->getPostureModule().getPos().m_x;
    case Var_Float_Posture_Pos_Y:
        return moduleAccesser->getPostureModule().getPos().m_y;
    case Var_Float_Posture_Pos_Z:
        return moduleAccesser->getPostureModule().getPos().m_z;
    case Var_Float_Posture_Rot_X:
        return moduleAccesser->getPostureModule().getRot(0).m_x;
    case Var_Float_Posture_Rot_Y:
        return moduleAccesser->getPostureModule().getRot(0).m_y + moduleAccesser->getPostureModule().getRotYLr();
    case Var_Float_Posture_Rot_Z:
        return moduleAccesser->getPostureModule().getRot(0).m_z;
    case Var_Float_Posture_Lr:
        return moduleAccesser->getPostureModule().getLr();
    case Var_Float_Posture_Lr_Rv:
        return -moduleAccesser->getPostureModule().getLr();
    case Var_Float_Motion_Other_1_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimFrame(0);
    case Var_Float_Motion_Other_2_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimFrame(1);
    case Var_Float_Motion_Other_3_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimFrame(2);
    case Var_Float_Motion_Other_4_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimFrame(3);
    case Var_Float_Motion_Other_5_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimFrame(4);
    case Var_Float_Motion_Other_1_End_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimEndFrame(0);
    case Var_Float_Motion_Other_2_End_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimEndFrame(1);
    case Var_Float_Motion_Other_3_End_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimEndFrame(2);
    case Var_Float_Motion_Other_4_End_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimEndFrame(3);
    case Var_Float_Motion_Other_5_End_Frame:
        return moduleAccesser->getMotionModule().getOtherAnimEndFrame(4);
    case Var_Float_Posture_Scale:
        return moduleAccesser->getPostureModule().getScale();
    case Var_Float_Kinetic_Sum_Speed_X:
        return moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_x;
    case Var_Float_Kinetic_Sum_Speed_Y:
        return moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_y;
    case Var_Float_Motion_Rate:
        return moduleAccesser->getMotionModule().getRate();
    case Var_Float_Controller_Stick_X:
        return moduleAccesser->getControllerModule().getStickX() * moduleAccesser->getPostureModule().getLr();
    case Var_Float_Controller_Stick_X_Rv:
        return moduleAccesser->getControllerModule().getStickX() * -moduleAccesser->getPostureModule().getLr();
    case Var_Float_Kinetic_Sum_Speed_X_Abs:
        return fabs(moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_x);
    case Var_Float_Kinetic_Sum_Speed_X_Lr:
        return moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_x * moduleAccesser->getPostureModule().getLr();
    case Var_Float_Kinetic_Sum_Speed_X_Lr_Rv:
        return moduleAccesser->getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_x * -moduleAccesser->getPostureModule().getLr();
    case Var_Float_Ground_Down_Movement_Speed:
        return moduleAccesser->getGroundModule().getDownMovementSpeed(0).m_y;
    case Var_Float_Camera_Range_Up:
    case Var_Float_Camera_Range_Down:
    case Var_Float_Camera_Range_Right:
    case Var_Float_Camera_Range_Left: {
        CameraController* cameraController = CameraController::getInstance();
        switch (kind) {
        case Var_Float_Camera_Range_Up:
            return cameraController->m_stageCameraBounds.m_up;
        case Var_Float_Camera_Range_Down:
            return cameraController->m_stageCameraBounds.m_down;
        case Var_Float_Camera_Range_Right:
            return cameraController->m_stageCameraBounds.m_right;
        case Var_Float_Camera_Range_Left:
            return cameraController->m_stageCameraBounds.m_left;
        }
        break;
    }
    case Var_Float_Dead_Range_Up:
    case Var_Float_Dead_Range_Down:
    case Var_Float_Dead_Range_Right:
    case Var_Float_Dead_Range_Left: {
        // HYPOTHESIS: unk158..unk164 are the dead range (left, right, up, down) next to the camera bounds.
        CameraController* cameraController = CameraController::getInstance();
        switch (kind) {
        case Var_Float_Dead_Range_Up:
            return cameraController->unk160;
        case Var_Float_Dead_Range_Down:
            return cameraController->unk164;
        case Var_Float_Dead_Range_Right:
            return cameraController->unk15C;
        case Var_Float_Dead_Range_Left:
            return cameraController->unk158;
        }
        break;
    }
    case Var_Float_Damage_Reaction:
        return moduleAccesser->getDamageModule().getReaction(0);
    case Var_Float_Ground_Down_Friction:
        return moduleAccesser->getGroundModule().getDownFriction(0);
    }
    return 0.0f;
}

// HYPOTHESIS: the last status transition holds the group and unit ids.
struct soStatusLastTransition {
    s32 m_groupId;
    s32 m_unitId;
};

int soValueAccesser::getVariableIntCore(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    switch (id) {
    case Var_Int_Motion_Kind:
        return moduleAccesser->getMotionModule().getKind();
    case Var_Int_Status_Kind:
        return moduleAccesser->getStatusModule().getStatusKind();
    case Var_Int_Status_Ground_Correct_Kind:
        return static_cast<u8>(moduleAccesser->getStatusModule().getStatusGroundCorrect(-1));
    case Var_Int_Status_Prev_Kind:
        return moduleAccesser->getStatusModule().getPrevStatusKind(0);
    case Var_Int_Status_Last_Transition_Group_Id:
        return static_cast<soStatusLastTransition*>(moduleAccesser->getStatusModule().getLastStatusTransitionInfo())->m_groupId;
    case Var_Int_Status_Last_Transition_Unit_Id:
        return static_cast<soStatusLastTransition*>(moduleAccesser->getStatusModule().getLastStatusTransitionInfo())->m_unitId;
    case Var_Int_Pickable_Item_Size:
        return moduleAccesser->getItemManageModule().getPickableItemSize();
    case Var_Int_Pickable_Item_Kind:
        return moduleAccesser->getItemManageModule().getPickableItemKind();
    case Var_Int_Have_Item_Size:
        return moduleAccesser->getItemManageModule().getHaveItemSize(0);
    case Var_Int_Have_Item_Kind:
        return moduleAccesser->getItemManageModule().getHaveItemKind(0);
    case Var_Int_Motion_Partial_1_Kind:
        return moduleAccesser->getMotionModule().getPartialKind(0);
    case Var_Int_Motion_Partial_2_Kind:
        return moduleAccesser->getMotionModule().getPartialKind(1);
    case Var_Int_Motion_Other_1_Kind:
        return moduleAccesser->getMotionModule().getOtherAnimKind(0);
    case Var_Int_Motion_Other_2_Kind:
        return moduleAccesser->getMotionModule().getOtherAnimKind(1);
    case Var_Int_Motion_Other_3_Kind:
        return moduleAccesser->getMotionModule().getOtherAnimKind(2);
    case Var_Int_Motion_Other_4_Kind:
        return moduleAccesser->getMotionModule().getOtherAnimKind(3);
    case Var_Int_Motion_Other_5_Kind:
        return moduleAccesser->getMotionModule().getOtherAnimKind(4);
    case Var_Int_Controller_Flick_X:
        return moduleAccesser->getControllerModule().getFlickX();
    case Var_Int_Shoot_Item_Bullet:
        return moduleAccesser->getItemManageModule().getShootItemBullet(0);
    case Var_Int_Have_Item_Hold_Kind:
        return moduleAccesser->getItemManageModule().getHaveItemHoldKind(0);
    case Var_Int_Camera_Quake_Kind:
        return moduleAccesser->getCameraModule().getQuakeKind();
    case Var_Int_Team_No:
        return moduleAccesser->getTeamModule().getTeam()->getNo();
    case Var_Int_Task_Id:
        return moduleAccesser->getStageObject().getTaskId();
    case Var_Int_Ground_Correct_Kind:
        return static_cast<u8>(moduleAccesser->getGroundModule().getCorrect(0));
    case Var_Int_Kinetic_Type:
        return moduleAccesser->getKineticModule().getKineticType();
    case Var_Int_Situation_Kind:
        return moduleAccesser->getSituationModule().getKind();
    case Var_Int_Stage_Default_Light_Set_Index:
        if (g_Stage != NULL) {
            return static_cast<u8>(g_Stage->getDefaultLightSetIndex());
        }
        break;
    }
    return 0;
}

void* soValueAccesser::getVariableIndefiniteCore(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    return NULL;
}

float soValueAccesser::getConstantFloatCore(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    switch (id) {
    case 2000:
        return moduleAccesser->getMotionModule().getEndFrame();
    }
    return g_soCommonDataAccesser.getParamCommonFloat(g_soValueVariation, id);
}

int soValueAccesser::getConstantIntCore(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    return g_soCommonDataAccesser.getParamCommonInt(g_soValueVariation, id);
}

void* soValueAccesser::getConstantIndefiniteCore(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    return g_soCommonDataAccesser.getParamCommonIndefinite(g_soValueVariation, id);
}

bool soValueAccesser::isControllerValueCore(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    s32 kind = id;
    if (kind < 999) {
        if (kind >= Var_Float_Controller_Stick_X && kind <= Var_Float_Controller_Stick_X_Rv) {
            return true;
        }
    } else if (kind > 19999 && kind < 20999) {
        if (kind >= Var_Int_Controller_Flick_X && kind <= Var_Int_Controller_Flick_X) {
            return true;
        }
    }
    return false;
}

float soValueAccesser::getVariableFloat(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    return s_valueAccessers[moduleAccesser->getStageObject().soGetKind()]->getVariableFloatCore(moduleAccesser, id, p3);
}

int soValueAccesser::getVariableInt(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    return s_valueAccessers[moduleAccesser->getStageObject().soGetKind()]->getVariableIntCore(moduleAccesser, id, p3);
}

void* soValueAccesser::getVariableIndefinite(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    return s_valueAccessers[moduleAccesser->getStageObject().soGetKind()]->getVariableIndefiniteCore(moduleAccesser, id, p3);
}

static inline soValueAccesser* getValueAccesser(soModuleAccesser* moduleAccesser) {
    return s_valueAccessers[moduleAccesser->getStageObject().soGetKind()];
}

float soValueAccesser::getConstantFloat(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    if (static_cast<s32>(id) > 3999) {
        return getValueAccesser(moduleAccesser)->getExtendParamAccesser(moduleAccesser)->getParamFloat(moduleAccesser, id, p3);
    }
    return getValueAccesser(moduleAccesser)->getConstantFloatCore(moduleAccesser, id, p3);
}

int soValueAccesser::getConstantInt(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    if (static_cast<s32>(id) > 23999) {
        return getValueAccesser(moduleAccesser)->getExtendParamAccesser(moduleAccesser)->getParamInt(moduleAccesser, id, p3);
    }
    return getValueAccesser(moduleAccesser)->getConstantIntCore(moduleAccesser, id, p3);
}

void* soValueAccesser::getConstantIndefinite(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    if (static_cast<s32>(id) > 43999) {
        return getValueAccesser(moduleAccesser)->getExtendParamAccesser(moduleAccesser)->getParamIndefinite(moduleAccesser, id, p3);
    }
    return getValueAccesser(moduleAccesser)->getConstantIndefiniteCore(moduleAccesser, id, p3);
}

static inline bool isWorkId(u32 id) {
    s32 kind = (id >> 28) & 0xF;
    return kind > 0 && kind < 3;
}

#pragma auto_inline off
float soValueAccesser::getValueFloat(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    if (isWorkId(id)) {
        if (static_cast<s32>((id >> 24) & 0xF) == 0) {
            return moduleAccesser->getWorkManageModule().getInt(id);
        }
        return moduleAccesser->getWorkManageModule().getFloat(id);
    }
    s32 kind = id;
    if (kind > 19999) {
        return getValueInt(moduleAccesser, id, p3);
    }
    if (kind < 1999) {
        return getValueAccesser(moduleAccesser)->getVariableFloatCore(moduleAccesser, id, p3);
    }
    if (kind > 3999) {
        return getValueAccesser(moduleAccesser)->getExtendParamAccesser(moduleAccesser)->getParamFloat(moduleAccesser, id, p3);
    }
    return getValueAccesser(moduleAccesser)->getConstantFloatCore(moduleAccesser, id, p3);
}

int soValueAccesser::getValueInt(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    if (isWorkId(id)) {
        if (static_cast<s32>((id >> 24) & 0xF) == 1) {
            return moduleAccesser->getWorkManageModule().getFloat(id);
        }
        return moduleAccesser->getWorkManageModule().getInt(id);
    }
    s32 kind = id;
    if (kind < 19999) {
        return getValueFloat(moduleAccesser, id, p3);
    }
    if (kind < 21999) {
        return getValueAccesser(moduleAccesser)->getVariableIntCore(moduleAccesser, id, p3);
    }
    if (kind > 23999) {
        return getValueAccesser(moduleAccesser)->getExtendParamAccesser(moduleAccesser)->getParamInt(moduleAccesser, id, p3);
    }
    return getValueAccesser(moduleAccesser)->getConstantIntCore(moduleAccesser, id, p3);
}
bool soValueAccesser::isControllerValue(soModuleAccesser* moduleAccesser, u32 id, u32 p3) {
    if (isWorkId(id)) {
        return false;
    }
    return getValueAccesser(moduleAccesser)->isControllerValueCore(moduleAccesser, id, p3);
}

bool soValueAccesser::isEnableSpeedOperation(soModuleAccesser* moduleAccesser) {
    return getValueAccesser(moduleAccesser)->isEnableSpeedOperationCore(moduleAccesser);
}

bool soValueAccesser::isEnableSpeedOperationCore(soModuleAccesser* moduleAccesser) {
    return true;
}

#pragma auto_inline reset
