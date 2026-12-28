// BYTES: use the 64-bit adventure clocks, the byte-sized trigger flags and
// the stage transition call that takes the effect flag.
#define ST_ADVENTURE2_IMPL
#define ST_TRIGGER_IMPL
#define ST_STAGE_OUT_EFFECT_INIT_FLAG
#include <ad/ad_keep_manager.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_adventure.h>
#include <ef/ef_screen.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <gf/gf_application.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_rumble.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <if/if_adv_mngr.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>
#include <st/operator/st_operator_appearance_helper.h>
#include <st/operator/st_operator_bgm.h>
#include <st/operator/st_operator_rule_adventure.h>
#include <st/st_trigger.h>
#include <st/stage.h>
#include <types.h>

stOperatorRuleAdventure::stOperatorRuleAdventure()
    : unkCC(0.0f), unkD4(false), unkD5(false), unkD6(false), unkD7(false),
      unkD8(false), unkDC(150), unkE0(0), unkE4(120), unkE8(0), unkEC(0),
      unkF0(240), unkF4(-1), unkF8(NULL) {
    m_state = 0;
    unk2C_b1 = false;
}

stOperatorRuleAdventure::~stOperatorRuleAdventure() { }

extern "C" {
int fn_800DCA50(IfMngr*);
s32 fn_27_25223C(stOperatorRuleAdventure*);
int fn_27_25246C(stOperatorRuleAdventure*);
}

extern GXColor sAdventureFadeColor;

// Advance both effects on each frame, even if one of them has already finished.

static inline void updateEndProduction(stOperatorRuleAdventure* rule, bool& fading, bool& slowing) {
    if (rule->unkD5) {
        if (static_cast<u32>(rule->unkE0) == static_cast<u32>(rule->unkE4)) {
            float frames = static_cast<u32>(rule->unkDC - rule->unkE4);
            GXColor black = sAdventureFadeColor;
            rule->unkF4 = static_cast<u32>(g_efScreen->requestFill(frames, 7, 0, &black)) >> 24;
        }
        if (static_cast<u32>(rule->unkE0) > static_cast<u32>(rule->unkDC)) {
            fading = false;
        } else {
            rule->unkE0++;
            fading = true;
        }
    } else {
        fading = false;
    }

    if (rule->unkD6) {
        if (static_cast<u32>(rule->unkE8) == static_cast<u32>(rule->unkEC)) {
            g_GameGlobal->setSlowRate(4);
        }
        if (static_cast<u32>(rule->unkE8) > static_cast<u32>(rule->unkF0)) {
            g_GameGlobal->setSlowRate(1);
            slowing = false;
        } else {
            rule->unkE8++;
            slowing = true;
        }
    } else {
        slowing = false;
    }
}

void stOperatorRuleAdventure::processBegin() {
    if (m_isExit == true) {
        return;
    }
    if (m_isPause == true) {
        return;
    }
    gmAdvData* data = g_GameGlobal->m_advData;
    if (!g_gfApplication->m_pauseState) {
        unkCC -= g_GameGlobal->getGameFrameDelta();
    }
    if (unkCC < 0.0f) {
        unkCC = 0.0f;
    }
    if (g_Stage) {
        g_Stage->setFrameRuleTime(unkCC);
    }

    if (data->m_flags.m_unk1) {
        int entry = g_ftManager->getEntryId(0);
        if (g_ftManager->isValidEntryId(entry)) {
            gmPlayerResultInfo* result;
            ftOwner* owner = g_ftManager->getOwner(entry);
            result = &g_GameGlobal->m_resultInfo->m_playersResultInfo[0];
            result->m_giveDamage = owner->getLog().m_logDataAccesser.getFloat(2, 0);
            result->m_takeDamage = owner->getLog().m_logDataAccesser.getFloat(0, 0);
        }
    }
    // HYPOTHESIS: the last two entries in the character list hold the current pair.
    int first = g_ftManager->getEntryId(0);
    if (g_ftManager->isValidEntryId(first)) {
        data->m_charList.m_kinds[37] = g_ftManager->getResultFighterGmKind(first);
    }
    int second = g_ftManager->getEntryId(1);
    if (g_ftManager->isValidEntryId(second)) {
        data->m_charList.m_kinds[38] = g_ftManager->getResultFighterGmKind(second);
    }

    if (g_gfApplication->m_pauseState) {
        if (g_IfAdvMngr) {
            int state = g_IfAdvMngr->getState();
            if (state == 2) {
                data->unk605 = 5;
                unkCC = 0.0f;
                m_state = 5;
            } else if (state == 3) {
                data->unk605 = 4;
                unkCC = 0.0f;
                m_state = 5;
            } else if (state == 4) {
                data->unk605 = 6;
                unkCC = 0.0f;
                m_state = 5;
                g_gfApplication->setPause(0, 1);
                g_gfHomeMenu->setBan(0, 1);
                g_gfHomeMenu->loadResource();
                if (g_IfAdvMngr) {
                    g_IfAdvMngr->exitPauseMenu();
                }
                if (g_IfMngr) {
                    g_IfMngr->exitPauseMenu();
                }
                g_gfApplication->setPause(0, 1);
                gmAdvData* play = g_GameGlobal->m_advData;
                play->m_playStamp = OSGetTime();
                gmAdvData* total = g_GameGlobal->m_advData;
                total->m_totalStamp = OSGetTime();
                g_gfPadSystem->m_gfRumble->HSD_PadRumbleActiveAll();
                g_sndSystem->resume(true);
            }
        }
        if (g_IfMngr) {
            switch (fn_800DCA50(g_IfMngr)) {
            case 3:
                data->unk605 = 5;
                unkCC = 0.0f;
                m_state = 5;
                break;
            }
        }
    }

    bool fading;
    bool slowing;
    switch (m_state) {
    case 0:
    case 11:
        break;
    case 1:
        if (g_IfAdvMngr) {
            g_IfAdvMngr->m_center->setCenterState(10);
        }
        if (g_IfMngr) {
            IfCenter* center = static_cast<IfCenter*>(g_IfMngr->m_ifCenter);
            center->unk168 = -1;
            center->unk16C = 1;
            center->m_updateRate = 1.0f;
            center->setCenterState(1);
        }
        m_state = 2;
        unkD7 = unkD8 = false;
        break;
    case 2:
        if (g_IfAdvMngr && g_IfAdvMngr->m_center->m_state == 0) {
            m_state = 3;
        }
        if (g_IfMngr && static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 0) {
            m_state = 3;
        }
        if (g_IfMngr && static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 1 && !unkD7) {
            g_sndSystem->playSE(static_cast<SndID>(0x1FDA), -1, 0, 0, -1);
            unkD7 = true;
        }
        if (g_IfMngr && static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 3 && !unkD8) {
            g_sndSystem->playSE(static_cast<SndID>(0x1FDB), -1, 0, 0, -1);
            unkD8 = true;
        }
        break;
    case 3:
        m_state = 4;
        data->m_flags.m_unk5 = false;
        // FALL-THROUGH
    case 4:
        if (unkD4) {
            if (g_IfAdvMngr) {
                g_IfAdvMngr->unk4C = static_cast<u32>(unkCC);
            }
            if (data->m_flags.m_unk0) {
                if (data->m_mode == 2 && !g_gfApplication->m_pauseState) {
                    unkD0 += g_GameGlobal->getGameFrameDelta();
                }
                if (g_IfMngr) {
                    static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->updateTimeFast(static_cast<u32>(unkD0));
                }
            }
            if (data->m_flags.m_unk1) {
                bool advance = false;
                if (CameraController::getInstance()->m_currentControllerKind != CameraController::Adventure &&
                    CameraController::getInstance()->m_currentControllerKind != CameraController::AdventureFree) {
                    advance = true;
                } else {
                    cmAdventureController* camera =
                        static_cast<cmAdventureController*>(CameraController::getInstance()->m_adventureController);
                    if (camera && camera->unk9_mode != 3) {
                        advance = true;
                    }
                }
                if (advance && !g_gfApplication->m_pauseState) {
                    unkD0 -= g_GameGlobal->getGameFrameDelta();
                }
                if (unkD0 < 0.0f) {
                    unkD0 = 0.0f;
                }
                if (g_IfMngr) {
                    static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->updateTimeFast(static_cast<u32>(unkD0));
                }
            }
            if (g_Stage && g_Stage->unk199) {
                if (data->m_flags.m_unk0 || data->m_flags.m_unk1) {
                    data->unk61C = static_cast<u32>(unkD0);
                }
                unkD4 = false;
                break;
            }
            if (data->m_flags.m_unk1) {
                if (0.0f == unkD0) {
                    data->unk61C = 0;
                    m_state = 7;
                    break;
                }
            } else if (!data->m_flags.m_unk0 && 0.0f == unkCC) {
                m_state = 7;
                data->m_flags.m_unk5 = true;
                break;
            }
        }
        if (fn_27_25246C(this)) {
            initEndProduction(1);
            m_state = 5;
            unkCC = 120.0f;
            data->m_flags.m_unk5 = true;
            if (g_IfMngr && data->m_itemGenKind != 0x5B010100) {
                g_sndSystem->playSE(static_cast<SndID>(0x1FD9), -1, 0, 0, -1);
                static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(7);
            }
        } else if (fn_27_25223C(this)) {
            if ((data->m_itemGenKind & 0xFFFF0000) == 0x2A000000 && ((data->m_itemGenKind >> 8) & 255U) >= 40 &&
                ((data->m_itemGenKind >> 8) & 255U) < 90) {
                if (g_Stage) {
                    g_Stage->setStageOutEffectInit(1);
                }
                m_state = 10;
            } else {
                m_state = 5;
                data->m_flags.m_unk5 = true;
            }
        }
        break;
    case 5:
        static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
        m_state = 6;
        if (g_Stage) {
            g_Stage->setStageOutEffectInit(1);
        }
        break;
    case 6:
        if (0.0f == unkCC && !g_gfApplication->m_pauseState) {
            updateEndProduction(this, fading, slowing);
            if (fading || slowing) {
                break;
            }
            if (g_IfAdvMngr) {
                if (g_gfApplication->m_pauseState) {
                    g_IfAdvMngr->exitPauseMenu();
                    g_gfApplication->setPause(0, 1);
                }
                m_state = 12;
            } else {
                m_state = 12;
            }
        }
        break;
    case 7:
        static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
        m_state = 8;
        initEndProduction(3);
        if (data->m_flags.m_unk1) {
            if (g_IfMngr) {
                static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(4);
            }
        } else if (g_IfAdvMngr) {
            g_IfAdvMngr->m_center->setCenterState(4);
        }
        if (g_Stage) {
            g_Stage->setStageOutEffectInit(1);
        }
        if (!data->m_flags.m_unk1) {
            data->unk605 = 3;
        }
        break;
    case 8:
        if (data->m_flags.m_unk1) {
            if (0.0f == unkD0) {
                updateEndProduction(this, fading, slowing);
                if (fading || slowing) {
                    break;
                }
                if (g_IfMngr) {
                    if (static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 0) {
                        m_state = 12;
                    }
                } else {
                    m_state = 12;
                }
            }
        } else if (0.0f == unkCC) {
            if (g_Stage) {
                g_Stage->unk19F = true;
            }
            updateEndProduction(this, fading, slowing);
            if (!fading && !slowing) {
                if (g_IfAdvMngr) {
                    if (g_IfAdvMngr->m_center->m_state == 0) {
                        m_state = 12;
                    }
                } else {
                    m_state = 12;
                }
            }
        }
        break;
    case 9:
        static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
        m_state = 6;
        break;
    case 10:
        if (0.0f == unkCC && !g_gfApplication->m_pauseState) {
            updateEndProduction(this, fading, slowing);
            if (fading || slowing) {
                break;
            }
            // The next room uses the two decimal digits of the current room number.
            u32 previous = data->unk628 & 0xFFFFFFF0;
            u32 kind = (data->m_itemGenKind >> 8) & 255;
            data->unk628 = 0x42000000 | ((kind % 10 + (kind / 10) * 16) << 8);
            if (!((kind == 62 && previous == 0x420037A0) || (kind == 79 && previous == 0x420031B0))) {
                data->unk628++;
            }
            data->m_saveRequest = 1;
            data->m_flags.m_unk5 = true;
            m_state = 11;
        }
        break;
    }
}

GXColor sAdventureFadeColor = {0, 0, 0, 255};

bool stOperatorRuleAdventure::isEnd() {
    bool end = false;
    if (m_state == 12) {
        end = true;
    }
    gmAdvData* data = g_GameGlobal->m_advData;
    if (!end && data->m_saveRequest == 2) {
        if (g_Stage && !g_Stage->isNextStepBgmEqualNowStepBgmFromFlag()) {
            static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
        }
        end = true;
    }
    if (end) {
        gfTaskScheduler::getInstance()->setPauseCategory(gfTask::Category_None, false);
        gfTaskScheduler::getInstance()->setPauseCategory(gfTask::Category_Fighter, false);
        gfTaskScheduler::getInstance()->setPauseCategory(gfTask::Category_Enemy, false);
        gfTaskScheduler::getInstance()->setPauseCategory(gfTask::Category_Weapon, false);
    }
    return end;
}

void stOperatorRuleAdventure::startOperator() {
    gmAdvData* data = g_GameGlobal->m_advData;
    data->unk605 = 0;
    if (data->m_flags.m_unk0) {
        unkCC = 0.0f;
        unkD0 = static_cast<float>(data->unk61C);
        unkD4 = true;
    } else if (data->m_flags.m_unk1) {
        unkCC = static_cast<float>(data->unk61C);
        unkD0 = static_cast<float>(data->unk61C);
        unkD4 = true;
    } else if (data->unk61C != 0) {
        unkCC = static_cast<float>(data->unk61C);
        unkD4 = true;
    }
    if (g_IfAdvMngr) {
        g_IfAdvMngr->unk4C = static_cast<u32>(unkCC);
        // BYTES: a byte copy into the bit field preserves the original order of the HUD and flag loads.
        union TimerFlags {
            u8 byte;
            struct { u8 enabled : 1; u8 rest : 7; } bits;
        } flags;
        IfAdvMngr* hud = g_IfAdvMngr;
        u8* byte = reinterpret_cast<u8*>(hud) + 0x48;
        flags.byte = *byte;
        flags.bits.enabled = unkD4;
        *byte = flags.byte;
    }
    if (g_IfMngr) {
        static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->updateTimeFast(static_cast<u32>(unkD0));
    }
    if (g_Stage) {
        g_Stage->notifyTimmingGameStart();
    }
    if (data->m_flags.m_unk1) {
        m_state = 3;
    } else if (data->m_flags.m_unk0) {
        if (data->m_mode == 2) {
            m_state = 1;
        } else {
            m_state = 3;
        }
    } else if (!adKeepManager::getInstance()->getGlobalFlag(1002)) {
        m_state = 1;
    } else {
        m_state = 3;
    }
    adKeepManager::getInstance()->setGlobalFlag(1002, false);
}

static inline bool checkTrigger(gmAdvData* obj) {
    if (g_stTriggerMng != NULL) {
        stTrigger* node = g_stTriggerMng->getAdvTriggerFromID(1000, stTriggerData::Keep_None);
        if (node != NULL && node->m_isValid) {
            obj->unk605 = 1;
            return true;
        }
    }
    return false;
}

static inline bool setTrigger(gmAdvData* obj) {
    if (obj->unk607_20 && obj->unk607_10) {
        stTriggerData data;
        data.m_triggerId = 1000;
        data.m_flags = 1;
        data.m_keepKind = stTriggerData::Keep_None;
        g_stTriggerMng->setTriggerFlag(&data);
        obj->unk605 = 1;
        return true;
    }
    return false;
}

extern "C" s32 fn_27_25223C(stOperatorRuleAdventure* rule) {
    gmAdvData* obj = g_GameGlobal->m_advData;
    switch (obj->m_mode) {
    case 0:
    case 4:
        if (obj->m_saveRequest == 8) {
            rule->initEndProduction(0);
            rule->unkCC = 0.0f;
            return 1;
        }
        break;
    case 1:
        if (checkTrigger(obj)) {
            g_sndSystem->playSE((SndID)0x1a, -1, 0, 0, -1);
            rule->initEndProduction(2);
            rule->unkCC = 0.0f;
            return 1;
        }
        break;
    case 2:
        if (checkTrigger(obj)) {
            rule->initEndProduction(0);
            rule->unkCC = 0.0f;
            return 1;
        }
        break;
    case 3:
        if (setTrigger(obj)) {
            g_sndSystem->playSE((SndID)0x1a, -1, 0, 0, -1);
            rule->initEndProduction(2);
            rule->unkCC = 0.0f;
            return 1;
        }
        break;
    }
    return 0;
}

extern "C" int fn_27_25246C(stOperatorRuleAdventure*) {
    gmAdvData* data = g_GameGlobal->m_advData;
    // HYPOTHESIS: a negative stock count means that this stage has no stock limit.
    u8 raw = data->unk5FA;
    if ((s8)raw < 0) {
        return 0;
    }

    bool ended = false;
    if (data->m_flags.m_unk0 && data->unk606_7) {
        if ((s8)raw == 0 && (data->unk606_6 || data->unk606_5)) {
            ended = true;
        }
    } else if ((s8)raw == 0 && data->unk606_6) {
        ended = true;
    }
    if (ended) {
        data->unk605 = 3;
        return 1;
    }
    return 0;
}

void stOperatorRuleAdventure::setOpAppearanceHelper(void* helper) {
    unkF8 = helper;
}

void stOperatorRuleAdventure::initEndProduction(int kind) {
    unkE0 = 0;
    unkE8 = 0;
    switch (kind) {
    case 0:
        unkD5 = false;
        unkD6 = false;
        break;
    case 1:
        unkD5 = true;
        unkE4 = 0;
        unkDC = 60;
        unkD6 = false;
        break;
    case 2:
        unkD5 = true;
        unkE4 = 120;
        unkDC = 150;
        unkD6 = true;
        unkEC = 0;
        unkF0 = 240;
        break;
    case 3:
        unkD5 = true;
        unkE4 = 60;
        unkDC = 120;
        unkD6 = false;
        break;
    }
    if (unkF8) {
        static_cast<stOperatorAppearanceHelper*>(unkF8)->endOperator();
    }
}
