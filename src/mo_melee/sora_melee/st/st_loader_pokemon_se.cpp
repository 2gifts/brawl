#include <snd/snd_system.h>
#include <st/loader/st_loader_stage_se.h>
#include <types.h>

stLoaderPokemonSe::stLoaderPokemonSe() : stLoader("StLoaderPokemonSe") {
    m_groupHandle = -1;
    m_groupId = -1;
    m_heapLevel = 2;
}

stLoaderPokemonSe::~stLoaderPokemonSe() { }

int stLoaderPokemonSe::buildSoundGroup() {
    return 0x77;
}

void stLoaderPokemonSe::processBegin() {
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
