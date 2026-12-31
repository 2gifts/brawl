#include <ft/ft_common_data_accesser.h>
#include <ft/ft_external_value_accesser.h>
#include <so/so_external_value_accesser.h>
#include <so/capture/so_capture_module.h>
#include <gr/collision/gr_collision_status.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>

// The global position of the hip node (node 0x12D) of the fighter's model.
Vec3f ftExternalValueAccesser::getHipPos(Fighter* fighter) {
    soModuleAccesser* accesser = soExternalValueAccesser::getModuleAccesser(fighter);
    int node = accesser->getModelModule().getCorrectNodeId(0x12d);
    return accesser->getModelModule().getNodeGlobalPosition(node, false);
}

// Where the cursor of the fighter points: two scaled units above the previous position when its model is held by a
// model constraint; else a scaled unit above the top of its ground shape (the modified shape when the work flag says
// so). The cursor offset of the work is added.
Vec3f ftExternalValueAccesser::getCursorPos(Fighter* fighter) {
    soModuleAccesser* accesser = soExternalValueAccesser::getModuleAccesser(fighter);
    Vec3f pos(accesser->getPostureModule().getPos());
    if (!accesser->getWorkManageModule().isFlag(0x1200003c)) {
        float scale = accesser->getPostureModule().getScale();
        float rate = soValueAccesser::getConstantFloat(accesser, 0xc08, 0);
        scale = rate * scale;
        if (accesser->getLinkModule().isModelConstraint() == true) {
            pos = accesser->getPostureModule().getPrevRoughPos();
            pos.m_y += 2.0f * scale;
        } else if (accesser->getWorkManageModule().isFlag(0x12000038) == 1) {
            float up, down, width, unk;
            accesser->getGroundModule().calcRhombusModify(&up, &down, &width, &unk, 0);
            pos.m_y += up + scale;
        } else {
            Vec2f upPos = accesser->getGroundModule().getUpPos(0);
            pos.m_y = upPos.m_y + scale;
        }
    }
    pos.m_y += accesser->getWorkManageModule().getFloat(0x11000012);
    return pos;
}

// The collision line the ground shape of the object touches on the given side.
grCollisionLineWork* ftExternalValueAccesser::getGroundTouchLineWork(StageObject* object, int touchId) {
    soModuleAccesser* accesser = soExternalValueAccesser::getModuleAccesser(object);
    return accesser->getGroundModule().getCollStatus(0)->getTouchLineWork(static_cast<grCollStatus::TouchId>(touchId));
}

soDamageModule* ftExternalValueAccesser::getDamageModule(Fighter* fighter) {
    return &soExternalValueAccesser::getModuleAccesser(fighter)->getDamageModule();
}

soCollisionHitModule* ftExternalValueAccesser::getsoCollisionHitModule(Fighter* fighter) {
    return &soExternalValueAccesser::getModuleAccesser(fighter)->getCollisionHitModule();
}

float ftExternalValueAccesser::getWeight(Fighter* fighter) {
    return soValueAccesser::getConstantFloat(soExternalValueAccesser::getModuleAccesser(fighter), 0xbe1, 0);
}

// The sound the audience calls the fighter with: the fourth sound of the fourth sound list of the fighter.
u32 ftExternalValueAccesser::getCallFgm(Fighter* fighter) {
    soModuleAccesser* accesser = soExternalValueAccesser::getModuleAccesser(fighter);
    return accesser->getSoundModule().getSoundIdData()->soundIdLists[3].sndIDs[3];
}

int ftExternalValueAccesser::getMetroidNodeId() {
    return 0xc9;
}

// HYPOTHESIS: status kinds 0x4D and 0x4E are the two down-wait statuses.
bool ftExternalValueAccesser::isDownWait(int statusKind) {
    return static_cast<u32>(statusKind - 0x4D) <= 1;
}

// HYPOTHESIS: the status kinds of holding a smash attack.
bool ftExternalValueAccesser::isSmashHold(int statusKind) {
    if (statusKind == 0x2A || statusKind == 0x2B || statusKind == 0x2D || statusKind == 0x2E ||
        static_cast<u32>(statusKind - 0x30) <= 1) {
        return true;
    }
    return false;
}

int ftExternalValueAccesser::getNodeIdFromHitNo(u8 hitNo) {
    return hitNo + 0xcb;
}

int ftExternalValueAccesser::getNoDiscretionFinalCount() {
    return g_ftCommonDataAccesser.getParamCommon()->noDiscretionFinalCount;
}

// HYPOTHESIS: the cheer reaction (how strongly the audience reacts to the fighter) is a work float.
float ftExternalValueAccesser::getReactionCheer(Fighter* fighter) {
    return soExternalValueAccesser::getModuleAccesser(fighter)->getWorkManageModule().getFloat(0x1100000E);
}

// The audience table hangs off the common fighter data (word 0x40).
u32* ftExternalValueAccesser::getAudienceData() {
    return *reinterpret_cast<u32**>(&g_ftCommonData.dataCommon->unk40[0]);
}

// HYPOTHESIS: work flag 0x1200001F of Kirby is set while Kirby has the copy ability of King Dedede.
bool ftExternalValueAccesser::isKirbyCopyDedede(Fighter* fighter) {
    if (fighter->getFtKind() == Fighter_Kirby) {
        return soExternalValueAccesser::getModuleAccesser(fighter)->getWorkManageModule().isFlag(0x1200001F);
    }
    return false;
}

// The entry of the hit target table of the fighter's kind for the index; 0 outside the table.
int ftExternalValueAccesser::getHitTarget(Fighter* fighter, int index) {
    ftParamEtc* etc = g_ftCommonDataAccesser.getParamEtc(static_cast<ftKind>(fighter->soGetSubKind()));
    if (index < 0 || index >= etc->m_hitTargets->m_count) {
        return 0;
    }
    return etc->m_hitTargets->m_data[index];
}

// The same entry, without the check of the index.
int ftExternalValueAccesser::getHitTargetNo(Fighter* fighter, int index) {
    ftParamEtc* etc = g_ftCommonDataAccesser.getParamEtc(static_cast<ftKind>(fighter->soGetSubKind()));
    return etc->m_hitTargets->m_data[index];
}

// The capture module, which the module enumeration keeps untyped.
static inline soCaptureModule& getCaptureModule(soModuleAccesser* accesser) {
    return *static_cast<soCaptureModule*>(accesser->m_enumerationStart->m_captureModule);
}

// Whether the fighter can be captured now: not in a status whose flags forbid it, not captured already, and with
// its hit collision not off.
bool ftExternalValueAccesser::isCanCapture(Fighter* fighter) {
    int status = soExternalValueAccesser::getModuleAccesser(fighter)->getStatusModule().getStatusKind();
    ftKind kind = static_cast<ftKind>(fighter->soGetSubKind());
    if (g_ftCommonDataAccesser.getFtStatusData(kind, status)->unk0_4) {
        return false;
    }
    if (getCaptureModule(soExternalValueAccesser::getModuleAccesser(fighter)).isCapture()) {
        return false;
    }
    return soExternalValueAccesser::getModuleAccesser(fighter)->getCollisionHitModule().getTotalStatus(0) == 0;
}
