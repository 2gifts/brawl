#include <cm/cm_controller_ai.h>
#include <gf/gf_application.h>
#include <gf/gf_camera.h>
#include <gm/gm_global.h>
#include <st/operator/st_operator_appearance_fighter_kumite.h>
#include <st/operator/st_operator_ready_go.h>
#include <st/stage.h>
#include <types.h>

stOperatorAppearanceFighterKumite::stOperatorAppearanceFighterKumite(u8 arg) {
    unk1B6 = arg;
    unk1B8 = 0;
    unk1B5 = false;
}

stOperatorAppearanceFighterKumite::~stOperatorAppearanceFighterKumite() { }

static inline gfCamera* getCamera() {
    return &gfCameraManager::getManager()->m_cameras[0];
}

static inline gmGlobalModeMelee* getMelee() {
    return g_GameGlobal->m_modeMelee;
}

// The kumite appearance: with the fighters entered, the camera takes a shot of the middle of their start positions.
void stOperatorAppearanceFighterKumite::startAppearance() {
    m_state = 6;
    if (unk1B6 != 0) {
        unk1B8 = 2;
    }
    gmGlobalModeMelee* melee = getMelee();
    if (melee->m_meleeInitData.m_stageKind != 0x3D) {
        gfCamera* camera = getCamera();
        float minY = 999999.0f;
        float maxY = -999999.0f;
        float minX = minY;
        float maxX = maxY;
        bool found = false;
        if (camera == NULL) {
            return;
        }
        if (g_Stage != NULL) {
            unk70 = g_Stage->m_cameraParam1->m_48;
            for (int i = 0; i < 4; i++) {
                if (isEntryFighter(i)) {
                    g_Stage->getFighterStartPos(&m_startPos[i], melee->m_playersInitData[i].m_startPointIdx);
                    found = true;
                    minY = psMinInPlace(m_startPos[i].m_y, minY);
                    maxY = psMaxInPlace(m_startPos[i].m_y, maxY);
                    minX = psMinInPlace(m_startPos[i].m_x, minX);
                    maxX = psMaxInPlace(m_startPos[i].m_x, maxX);
                }
            }
        }
        if (found == true) {
            unk17C.set(minX + (maxX - minX) / 2.0f, minY + (maxY - minY) / 2.0f, 0.0f);
        } else {
            unk17C.m_x = 0.0f;
            unk17C.m_y = 0.0f;
            unk17C.m_z = 0.0f;
        }
        unk158.set(unk17C.m_x, unk17C.m_y, 0.0f);
        unk164.set(unk17C.m_x, unk17C.m_y + unk50.m_y, unk50.m_z);
        camera->m_transformFlag.m_mask = 0x43;
        camera->m_centerPos.m_x = unk164.m_x;
        camera->m_centerPos.m_y = unk164.m_y;
        camera->m_centerPos.m_z = unk164.m_z;
        camera->m_targetPos.m_x = unk158.m_x;
        camera->m_targetPos.m_y = unk158.m_y;
        camera->m_targetPos.m_z = unk158.m_z;
        u16 flags = camera->unkFA.m_mask;
        camera->m_rot.m_z = 0.0f;
        camera->unkFA.m_mask = flags | 0x42;
        camera->m_fovScale = 1.0f;
        camera->unkD0 = unk70;
        camera->calc();
    }
    u16 stageKind = getMelee()->m_meleeInitData.m_stageKind;
    if (stageKind == 5 || stageKind == 8 || stageKind == 0xE) {
        g_GameGlobal->m_stageData->m_motionRatio = 0.1f;
    }
}

void stOperatorAppearanceFighterKumite::processBegin() {
    if (m_isPause) {
        return;
    }
    if (!g_GameGlobal->isJustGameFrame()) {
        return;
    }
    if (m_state == 0) {
        return;
    }
    if (m_state == 7) {
        return;
    }
    if (unk1B5 == true) {
        return;
    }
    if (unk1B8 > 0) {
        unk1B8--;
        return;
    }
    for (int i = 0; i < 7; i++) {
        if (!isEntryFighter(i) || unk74[i]->isEmpty() == true) {
            continue;
        }
        if (!unk74[i]->isLoad()) {
            return;
        }
    }
    for (int i = 6; i >= 0; i--) {
        if (!isEntryFighter(i) || unk74[i]->isEmpty() == true || unk74[i]->isEntity()) {
            continue;
        }
        unk74[i]->entryEntity();
        if (unk1B6 != 0) {
            unk74[i]->lockEntity();
        }
    }
    g_gfApplication->unkD0.render();
    g_cmAIController->resetInternalCameraParam();
    g_GameGlobal->m_stageData->m_motionRatio = 1.0f;
    unk1B5 = true;
    if (unk90 != NULL) {
        static_cast<stOperatorReadyGo*>(unk90)->startOperator();
    }
    m_state = 7;
}

bool stOperatorAppearanceFighterKumite::isEnd() {
    return unk1B5;
}
