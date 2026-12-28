#define SC_MELEE_FULL
#include <st/loader/st_loader_player.h>
#include <gm/gm_global_mode_melee.h>
#include <types.h>

stLoaderPlayer::stLoaderPlayer(u32 playerId) : stLoader("StLoaderPlayer"), m_playerId(playerId), m_entryId(-1), m_slotId(-1) {
    _0x54[1] = 0;
    m_56 = 0;
    m_mode = Mode_Entry;
    m_58 = 0;
    m_5d_7 = false;
    m_5d_6 = true;
    m_5d_3 = false;
    m_5d_2 = false;
}

stLoaderPlayer::~stLoaderPlayer() { }

gmPlayerInitData* stLoaderPlayer::getWatchPlayerInitData() {
    return &m_globalModeMelee->m_playersInitData[m_playerId];
}
