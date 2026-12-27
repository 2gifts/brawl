#define ST_TRIGGER_DATA_BYTE_VIEW
#define ST_ADVENTURE2_IMPL
#include <gf/gf_task_scheduler.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <st/operator/st_operator_appearance_helper.h>
#include <st/operator/st_operator_bgm.h>
#include <st/operator/st_operator_rule_adventure.h>
#include <st/stage.h>
#include <types.h>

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
