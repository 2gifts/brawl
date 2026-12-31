#pragma once
// SituationKind (so_situation_event_presenter.h includes it in place; so/link/so_link_module.h names it).

enum SituationKind {
    Situation_None = -0x1,
    Situation_Ground = 0x0,
    Situation_Cliff = 0x1,
    Situation_Air = 0x2,
    Situation_Water = 0x3,
    Situation_Restraint = 0x4,
    Situation_Outfield = 0x5,
    Situation_Ladder = 0x6,
    Situation_ODD = 0x7
};
