#include <gm/gm_global.h>
#include <snd/snd_system.h>
#include <st/loader/st_loader_stage_se.h>
#include <st/stage.h>
#include <types.h>

// The sound group of every melee stage kind (srStageKind; -1: none).
static int sStageGroupIds[] = {
    -1, -1, -1, 0x4D, 0x4E, 0x4F, 0x50, 0x51, // 0x00
    0x52, 0x53, -1, 0x55, 0x56, 0x4C, 0x57, -1, // 0x08
    -1, -1, -1, 0x58, 0x59, 0x5A, 0x5B, 0x5C, // 0x10
    0x5D, 0x5E, -1, -1, 0x5F, 0x60, 0x61, 0x62, // 0x18
    0x63, 0x64, 0x65, 0x66, 0x67, 0x68, -1, -1, // 0x20
    -1, -1, -1, 0x6A, 0x70, 0x6C, 0x6E, -1, // 0x28
    0x6D, 0x6F, 0x6B, 0x54, 0x73, 0x69, -1, -1, // 0x30
    0x74, 0x75, // 0x38
};

stLoaderStageSe::stLoaderStageSe() : stLoader("StLoaderStageSe") {
    m_groupHandle = -1;
    m_groupId = -1;
    m_heapLevel = 1;
}

stLoaderStageSe::~stLoaderStageSe() { }

int stLoaderStageSe::buildSoundGroup() {
    u16 stageKind = m_globalModeMelee->m_meleeInitData.m_stageKind;
    if (stageKind > 0x39) {
        return -1;
    }
    return sStageGroupIds[stageKind];
}

void stLoaderStageSe::processBegin() {
    if (!m_isRequested) {
        return;
    }
    switch (m_state) {
    case 0:
        if (m_isLockRequested == true) {
            m_state = 6;
        }
        m_groupId = buildSoundGroup();
        if ((u32)m_groupId != 0xFFFFFFFF) {
            m_state = 1;
        }
        break;
    case 1:
        m_groupHandle = g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(m_groupId), m_heapLevel, true);
        m_state = 2;
        break;
    case 2:
        if (g_sndSystem->isFinishLoad1(m_groupId)) {
            m_state = 3;
        }
        break;
    case 3:
        if (g_Stage != NULL) {
            g_Stage->m_soundGroupHandle = m_groupHandle;
        }
        if (m_isLockRequested == true || (u32)m_groupId != (u32)buildSoundGroup()) {
            m_state = 5;
        }
        break;
    case 5:
        g_sndSystem->freeGroup(m_groupHandle, m_heapLevel);
        m_groupHandle = -1;
        if (m_isLockRequested == true) {
            m_state = 6;
        } else {
            m_state = 0;
        }
        break;
    }
}

bool stLoaderStageSe::isLoad() {
    if ((u32)buildSoundGroup() == 0xFFFFFFFF) {
        return true;
    }
    return m_state == 3;
}
