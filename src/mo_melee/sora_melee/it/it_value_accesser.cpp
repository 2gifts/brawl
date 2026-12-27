#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST // BYTES: the direction to the target loads its four halves into f0-f3
#include <ft/fighter.h>
#include <ft/ft_external_value_accesser.h>
#include <gf/gf_task.h>
#include <it/it_extend_param_accesser.h>
#include <it/it_resource_module_impl.h>
#include <it/it_value_accesser.h>
#include <it/item.h>
#include <it/kinetic/it_kinetic_module_impl.h>
#include <math.h>
#include <so/damage/so_damage_module_impl.h>
#include <so/kinetic/so_kinetic_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/motion/so_motion_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_external_value_accesser.h>
#include <so/so_module_accesser.h>
#include <so/so_world.h>
#include <so/work/so_work_manage_module_impl.h>
#include <types.h>

extern itExtendParamAccesser g_itExtendParamAccesser;

itValueAccesser::itValueAccesser() : soValueAccesser(4) { }

itExtendParamAccesser* itValueAccesser::getExtendParamAccesser(soModuleAccesser* moduleAccesser) {
    return &g_itExtendParamAccesser;
}

// The length of a vector with z squared added last, as the target distance is measured.
static inline float itValueLength(const Vec3f& v) {
    float lengthSquared = v.m_z * v.m_z + (v.m_x * v.m_x + v.m_y * v.m_y);
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

// Ids below 1000 are the common ones. The target position is the one the item's AI keeps in its float work
// (0x11000007, 0x11000008).
float itValueAccesser::getVariableFloatCore(const soModuleAccesser& moduleAccesser, u32 id, u32 index) {
    s32 kind = id;
    if (kind <= 999) {
        return soValueAccesser::getVariableFloatCore(moduleAccesser, id, index);
    }
    soWorkManageModule& work = moduleAccesser.getWorkManageModule();
    switch (kind) {
    case Var_Float_Kinetic_Energy_AI_Move_Speed_X:
        return moduleAccesser.getKineticModule().getEnergy(4)->getSpeed().m_x;
    case Var_Float_Kinetic_Energy_AI_Move_Speed_Y: {
        float speedY = moduleAccesser.getKineticModule().getEnergy(4)->getSpeed().m_y;
        if (moduleAccesser.getKineticModule().getEnergy(2)->isEnable()) {
            speedY += moduleAccesser.getKineticModule().getEnergy(2)->getSpeed().m_y;
        }
        return speedY;
    }
    case Var_Float_Kinetic_Sum_Speed:
        return moduleAccesser.getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).length();
    case Var_Float_Kinetic_Sum_Speed_X:
        return moduleAccesser.getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_x;
    case Var_Float_Kinetic_Sum_Speed_Y:
        return moduleAccesser.getKineticModule().getSumSpeed(soKineticEnergy::AttributeFlag(1)).m_y;
    case Var_Float_Motion_Trans_Move_Speed_X:
        return moduleAccesser.getMotionModule().getTransMoveSpeed().m_z * moduleAccesser.getPostureModule().getLr();
    case Var_Float_Motion_Trans_Move_Speed_Y:
        return moduleAccesser.getMotionModule().getTransMoveSpeed().m_y;
    case Var_Float_Target_Dist: {
        Vec3f dist = moduleAccesser.getPostureModule().getPos();
        dist.m_x -= work.getFloat(0x11000007);
        dist.m_y -= work.getFloat(0x11000008);
        dist.m_z = 0.0f;
        return itValueLength(dist);
    }
    case Var_Float_Target_Dist_X_Abs: {
        float posX = moduleAccesser.getPostureModule().getPos().m_x;
        double distX = fabs(work.getFloat(0x11000007) - posX);
        return distX;
    }
    case Var_Float_Target_Dist_Y_Abs: {
        float posY = moduleAccesser.getPostureModule().getPos().m_y;
        double distY = fabs(work.getFloat(0x11000008) - posY);
        return distY;
    }
    case Var_Float_Target_Dist_X: {
        soPostureModule& posture = moduleAccesser.getPostureModule();
        float posX = posture.getPos().m_x;
        float distX = work.getFloat(0x11000007) - posX;
        float lr = posture.getLr();
        return lr * distX;
    }
    case Var_Float_Target_Dist_Y: {
        float posY = moduleAccesser.getPostureModule().getPos().m_y;
        return work.getFloat(0x11000008) - posY;
    }
    case Var_Float_Target_Dist_X_Norm:
    case Var_Float_Target_Dist_Y_Norm:
    case Var_Float_Target_Dist_Z_Norm: {
        float targetY = work.getFloat(0x11000008);
        Vec3f dir(work.getFloat(0x11000007), targetY, 0.0f);
        Vec3fSub(&dir, &dir, &moduleAccesser.getPostureModule().getPos());
        dir.normalize();
        if (kind == Var_Float_Target_Dist_X_Norm) {
            return dir.m_x;
        } else if (kind == Var_Float_Target_Dist_Y_Norm) {
            return dir.m_y;
        }
        return dir.m_z;
    }
    case Var_Float_Kinetic_Energy_AI_Rot_X:
        return moduleAccesser.getKineticModule().getEnergy(5)->getRotation().m_x;
    case Var_Float_Kinetic_Energy_AI_Rot_Y:
        return moduleAccesser.getKineticModule().getEnergy(5)->getRotation().m_y;
    case Var_Float_Kinetic_Energy_AI_Rot_Z:
        return moduleAccesser.getKineticModule().getEnergy(5)->getRotation().m_z;
    case Var_Float_Damage_Log_Lr:
        return moduleAccesser.getDamageModule().getDamageLog()->m_lr;
    case Var_Float_Damage_Log_Speed_Lr:
        if (moduleAccesser.getDamageModule().getDamageLog()->m_speed.m_x < 0.0f) {
            return -1.0f;
        }
        if (moduleAccesser.getDamageModule().getDamageLog()->m_speed.m_x > 0.0f) {
            return 1.0f;
        }
        return -moduleAccesser.getDamageModule().getDamageLog()->m_lr;
    case Var_Float_Damage_Log_Reaction:
        return moduleAccesser.getDamageModule().getDamageLog()->m_reaction;
    case Var_Float_Damage_Log_Angle:
        return moduleAccesser.getDamageModule().getDamageLog()->m_angle;
    case Var_Float_Damage_Log_Frame:
        return moduleAccesser.getDamageModule().getDamageLog()->m_frame;
    case Var_Float_Damage_Log_Speed_X:
        return moduleAccesser.getDamageModule().getDamageLog()->m_speed.m_x;
    case Var_Float_Damage_Log_Speed_Y:
        return moduleAccesser.getDamageModule().getDamageLog()->m_speed.m_y;
    case Var_Float_Damage_Log_Damage_Add:
        return moduleAccesser.getDamageModule().getDamageLog()->m_damageAdd;
    case Var_Float_Kinetic_Slope_Angle:
        return dynamic_cast<itKineticModuleImpl&>(moduleAccesser.getKineticModule()).getSlopeAngle(
            const_cast<soModuleAccesser*>(&moduleAccesser), 8);
    case Var_Float_World_Scale_Pos_Z:
        // HYPOTHESIS: soWorld's third word is the world scale.
        if (g_soWorld->m_8 < 0.1f) {
            return -1.0f;
        }
        return -10.0f;
    }
    return 0.0f;
}

int itValueAccesser::getVariableIntCore(soModuleAccesser* moduleAccesser, u32 id, u32 index) {
    s32 kind = id;
    if (kind <= 20999) {
        return soValueAccesser::getVariableIntCore(moduleAccesser, id, index);
    }
    BaseItem& item = dynamic_cast<BaseItem&>(moduleAccesser->getStageObject());
    switch (kind) {
    case Var_Int_Create_Owner_Item_Kind: {
        u32 ownerId = item.m_createOwnerTaskId;
        if (ownerId != -1) {
            gfTask* task = gfTask::getTask(ownerId);
            BaseItem* owner = task ? dynamic_cast<BaseItem*>(task) : NULL;
            if (owner) {
                return owner->m_kind;
            }
            return -1;
        }
        return -1;
    }
    case Var_Int_Create_Owner_Message: {
        u32 ownerId = item.m_createOwnerTaskId;
        if (ownerId != -1) {
            gfTask* task = gfTask::getTask(ownerId);
            BaseItem* owner = task ? dynamic_cast<BaseItem*>(task) : NULL;
            if (owner) {
                return owner->getParamInt(0x1000000D);
            }
            return 0;
        }
        return 0;
    }
    case Var_Int_Child_Message: {
        int childId = moduleAccesser->getWorkManageModule().getInt(0x10000014);
        if (childId != -1) {
            gfTask* task = gfTask::getTask(childId);
            BaseItem* child = task ? dynamic_cast<BaseItem*>(task) : NULL;
            if (child) {
                return child->getParamInt(0x1000000D);
            }
            return 0;
        }
        return 0;
    }
    case Var_Int_Target_Situation_Kind: {
        u32 targetId = moduleAccesser->getWorkManageModule().getInt(0x10000013);
        if (targetId != -1) {
            gfTask* task = gfTask::getTask(targetId);
            StageObject* target = task ? dynamic_cast<StageObject*>(task) : NULL;
            if (!target) {
                return Situation_Air;
            }
            return soExternalValueAccesser::getSituationKind(target);
        }
        return Situation_Air;
    }
    case Var_Int_Item_Variation:
        return item.m_variation;
    case Var_Int_Item_Kind:
        return item.m_kind;
    case Var_Int_Damage_Log_Level:
        return moduleAccesser->getDamageModule().getDamageLog()->m_level;
    case Var_Int_Damage_Log_Height:
        return moduleAccesser->getDamageModule().getDamageLog()->m_height;
    case 21002:
        return 0;
    case Var_Int_Damage_Log_Hit_Stop_Frame:
        return moduleAccesser->getDamageModule().getDamageLog()->m_hitStopFrame;
    case Var_Int_Damage_Log_Attribute:
        return moduleAccesser->getDamageModule().getDamageLog()->m_attribute;
    case Var_Int_Damage_Log_Attacker_Task_Id:
        return moduleAccesser->getDamageModule().getDamageLog()->m_attackerTaskId;
    case Var_Int_Damage_Log_Attacker_Team_Owner_Task_Id:
        return moduleAccesser->getDamageModule().getDamageLog()->m_attackerTeamOwnerId;
    case Var_Int_Damage_Log_Attacker_Task_Category:
        return moduleAccesser->getDamageModule().getDamageLog()->m_attackerTaskCategory;
    case Var_Int_Damage_Log_Attacker_Team_No:
        return moduleAccesser->getDamageModule().getDamageLog()->m_attackerTeamNo;
    case Var_Int_Damage_Log_Is_Attack_Direct:
        return moduleAccesser->getDamageModule().getDamageLog()->m_isAttackDirect;
    case Var_Int_Link_Have_Parent_Task_Id:
        if (moduleAccesser->getLinkModule().isLink(3)) {
            StageObject* parent = moduleAccesser->getLinkModule().getParent(3);
            if (parent) {
                return parent->m_taskId;
            }
            return -1;
        }
        return -1;
    case Var_Int_Create_Owner_Task_Id:
        return item.m_createOwnerTaskId;
    case Var_Int_Link_Have_Parent_Hit_Target_High_No:
    case Var_Int_Link_Have_Parent_Hit_Target_Medium_No:
    case Var_Int_Link_Have_Parent_Hit_Target_Low_No:
        if (moduleAccesser->getLinkModule().isLink(3)) {
            StageObject* parent = moduleAccesser->getLinkModule().getParent(3);
            if (!parent) {
                return 0;
            }
            Fighter* fighter = dynamic_cast<Fighter*>(parent);
            if (!fighter) {
                return 0;
            }
            if (kind == Var_Int_Link_Have_Parent_Hit_Target_High_No) {
                return ftExternalValueAccesser::getHitTargetNo(fighter, 0);
            }
            if (kind == Var_Int_Link_Have_Parent_Hit_Target_Medium_No) {
                return ftExternalValueAccesser::getHitTargetNo(fighter, 1);
            }
            if (kind == Var_Int_Link_Have_Parent_Hit_Target_Low_No) {
                return ftExternalValueAccesser::getHitTargetNo(fighter, 2);
            }
        }
        return 0;
    }
    return 0;
}

float itValueAccesser::getConstantFloatCore(soModuleAccesser* moduleAccesser, u32 id, u32 index) {
    if ((int)id > 3999) {
        return itValueAccesser::getExtendParamAccesser(moduleAccesser)->getParamFloat(moduleAccesser, id, index);
    }
    if ((int)id <= 2999) {
        return soValueAccesser::getConstantFloatCore(moduleAccesser, id, index);
    }
    if ((int)id > 3000 && (int)id < 3017) {
        return static_cast<itResourceModuleImpl&>(moduleAccesser->getResourceModule()).unk30->unk0[(int)id - 3001];
    }
    if ((int)id > 3400 && (int)id < 3443) {
        return static_cast<itResourceModuleImpl&>(moduleAccesser->getResourceModule()).unk34->unk0[(int)id - 3401];
    }
    if ((int)id > 3500 && (int)id < 3502) {
        BaseItem* item = static_cast<BaseItem*>(moduleAccesser->m_stageObject);
        switch (id) {
        case 3501: // how much damage the item heals; the constant depends on the food
            int parameter = -1;
            if (item->getTrait() & itParam::TRAIT_MASK_RECOVER) {
                switch (item->m_kind) {
                case Item_HeartContainer:
                    if ((int)item->m_variation == 1) {
                        return 1000.0f;
                    }
                    parameter = 5600;
                    break;
                case Item_MaximTomato:
                    parameter = 5800;
                    break;
                case Item_Food:
                    parameter = item->m_variation + 7200;
                    break;
                case Item_DiddyKong_Peanut_Seed:
                    parameter = 8400;
                    break;
                case Item_Stage_Apple:
                    parameter = 7700;
                    break;
                case Item_Stage_Vegetable:
                    parameter = item->m_variation + 7900;
                    break;
                }
            }
            if (parameter >= 0) {
                return soValueAccesser::getConstantFloat(moduleAccesser, parameter, 0);
            }
            return 0.0f;
        }
    }
    return 0.0f;
}

int itValueAccesser::getConstantIntCore(soModuleAccesser* moduleAccesser, u32 id, u32 index) {
    if ((int)id > 23999) {
        return itValueAccesser::getExtendParamAccesser(moduleAccesser)->getParamInt(moduleAccesser, id, index);
    }
    if ((int)id <= 22999) {
        return soValueAccesser::getConstantIntCore(moduleAccesser, id, index);
    }
    if ((int)id > 23000 && (int)id < 23009) {
        return static_cast<itResourceModuleImpl&>(moduleAccesser->getResourceModule()).unk30->unk40[(int)id - 23001];
    }
    if ((int)id > 23399 && (int)id < 23414) {
        return static_cast<itResourceModuleImpl&>(moduleAccesser->getResourceModule()).unk34->unkA8[(int)id - 23400];
    }
    if ((int)id > 23499 && (int)id < 23507) {
        BaseItem* item = static_cast<BaseItem*>(moduleAccesser->m_stageObject);
        switch (id) {
        case Work_Param_Int_Trait:
            return item->getTrait();
        case 23500:
            switch (item->m_kind) {
            case Item_BeamSword:
                return item->getParamInt(24200);
            case Item_LipStick_Flower:
                return item->getParamInt(26350);
            default:
                return moduleAccesser->getWorkManageModule().getInt(0x10000007);
            }
        case Work_Param_Int_Have_Node_Index:
            return moduleAccesser->getWorkManageModule().getInt(0x10000007);
        case 23503: {
            soWorkManageModule& work = moduleAccesser->getWorkManageModule();
            if (item->m_kind == Item_Hammer || item->m_kind == Item_GoldenHammer) {
                return work.getInt(0x10000000);
            }
            return 0;
        }
        case 23504:
            return item->getResult();
        case 23505: {
            soWorkManageModule& work = moduleAccesser->getWorkManageModule();
            if (item->m_kind == Item_Coin) {
                return work.getInt(0x10000000);
            }
            if (item->m_kind == Item_Bill) {
                return work.getInt(0x10000000);
            }
            return 0;
        }
        case 23506:
            switch (item->m_kind) {
            case Item_Food:
                return moduleAccesser->getWorkManageModule().getInt(0x10000000);
            case Item_DiddyKong_Peanut_Seed:
                return 103;
            case Item_Stage_Vegetable:
                return 7310;
            default:
                return 101;
            }
        }
    }
    itResourceModuleImpl& resource = static_cast<itResourceModuleImpl&>(moduleAccesser->getResourceModule());
    __typeof__(resource.unk34) specialized = resource.unk34;
    __typeof__(resource.unk38) animation = resource.unk38;
    switch (id) {
    case Anim_Param_Int_Motion_Num:
        return animation->unk4;
    case Anim_Param_Int_Status_Num:
        return animation->unkC;
    case Anim_Param_Int_Model_Flag:
        return animation->unk3C;
    case 23417:
        return 0;
    case Sub_Param_Int_Rotate_Node_Index:
        return specialized->unkEC ? specialized->unkEC->m_rotateNodeIndex : 0;
    }
    return 0;
}

void* itValueAccesser::getConstantIndefiniteCore(soModuleAccesser* moduleAccesser, u32 id, u32 index) {
    if ((int)id > 43999) {
        return itValueAccesser::getExtendParamAccesser(moduleAccesser)->getParamIndefinite(moduleAccesser, id, index);
    }
    if ((int)id <= 42999) {
        return soValueAccesser::getConstantIndefiniteCore(moduleAccesser, id, index);
    }
    itResourceModuleImpl& resource = dynamic_cast<itResourceModuleImpl&>(moduleAccesser->getResourceModule());
    __typeof__(resource.unk34) specialized = resource.unk34;
    __typeof__(resource.unk38) animation = resource.unk38;
    switch (id) {
    case Common_Param_Indefinite_Effect_Anim_Cmd:
        return resource.unk30->unk60 ? *resource.unk30->unk60 : 0;
    case Anim_Param_Indefinite_Motion_Data:
        return animation->unk0;
    case Anim_Param_Indefinite_Collision_Hit_Data:
        return animation->unk30;
    case Anim_Param_Indefinite_Collision_Shield_Data:
        return animation->unk34;
    case Anim_Param_Indefinite_Ground_Shape_Data:
        return animation->unk38;
    case Anim_Param_Indefinite_Status_Data:
        return animation->unk8;
    case Anim_Param_Indefinite_Visibility_Data:
        return animation->unk10;
    case Anim_Param_Indefinite_Physics_IK_Data:
        return animation->unk14;
    case Anim_Param_Indefinite_Effect_Node_Data:
        return animation->unk18;
    case Anim_Param_Indefinite_Motion_Anim_Cmd_Game:
        return animation->unk1C;
    case Anim_Param_Indefinite_Motion_Anim_Cmd_Effect:
        return animation->unk20;
    case Anim_Param_Indefinite_Motion_Anim_Cmd_Sound:
        return animation->unk24;
    case Anim_Param_Indefinite_Status_Anim_Cmd:
        return animation->unk28;
    case Anim_Param_Indefinite_Event_Anim_Cmd:
        return animation->unk2C;
    case Sub_Param_Indefinite:
        return specialized->unkEC;
    }
    return 0;
}

itValueAccesser::~itValueAccesser() { }

// HYPOTHESIS: the static pair several units of this module carry (see so_item_manage_module_impl.cpp); its real type is unresolved.
struct SinitPair {
    s32 m_a;
    s32 m_b;
    SinitPair(s32 a, s32 b) : m_a(a), m_b(b) { }
};

static SinitPair s_pair0(0xFF, 0);
static SinitPair s_pair1(0xFF, 1);

// The instance the items read their values through (it_item.cpp).
itValueAccesser g_itValueAccesser;
