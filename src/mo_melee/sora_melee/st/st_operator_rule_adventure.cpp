#define ST_TRIGGER_DATA_BYTE_VIEW
#define ST_STAGE_OUT_EFFECT_INIT_FLAG
#define ST_ADVENTURE2_IMPL
#include <if/if_mngr.h>
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <st/operator/st_operator_appearance_helper.h>
#include <st/operator/st_operator_bgm.h>
#include <st/operator/st_operator_rule_adventure.h>
#include <st/stage.h>
#include <types.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <gf/gf_application.h>
#include <gf/gf_homemenu.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_rumble.h>
#include <gm/gm_result_info.h>
#include <if/if_adv_mngr.h>
#include <revolution/OS/OSTime.h>
#include <snd/snd_system.h>
#include <cm/cm_camera_controller.h>
#include <cm/cm_controller_adventure.h>
#include <ef/ef_screen.h>

stOperatorRuleAdventure::stOperatorRuleAdventure()
    : unkCC(0.0f), unkD4(false), unkD5(false), unkD6(false), unkD7(false),
      unkD8(false), unkDC(150), unkE0(0), unkE4(120), unkE8(0), unkEC(0),
      unkF0(240), unkF4(-1), unkF8(NULL) {
    m_state = 0;
    unk2C_b1 = false;
}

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

stOperatorRuleAdventure::~stOperatorRuleAdventure() { }

void stOperatorRuleAdventure::setOpAppearanceHelper(void* helper) {
    unkF8 = helper;
}

extern GXColor lbl_27_data_4FA40;

void stOperatorRuleAdventure::processBegin() {
    if (m_isExit == true) return;
    if (m_isPause == true) return;
    gmAdvData* data = g_GameGlobal->m_advData;
    if (!g_gfApplication->m_pauseState) unkCC -= g_GameGlobal->getGameFrameDelta();
    if (unkCC < 0.0f) unkCC = 0.0f;
    if (g_Stage) g_Stage->setFrameRuleTime(unkCC);
    if (data->m_flags.m_unk1) {
        int id = g_ftManager->getEntryId(0);
        if (g_ftManager->isValidEntryId(id)) {
            ftOwner* owner = g_ftManager->getOwner(id);
            gmPlayerResultInfo* result = g_GameGlobal->m_resultInfo->m_playersResultInfo;
            result->m_giveDamage = owner->getLog().m_logDataAccesser.getFloat(2, 0);
            result->m_takeDamage = owner->getLog().m_logDataAccesser.getFloat(0, 0);
        }
    }
    int id = g_ftManager->getEntryId(0);
    if (g_ftManager->isValidEntryId(id)) data->unk2B9[0x25] = g_ftManager->getResultFighterGmKind(id);
    id = g_ftManager->getEntryId(1);
    if (g_ftManager->isValidEntryId(id)) data->unk2B9[0x26] = g_ftManager->getResultFighterGmKind(id);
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
                if (g_IfAdvMngr) g_IfAdvMngr->exitPauseMenu();
                if (g_IfMngr) g_IfMngr->exitPauseMenu();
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
            switch (g_IfMngr->fn_800DCA50()) {
            case 3:
                data->unk605 = 5;
                unkCC = 0.0f;
                m_state = 5;
                break;
            }
        }
    }
    switch (m_state) {
    case 1:
        if (g_IfAdvMngr) g_IfAdvMngr->m_center->setCenterState(10);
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
        if (g_IfAdvMngr && !g_IfAdvMngr->m_center->m_state) m_state = 3;
        if (g_IfMngr && !static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state) m_state = 3;
        if (g_IfMngr && static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 1 && !unkD7) {
            g_sndSystem->playSE(SndID(0x1FDA), -1, 0, 0, -1);
            unkD7 = true;
        }
        if (g_IfMngr && static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state == 3 && !unkD8) {
            g_sndSystem->playSE(SndID(0x1FDB), -1, 0, 0, -1);
            unkD8 = true;
        }
        break;
    case 3:
        m_state = 4;
        data->m_flags.m_unk5 = false;
        // fall through
    case 4:
        if (unkD4) {
            if (g_IfAdvMngr) g_IfAdvMngr->unk4C = u32(unkCC);
            if (data->m_flags.m_unk0) {
                if (data->m_mode == 2 && !g_gfApplication->m_pauseState) unkD0 += g_GameGlobal->getGameFrameDelta();
                if (g_IfMngr) static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->updateTimeFast(unkD0);
            }
            if (data->m_flags.m_unk1) {
                bool count = false;
                if (CameraController::getInstance()->m_currentControllerKind != CameraController::Adventure &&
                    CameraController::getInstance()->m_currentControllerKind != CameraController::AdventureFree) {
                    count = true;
                } else {
                    cmAdventureController* controller =
                        static_cast<cmAdventureController*>(CameraController::getInstance()->m_adventureController);
                    if (controller && controller->unk9_mode != 3) count = true;
                }
                if (count && !g_gfApplication->m_pauseState) unkD0 -= g_GameGlobal->getGameFrameDelta();
                if (unkD0 < 0.0f) unkD0 = 0.0f;
                if (g_IfMngr) static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->updateTimeFast(unkD0);
            }
            if (g_Stage && g_Stage->unk199) {
                if (data->m_flags.m_unk0 || data->m_flags.m_unk1) data->unk61C = unkD0;
                unkD4 = false;
                return;
            }
            if (data->m_flags.m_unk1) {
                if (unkD0 == 0.0f) {
                    data->unk61C = 0;
                    m_state = 7;
                    return;
                }
            } else if (!data->m_flags.m_unk0 && unkCC == 0.0f) {
                m_state = 7;
                data->m_flags.m_unk5 = true;
                return;
            }
        }
        if (isStockEmpty()) {
            initEndProduction(1);
            m_state = 5;
            unkCC = 120.0f;
            data->m_flags.m_unk5 = true;
            if (g_IfMngr && data->m_itemGenKind != 0x5B010100) {
                g_sndSystem->playSE(SndID(0x1FD9), -1, 0, 0, -1);
                static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(7);
            }
        } else if (isFinishGameMode()) {
            u32 kind = data->m_itemGenKind;
            if ((kind & 0xffff0000) == 0x2A000000) {
                u8 group = kind >> 8;
                if (group >= 40 && group < 90) {
                    if (g_Stage) g_Stage->setStageOutEffectInit(1);
                    m_state = 10;
                    return;
                }
            }
            m_state = 5;
            data->m_flags.m_unk5 = true;
        }
        break;
    case 5:
        static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
        m_state = 6;
        if (g_Stage) g_Stage->setStageOutEffectInit(1);
        break;
    case 6:
        if (unkCC == 0.0f && !g_gfApplication->m_pauseState) {
            bool fade;
            if (unkD5) {
                if (u32(unkE0) == u32(unkE4)) {
                    float duration = u32(unkDC - unkE4);
                    GXColor color = lbl_27_data_4FA40;
                    unkF4 = u32(g_efScreen->requestFill(duration, 7, 0, &color)) >> 24;
                }
                if (u32(unkE0) > u32(unkDC)) {
                    fade = false;
                } else {
                    unkE0++;
                    fade = true;
                }
            } else {
                fade = false;
            }
            bool slow;
            if (unkD6) {
                if (u32(unkE8) == u32(unkEC)) g_GameGlobal->setSlowRate(4);
                if (u32(unkE8) > u32(unkF0)) {
                    g_GameGlobal->setSlowRate(1);
                    slow = false;
                } else {
                    unkE8++;
                    slow = true;
                }
            } else {
                slow = false;
            }
            if (!fade && !slow) {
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
        }
        break;
    case 7:
        static_cast<stOperatorBgm*>(m_operatorBgm)->requestStop();
        m_state = 8;
        initEndProduction(3);
        if (data->m_flags.m_unk1) {
            if (g_IfMngr) static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->setCenterState(4);
        } else if (g_IfAdvMngr) g_IfAdvMngr->m_center->setCenterState(4);
        if (g_Stage) g_Stage->setStageOutEffectInit(1);
        if (!data->m_flags.m_unk1) data->unk605 = 3;
        break;
    case 8:
        if (data->m_flags.m_unk1) {
            if (unkD0 == 0.0f) {
                bool fade;
                if (unkD5) {
                    if (u32(unkE0) == u32(unkE4)) {
                        float duration = u32(unkDC - unkE4);
                        GXColor color = lbl_27_data_4FA40;
                        unkF4 = u32(g_efScreen->requestFill(duration, 7, 0, &color)) >> 24;
                    }
                    if (u32(unkE0) > u32(unkDC)) {
                        fade = false;
                    } else {
                        unkE0++;
                        fade = true;
                    }
                } else {
                    fade = false;
                }
                bool slow;
                if (unkD6) {
                    if (u32(unkE8) == u32(unkEC)) g_GameGlobal->setSlowRate(4);
                    if (u32(unkE8) > u32(unkF0)) {
                        g_GameGlobal->setSlowRate(1);
                        slow = false;
                    } else {
                        unkE8++;
                        slow = true;
                    }
                } else {
                    slow = false;
                }
                if (!fade && !slow) {
                    if (g_IfMngr) {
                        if (!static_cast<IfCenter*>(g_IfMngr->m_ifCenter)->m_state) m_state = 12;
                    } else {
                        m_state = 12;
                    }
                }
            }
        } else if (unkCC == 0.0f) {
            if (g_Stage) g_Stage->unk19F = true;
            bool fade;
            if (unkD5) {
                if (u32(unkE0) == u32(unkE4)) {
                    float duration = u32(unkDC - unkE4);
                    GXColor color = lbl_27_data_4FA40;
                    unkF4 = u32(g_efScreen->requestFill(duration, 7, 0, &color)) >> 24;
                }
                if (u32(unkE0) > u32(unkDC)) {
                    fade = false;
                } else {
                    unkE0++;
                    fade = true;
                }
            } else {
                fade = false;
            }
            bool slow;
            if (unkD6) {
                if (u32(unkE8) == u32(unkEC)) g_GameGlobal->setSlowRate(4);
                if (u32(unkE8) > u32(unkF0)) {
                    g_GameGlobal->setSlowRate(1);
                    slow = false;
                } else {
                    unkE8++;
                    slow = true;
                }
            } else {
                slow = false;
            }
            if (!fade && !slow) {
                if (g_IfAdvMngr) {
                    if (!g_IfAdvMngr->m_center->m_state) m_state = 12;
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
        if (unkCC == 0.0f && !g_gfApplication->m_pauseState) {
            bool fade;
            if (unkD5) {
                if (u32(unkE0) == u32(unkE4)) {
                    float duration = u32(unkDC - unkE4);
                    GXColor color = lbl_27_data_4FA40;
                    unkF4 = u32(g_efScreen->requestFill(duration, 7, 0, &color)) >> 24;
                }
                if (u32(unkE0) > u32(unkDC)) {
                    fade = false;
                } else {
                    unkE0++;
                    fade = true;
                }
            } else {
                fade = false;
            }
            bool slow;
            if (unkD6) {
                if (u32(unkE8) == u32(unkEC)) g_GameGlobal->setSlowRate(4);
                if (u32(unkE8) > u32(unkF0)) {
                    g_GameGlobal->setSlowRate(1);
                    slow = false;
                } else {
                    unkE8++;
                    slow = true;
                }
            } else {
                slow = false;
            }
            if (!fade && !slow) {
                // Pack the decimal digits of the group into the jump ID.
                u32 prev = data->unk628 & ~15;
                u8 group = u8(data->m_itemGenKind >> 8);
                u32 next = 0x42000000 | ((group % 10u + (group / 10u) * 16) << 8);
                data->unk628 = next;
                if ((group != 62 || prev != 0x420037A0) &&
                    (group != 79 || prev != 0x420031B0)) {
                    data->unk628++;
                }
                data->m_saveRequest = 1;
                data->m_flags.m_unk5 = true;
                m_state = 11;
            }
        }
        break;
    case 11:
        break;
    }
}

#include <st/st_trigger.h>
#include <snd/snd_system.h>
// TODO: clean up, give variables real names
namespace jj_25203C {
typedef unsigned char u8;
typedef unsigned long u32;

struct State {
    char pad0[0x40];
    u8 mode;
    char pad41[0x8B];
    float current;
    float limit;
    bool enabled;
};
struct Flags { u8 a : 1; u8 b : 1; u8 rest : 6; };
struct Game {
    char pad0[0x604];
    u8 mode;
    u8 reset;
    char pad606[0x16];
    u32 count;
    char pad620[0x4304];
    Flags flags;
};
struct Global { char pad0[0x30]; Game* game; };
struct Adv {
    char pad0[0x48];
    u8 enabled;
    char pad49[3];
    u32 count;
};
struct Interface { char pad0[0x44]; IfCenter* timer; };
struct Stage_base { char pad[0x3c]; };
class Stage : public Stage_base {
public:
    virtual void processDefault();
    virtual void processBegin();
    virtual void processAnim();
    virtual void processUpdate();
    virtual void processPreMapCorrection();
    virtual void processMapCorrection();
    virtual void processFixPosition();
    virtual void processPreCollision();
    virtual void processCollision();
    virtual void processCatch();
    virtual void processHit();
    virtual void processCamera();
    virtual void processFixCamera();
    virtual void processEffect();
    virtual void processGameProc();
    virtual void processEnd();
    virtual void renderPre();
    virtual void renderOpa();
    virtual void renderXlu();
    virtual void processDebug();
    virtual void renderDebug();
    virtual void init();
    virtual ~Stage();
    virtual void createObj();
    virtual void createObjPokeTrainer();
    virtual void getPokeTrainerPointNum();
    virtual void getPokeTrainerPointData();
    virtual void getPokeTrainerPositionZ();
    virtual void getPokeTrainerDrawLayer();
    virtual void isAdventureStage();
    virtual void getItemPac();
    virtual void getItemGenPac();
    virtual void getItemPacEnemyFigure();
    virtual void getEnemyPac();
    virtual void getAdvRadarData();
    virtual void initializeStage();
    virtual void closeStage();
    virtual void renderDebugPositions();
    virtual void loading();
    virtual void process();
    virtual void updateStagePositions();
    virtual void debugCollision();
    virtual void getAIRange();
    virtual void getDefaultLightSetIndex();
    virtual void getZoneLightSetIndex();
    virtual void getScrollDir();
    virtual void clearCameraParam();
    virtual void initCameraParam();
    virtual void startLoadLocalData();
    virtual void isLoadLocalData();
    virtual void entryLocalData();
    virtual void removeLocalData();
    virtual void appearanceFighterLocal();
    virtual void getFighterStartPos();
    virtual void getFighterReStartPos();
    virtual void isReStartSamePoint();
    virtual void getPokeTrainerStartPos();
    virtual void getItemPosCount();
    virtual void getItemPos();
    virtual void getRandItemPos();
    virtual void getKirifudaPos();
    virtual void getKirifudaAngle();
    virtual void getKirifudaScale();
    virtual void getKirifudaModelType();
    virtual void getPokeTrainerPosCount();
    virtual void getPokeTrainerPos();
    virtual void getFighterDeadEffectSizeRate();
    virtual void getEnemyDeadEffectSizeRate();
    virtual void getEnableZ();
    virtual void getBgmID();
    virtual void getBgmID_2();
    virtual void getNowStepBgmID();
    virtual void getBgmOptionID();
    virtual void isBgmChange();
    virtual void getBgmChangeID();
    virtual void setBgmChange();
    virtual void getBgmVolume();
    virtual void getBgmPlayOffsetFrame();
    virtual void isNextStepBgmEqualNowStepBgmFromFlag();
    virtual void setFrameRuleTime();
    virtual void getFrameRuleTime();
    virtual void notifyTimmingGameStart();
};
extern "C" {
extern Global* g_GameGlobal;
extern Adv* g_IfAdvMngr;
extern Interface* g_IfMngr;
extern Stage* g_Stage;
extern float lbl_27_rodata_40C8;
void* getInstance__13adKeepManagerFv();
int getGlobalFlag__13adKeepManagerFUl(void*, int);
void setGlobalFlag__13adKeepManagerFUlb(void*, int, int);
}
union AdvFlag {
    u8 byte;
    struct { u8 enabled : 1; u8 rest : 7; } bits;
};
extern "C" void fn_27_25203C(State* self) {
    Game* game = g_GameGlobal->game;
    game->reset = 0;
    if (game->flags.a) {
        self->current = lbl_27_rodata_40C8;
        self->limit = (float)(unsigned int)game->count;
        self->enabled = 1;
    } else if (game->flags.b) {
        self->current = (float)game->count;
        self->limit = (float)game->count;
        self->enabled = 1;
    } else if (game->count != 0) {
        self->current = (float)game->count;
        self->enabled = 1;
    }
    if (g_IfAdvMngr) {
        g_IfAdvMngr->count = (u32)self->current;
        Adv* adv = g_IfAdvMngr;
        AdvFlag flag;
        flag.byte = adv->enabled;
        flag.bits.enabled = self->enabled;
        adv->enabled = flag.byte;
    }
    if (g_IfMngr) {
        g_IfMngr->timer->updateTimeFast(static_cast<u32>(self->limit));
    }
    if (g_Stage) {
        g_Stage->notifyTimmingGameStart();
    }
    if (game->flags.b) {
        self->mode = 3;
    } else if (game->flags.a) {
        if (game->mode == 2) self->mode = 1;
        else self->mode = 3;
    } else {
        if (getGlobalFlag__13adKeepManagerFUl(getInstance__13adKeepManagerFv(), 1002) == 0) self->mode = 1;
        else self->mode = 3;
    }
    setGlobalFlag__13adKeepManagerFUlb(getInstance__13adKeepManagerFv(), 1002, 0);
}
}

namespace jj_25223C {
inline bool checkTrigger(gmAdvData* data) {
    if (g_stTriggerMng) {
        stTrigger* trigger = g_stTriggerMng->getAdvTriggerFromID(1000, 0);
        if (trigger && *trigger->getIsValidPtr()) {
            data->unk605 = 1;
            return true;
        }
    }
    return false;
}

inline bool setTrigger(gmAdvData* data) {
    if (data->unk607_20 && data->unk607_10) {
        stTriggerData trigger;
        trigger.m_triggerId = 1000;
        trigger.m_flags = 1;
        trigger.m_keepKind = stTriggerData::Keep_None;
        g_stTriggerMng->setTriggerFlag(&trigger);
        data->unk605 = 1;
        return true;
    }
    return false;
}
}

bool stOperatorRuleAdventure::isFinishGameMode() {
    gmAdvData* obj = g_GameGlobal->m_advData;
    switch (obj->m_mode) {
    case 0:
    case 4:
        if (obj->m_saveRequest == 8) {
            initEndProduction(0);
            unkCC = 0.0f;
            return true;
        }
        break;
    case 1:
        if (jj_25223C::checkTrigger(obj)) {
            g_sndSystem->playSE(SndID(0x1A), -1, 0, 0, -1);
            initEndProduction(2);
            unkCC = 0.0f;
            return true;
        }
        break;
    case 2:
        if (jj_25223C::checkTrigger(obj)) {
            initEndProduction(0);
            unkCC = 0.0f;
            return true;
        }
        break;
    case 3:
        if (jj_25223C::setTrigger(obj)) {
            g_sndSystem->playSE(SndID(0x1A), -1, 0, 0, -1);
            initEndProduction(2);
            unkCC = 0.0f;
            return true;
        }
        break;
    }
    return false;
}
bool stOperatorRuleAdventure::isStockEmpty() {
    gmAdvData* data = g_GameGlobal->m_advData;
    u8 stock = data->unk5FA;
    if (s8(stock) < 0)
        return false;

    bool empty = false;
    if (data->m_flags.m_unk0 && data->unk606_7) {
        if (s8(stock) == 0 && (data->unk606_6 || data->unk606_5))
            empty = true;
    } else if (s8(stock) == 0 && data->unk606_6) {
        empty = true;
    }
    if (empty) {
        data->unk605 = 3;
        return true;
    }
    return false;
}
