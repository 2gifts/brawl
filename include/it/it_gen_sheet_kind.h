#pragma once

// itGenSheetKind on its own (it/it_gen_archive.h includes it in place): wn_em_simple.cpp defines its two sheet records
// before the engine classes, whose function-local statics follow them in .bss.
#include <gm/gm_lib.h>

struct itGenSheetKind {
    Stages::srStageKind m_stageKind;
    int m_levelId;

    // MATCH-ONLY: the native two-record initialization calls this constructor.
    // IT_GEN_SHEET_KIND_INLINE_CTOR (opt-in): a unit that builds the sheet inline (gr_adventure_new_item_box).
#ifndef IT_GEN_SHEET_KIND_INLINE_CTOR
#pragma push
#pragma dont_inline on
#endif
    itGenSheetKind(Stages::srStageKind stageKind, int levelId) :
        m_stageKind(stageKind), m_levelId(levelId) { }
#ifndef IT_GEN_SHEET_KIND_INLINE_CTOR
#pragma pop
#endif
};
