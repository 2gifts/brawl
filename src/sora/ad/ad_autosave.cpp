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

// HYPOTHESIS: the adventure play time: counts the time since the two stamps in whole frames (60 per second), clamps the tick
// counters, and mirrors the frame counts into the save record.
// TODO(wave10): 82%, the original keeps the 64-bit tick values in r28-r31 and updates them in place.
static inline void adSplitTicks(gmAdvData* data, s64 t) {
    data->m_totalTicksLo = (u32)t;
    data->m_totalTicksHi = t >> 32;
}

void adAutoSave::init() {
    unk40 = 0;
    unk44 = 0;
    gmAdvData* adv = g_GameGlobal->m_advData;
    if (!adv->m_flags.m_unk1 && !adv->m_flags.m_unk0) {
        s64 playTicks = ((s64)adv->m_playTicksHi << 32) | adv->m_playTicksLo;
        s64 totalTicks = ((s64)adv->m_totalTicksHi << 32) | adv->m_totalTicksLo;
        s64 now = OSGetTime();
        u32 ticksPerSecond = OS_TIME_SPEED;
        u32 frameTicks = ticksPerSecond / 60;
        GameGlobal* game = g_GameGlobal;
        gmAdvData* advData = game->m_advData;
        s64 playElapsed = (((s64)advData->m_playStampHi << 32) | advData->m_playStampLo);
        s64 totalElapsed = (((s64)advData->m_totalStampHi << 32) | advData->m_totalStampLo);
        playElapsed = now - playElapsed;
        totalElapsed = now - totalElapsed;
        playElapsed -= playElapsed % frameTicks;
        totalElapsed -= totalElapsed % frameTicks;
        if (!advData->m_flags.m_unk3) {
            totalElapsed = 0;
        }
        totalElapsed += playElapsed;
        playTicks += playElapsed;
        totalTicks += totalElapsed;
        s64 limit = (s64)ticksPerSecond * 3599999;
        if (playTicks > limit) {
            playTicks = limit;
        }
        if (totalTicks > limit) {
            totalTicks = limit;
        }
        advData->m_playTicksLo = (u32)playTicks;
        advData->m_playTicksHi = playTicks >> 32;
        adSplitTicks(game->m_advData, totalTicks);
        game->m_advData->m_playFrames += playElapsed / frameTicks;
        g_GameGlobal->m_advData->m_playFramesTotal += totalElapsed / (OS_TIME_SPEED / 60);
        if (g_GameGlobal->m_advData->m_playFrames > 2159996400U) {
            g_GameGlobal->m_advData->m_playFrames = 2159996400U;
        }
        if (g_GameGlobal->m_advData->m_playFramesTotal > 2159996400U) {
            g_GameGlobal->m_advData->m_playFramesTotal = 2159996400U;
        }
        gmAdvData* stamps = g_GameGlobal->m_advData;
        s64 stamp = OSGetTime();
        stamps->m_playStampLo = (u32)stamp;
        stamps->m_playStampHi = stamp >> 32;
        stamps = g_GameGlobal->m_advData;
        stamp = OSGetTime();
        stamps->m_totalStampLo = (u32)stamp;
        stamps->m_totalStampHi = stamp >> 32;
    }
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
