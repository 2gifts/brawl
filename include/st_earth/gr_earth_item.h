#pragma once

#include <gm/gm_global.h>
#include <it/it_create.h>
#include <it/it_manager.h>
#include <it/item.h>
#include <mt/mt_vector.h>

// Drops a random item from the stage's item table (the kind is the stage kind, variation 0).
static inline void grEarthLotCreateStageItem(itManager* items, itGenId genId, Vec3f* pos) {
    ItemKind kind;
    kind.m_kind = static_cast<itKind>(g_Stage->m_stageKind);
    kind.m_variation = 0;
    items->lotCreateItem(reinterpret_cast<itGenSheetKind&>(kind), genId, pos, -1, -1, static_cast<itKind>(-1));
}
