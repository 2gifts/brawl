#pragma once

// itGenSheetKind on its own (it/it_gen_archive.h includes it in place): wn_em_simple.cpp defines its two sheet records
// before the engine classes, whose function-local statics follow them in .bss.
#include <gm/gm_lib.h>

struct itGenSheetKind {
    Stages::srStageKind m_stageKind;
    int m_levelId;

    itGenSheetKind(Stages::srStageKind stageKind, int levelId) :
        m_stageKind(stageKind), m_levelId(levelId) { }
};
