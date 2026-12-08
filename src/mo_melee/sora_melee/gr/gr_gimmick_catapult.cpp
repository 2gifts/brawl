#define ST_ADVENTURE2_IMPL // Stage::helperStarWarp takes the force flag
// The ykAreaData members are cleared inline by the constructor (as in gr_gimmick_area_common.cpp).
#define YK_DATA_INLINE_CTOR
#include <types.h>
#include <gr/gr_gimmick_catapult.h>
#include <gr/gr_gimmick_motion_path.h>
#include <so/event/so_gimmick_event_presenter.h>
#include <sora_adv_stage/st_adventure2.h>

extern stAdventure2* lbl_40_bss_15C;

// Placeholder translation-unit functions (names come from the module map; bodies match the target assembly).
extern "C" {

} // extern "C"

grGimmickCatapult::~grGimmickCatapult() {
}

grGimmickCatapult* grGimmickCatapult::create(short mdlIndex, const char* taskName) {
    grGimmickCatapult* ground = new (Heaps::StageInstance) grGimmickCatapult(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

void grGimmickCatapult::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_state != 0) {
        Vec3f pos;
        Vec3f rot;
        pos = m_motionPath->getPos();
        rot = m_motionPath->getRot();
        setPos(&pos);
        setRot(&rot);
    }
    m_frameCount += deltaFrame;
    grGimmick::updateCallback(0U);
}

struct grGimmickCatapultPosArgs : soGimmickCatapultEventArgs {
    inline grGimmickCatapultPosArgs() : soGimmickCatapultEventArgs(Gimmick::Catapult_Event_Pos, 0) { }
};

// The positions of the fighters on the catapult follow their nodes.
void grGimmickCatapult::presentFighterPosEvent() {
    grGimmickCatapultPosArgs args;
    nw4r::math::MTX34 mtxStorage; // MATCH-ONLY: Matrix's own constructor would run (and be called) here
    for (int i = 0; i < 2; i++) {
        if ((&m_360)[i] != -1) {
            getNodeMatrix(static_cast<Matrix*>(&mtxStorage), 0, (&m_360)[i - 2]);
            Vec3f nodePos = static_cast<Matrix*>(&mtxStorage)->getTranslation();
            args.m_pos.m_x = nodePos.m_x;
            args.m_pos.m_y = nodePos.m_y;
            if (m_catapultData->m_isFaceLeft == 0) {
                args.m_lr = 1.0f;
            }
            if (m_catapultData->m_isFaceLeft == 1) {
                args.m_lr = -1.0f;
            }
            m_yakumono->presentEventGimmick(&args, (&m_360)[i]);
        }
    }
}

void grGimmickCatapult::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    Gimmick::EventKind kind = eventInfo->m_kind;
    int sendID = eventInfo->m_sendID;
    if (kind == Gimmick::Event_Exit) {
        for (int i = 0; i < 2; i++) {
            if (sendID == (&m_360)[i]) {
                (&m_360)[i] = -1;
            }
        }
        return;
    }
    if (kind <= 0xB || kind >= 0xF) {
        return;
    }
    switch (kind) {
    case Gimmick::Catapult_Event_On: {
        if (m_state == 0) {
            m_state = 1;
        }
        int index;
        for (index = 0; index < 2; index++) {
            if ((&m_360)[index] == -1) {
                break;
            }
        }
        (&m_360)[index] = sendID;
        if (g_Stage->isAdventureStage()) {
            if (lbl_40_bss_15C != NULL && !m_catapultData->m_useNoHelperWarp && getPlayerNumber(taskId) == 0) {
                lbl_40_bss_15C->helperStarWarp(true);
            }
        }
        break;
    }
    }
}

void grGimmickCatapult::processFixPosition() {
    switch (m_state) {
    case 1:
        m_state = 2;
        m_frameCount = 0.0f;
        presentFighterPosEvent();
        startGimmickSE(0);
        break;
    case 2:
        if (m_frameCount >= m_catapultData->m_startMoveFrame) {
            m_motionPath->startMove();
            m_state = 3;
            startGimmickSE(1);
        }
        presentFighterPosEvent();
        break;
    case 3:
        if (m_motionPath->isMoveEnd()) {
            m_state = 4;
            soGimmickCatapultEventArgs_Shoot args;
            args.m_launchSpeed = m_catapultData->m_motionPathData.m_motionRatio;
            args.m_vector = m_catapultData->m_vector;
            m_yakumono->presentEventGimmick(&args, -1);
            disableArea();
            m_motionPath->stopStartSE();
            stopGimmickSE(1);
        } else {
            presentFighterPosEvent();
        }
        break;
    case 4:
        m_state = 5;
        m_360 = -1;
        m_364 = -1;
        startGimmickSE(3);
        break;
    case 5:
        if (m_motionPath->m_state == 0) {
            m_state = 0;
            enableArea();
        }
        break;
    }
}
