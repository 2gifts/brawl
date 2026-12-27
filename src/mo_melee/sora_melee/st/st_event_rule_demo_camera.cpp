#include <ai/ai_mgr.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_demo.h>
#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <mt/mt_prng.h>
#include <st/st_event_rule.h>
#include <types.h>

// What the coroutine hands out: the initial value, then one for every place it waits at.
#pragma explicit_zero_data on
static u32 s_yieldStart = 0;
#pragma explicit_zero_data reset
static u32 s_yield1 = 1;
static u32 s_yield2 = 1;
static u32 s_yield3 = 1;
static u32 s_yield4 = 1;
static u32 s_yield5 = 1;
static u32 s_yield6 = 1;
static u32 s_yield7 = 2; // the coroutine has ended

static inline cmDemoController* getDemoController() {
    return static_cast<cmDemoController*>(CameraController::getInstance()->m_demoController);
}

stEventRuleDemoCamera::stEventRuleDemoCamera() : stEventRule(1) {
    m_started = false;
    unk28 = s_yieldStart;
    unk2C = 0;
    m_order[0] = 1;
    m_order[1] = 2;
    m_order[2] = 3;
    m_order[3] = 4;
    for (int i = 0; i < 4; i++) {
        int j = randi(3);
        int tmp = m_order[i];
        m_order[i] = m_order[j];
        m_order[j] = tmp;
    }
}

stEventRuleDemoCamera::~stEventRuleDemoCamera() { }

void stEventRuleDemoCamera::notifyEventStartGame() {
    m_started = true;
}

// A coroutine, called every frame: once the game starts, the demo camera shows everybody, then two of the players in the
// shuffled order (the CPU player on the screen fights at rank 100, the others at 20), then everybody again.
// unk2C is the __LINE__ of the original source that it goes on at.
bool stEventRuleDemoCamera::chechEventRule() {
    int rank;
    switch (unk2C) {
    case 0:
        unk28 = s_yield1;
        unk2C = 87;
    case 87:
        while (!m_started) {
            unk28 = s_yield2;
            unk2C = 91;
            goto yield;
    case 91:;
        }
        CameraController::getInstance()->changeInput(CameraController::Demo);
        {
            u16 stageKind = g_GameGlobal->m_modeMelee->m_meleeInitData.m_stageKind;
            if (stageKind == 0x18 || stageKind == 0x25) {
                getDemoController()->m_isFrontView = 1;
            } else {
                getDemoController()->m_isFrontView = 0;
            }
        }
        getDemoController()->setTargetType(0);
        unk14 = 240;
        while (unk14 > 0) {
            for (int i = 0; i < 4; i++) {
                int entryId = g_ftManager->getEntryId(i);
                if (entryId != -1 && g_ftManager->isCpuActive(entryId) && g_aiMgr->getCpuRank(i) != 70) {
                    g_aiMgr->setCpuRank(i, 70);
                }
            }
            unk14--;
            unk28 = s_yield3;
            unk2C = 131;
            goto yield;
    case 131:;
        }
        getDemoController()->setTargetType(m_order[0]);
        unk14 = 300;
        while (unk14 > 0) {
            for (int i = 0; i < 4; i++) {
                int entryId = g_ftManager->getEntryId(i);
                if (entryId != -1 && g_ftManager->isCpuActive(entryId)) {
                    rank = (m_order[0] == i + 1) ? 100 : 20;
                    if (rank != g_aiMgr->getCpuRank(i)) {
                        g_aiMgr->setCpuRank(i, rank);
                    }
                }
            }
            unk14--;
            unk28 = s_yield4;
            unk2C = 155;
            goto yield;
    case 155:;
        }
        getDemoController()->setTargetType(m_order[1]);
        unk14 = 300;
        while (unk14 > 0) {
            for (int i = 0; i < 4; i++) {
                int entryId = g_ftManager->getEntryId(i);
                if (entryId != -1 && g_ftManager->isCpuActive(entryId)) {
                    rank = (m_order[1] == i + 1) ? 100 : 20;
                    if (rank != g_aiMgr->getCpuRank(i)) {
                        g_aiMgr->setCpuRank(i, rank);
                    }
                }
            }
            unk14--;
            unk28 = s_yield5;
            unk2C = 179;
            goto yield;
    case 179:;
        }
        getDemoController()->setTargetType(0);
        unk14 = 180;
        while (unk14 > 0) {
            for (int i = 0; i < 4; i++) {
                int entryId = g_ftManager->getEntryId(i);
                if (entryId != -1 && g_ftManager->isCpuActive(entryId) && g_aiMgr->getCpuRank(i) != 70) {
                    g_aiMgr->setCpuRank(i, 70);
                }
            }
            unk14--;
            unk28 = s_yield6;
            unk2C = 203;
            goto yield;
    case 203:;
        }
        unk28 = s_yield7;
        unk2C = 206;
    }
yield:
    return false;
}
