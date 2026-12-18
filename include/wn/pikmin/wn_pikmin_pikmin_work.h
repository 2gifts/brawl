#pragma once

#include <types.h>

// Work variable ids of the article. HYPOTHESIS: names follow how the native code uses each variable.
enum {
    Work_Int_FounderTaskId = 0x10000000,
    Work_Int_Variation = 0x10000005, // which of the five colours this Pikmin is
    Work_Int_Life = 0x10000006,
    Work_Int_AutonomyFrame = 0x10000007,
    Work_Int_BloomStage = 0x10000008,
    Work_Int_BloomFrame = 0x10000009,
    Work_Int_IsAir = 0x1000000B,
    Work_Int_AttackLogGroup = 0x1000000D,
    Work_Int_OwnerTeam = 0x1000000E,
    Work_Int_OwnerConditionCurrent = 0x1000000F,
    Work_Int_OwnerConditionFollow = 0x10000010,
    Work_Int_OwnerSlot = 0x10000011,
    Work_Float_ActiveFrame = 0x11000001,
    Work_Float_OwnerPosX = 0x11000002,
    Work_Float_OwnerPosY = 0x11000003,
    Work_Float_TargetPosX = 0x11000004,
    Work_Float_TargetPosY = 0x11000005,
    Work_Float_OwnerLrCurrent = 0x11000006,
    Work_Float_OwnerLrFollow = 0x11000007,
    Work_Flag_Autonomy = 0x12000003,
    Work_Flag_Unk4 = 0x12000004,
    Work_Flag_Chain = 0x12000005,
    Work_Flag_Reflected = 0x12000006,
};
