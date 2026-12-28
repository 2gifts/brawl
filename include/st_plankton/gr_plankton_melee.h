#pragma once

#include <gm/gm_global.h>

// The settings of the match that is played.
static inline gmMeleeInitData* planktonMeleeInitData() {
    return &g_GameGlobal->m_modeMelee->m_meleeInitData;
}
