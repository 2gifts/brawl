// BYTES: the play time counters of the adventure data are 64-bit values; the shared header shows them as such only under this
// switch.
#define AD_AUTOSAVE_IMPL
#include <types.h>
#include <ad/ad_autosave.h>
#include <gf/gf_sys_recorder2.h>
#include <gm/gm_global.h>
#include <revolution/OS/OSTime.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
adAutoSave* lbl_805A0468[2] __attribute__((aligned(4))) = { 0 };

adAutoSave::~adAutoSave() {
    lbl_805A0468[0] = 0;
}

static inline gmAdvData* getAdvData() { return g_GameGlobal->m_advData; }

// HYPOTHESIS: the adventure play time: counts the time since the two stamps in whole frames (60 per second), clamps the tick
// counters, and mirrors the frame counts into the save record.
static inline void updatePlayTime() {
    gmAdvData* timeData = g_GameGlobal->m_advData;
    if (!timeData->m_flags.m_unk1 && !timeData->m_flags.m_unk0) {
        s64 playTicks;
        s64 totalTicks;
        s64 playElapsed;
        s64 totalElapsed;
        gmAdvData* advData;
        playTicks = timeData->m_playTicks;
        totalTicks = timeData->m_totalTicks;
        s64 now = OSGetTime();
        advData = getAdvData();
        playElapsed = now - advData->m_playStamp;
        totalElapsed = now - advData->m_totalStamp;
        playElapsed -= playElapsed % (OS_TIME_SPEED / 60);
        totalElapsed -= totalElapsed % (OS_TIME_SPEED / 60);
        if (!advData->m_flags.m_unk3) {
            totalElapsed = 0;
        }
        totalElapsed += playElapsed;
        playTicks += playElapsed;
        totalTicks += totalElapsed;
        s64 limit = (s64)OS_TIME_SPEED * 3599999;
        if (playTicks > limit) {
            playTicks = limit;
        }
        if (totalTicks > limit) {
            totalTicks = limit;
        }
        advData->m_playTicks = playTicks;
        g_GameGlobal->m_advData->m_totalTicks = totalTicks;
        g_GameGlobal->m_advData->m_playFrames += playElapsed / (OS_TIME_SPEED / 60);
        g_GameGlobal->m_advData->m_playFramesTotal += totalElapsed / (OS_TIME_SPEED / 60);
        if (g_GameGlobal->m_advData->m_playFrames > 2159996400U) {
            g_GameGlobal->m_advData->m_playFrames = 2159996400U;
        }
        if (g_GameGlobal->m_advData->m_playFramesTotal > 2159996400U) {
            g_GameGlobal->m_advData->m_playFramesTotal = 2159996400U;
        }
        gmAdvData* stamps = g_GameGlobal->m_advData;
        stamps->m_playStamp = OSGetTime();
        stamps = g_GameGlobal->m_advData;
        stamps->m_totalStamp = OSGetTime();
    }
}

void adAutoSave::init() {
    unk40 = 0;
    unk44 = 0;
    updatePlayTime();
    g_GameGlobal->m_record->m_advTimeCount = g_GameGlobal->m_advData->m_playFrames;
    g_GameGlobal->m_record->m_advTimeTotal = g_GameGlobal->m_advData->m_playFramesTotal;
}

void adAutoSave::processDefault() {
    switch (unk40) {
    case 0: {
        if (!gfSysRecorder2::isEnable(0)) {
            unk40 = 6;
            break;
        }
        unk4C = gfSysRecorder2::createInstance(Heaps::Tmp);
        if (!unk4C) {
            unk40 = 6;
            break;
        }
        void* buffer = unk4C->getBuffer(0);
        if (!buffer) {
            unk40 = 6;
            break;
        }
        g_GameGlobal->getSaveData(buffer);
        if (!unk4C->saveSystem()) {
            unk40 = 6;
            break;
        }
        unk40 = 1;
        unk44 = 0;
        break;
    }
    case 1:
        ++unk44;
        if (!unk4C->m_busy) {
            unk40 = 2;
        }
        break;
    case 2:
        if (!unk4C->m_result) {
            if (unk48) {
                unk40 = 6;
            } else {
                unk40 = 3;
            }
        } else {
            unk40 = 6;
        }
        break;
    case 3: {
        if (!gfSysRecorder2::isEnable(1)) {
            unk40 = 6;
            break;
        }
        void* buffer = unk4C->getBuffer(1);
        if (!buffer) {
            unk40 = 6;
            break;
        }
        g_GameGlobal->getAdventureSaveData(buffer);
        if (!unk4C->saveAdventure(0)) {
            unk40 = 6;
            break;
        }
        unk40 = 4;
        unk44 = 0;
        break;
    }
    case 4:
        ++unk44;
        if (!unk4C->m_busy) {
            unk40 = 5;
        }
        break;
    case 5:
        unk40 = 6;
        break;
    case 6:
        if (unk4C) {
            gfSysRecorder2::dropInstance();
            unk4C = 0;
        }
        exit();
        lbl_805A0468[0] = 0;
        break;
    }
}

bool adAutoSave::isAlive() {
    return lbl_805A0468[0] != NULL;
}

adAutoSave* adAutoSave::create(bool p1) {
    if (lbl_805A0468[0] != NULL) {
        return NULL;
    }
    lbl_805A0468[0] = new (Heaps::Tmp) adAutoSave();
    lbl_805A0468[0]->init();
    lbl_805A0468[0]->unk48 = p1;
    return lbl_805A0468[0];
}
