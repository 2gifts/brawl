#pragma once

#include <types.h>

class gmGlobalModeMelee;

void stGetLocalControllerMask(int* firstPad, u32* mask);

// HYPOTHESIS: from the map names: whether a controller of the mask has just pressed the button of the action.
bool stGetPadTriggerRetry(u32 mask);
bool stGetPadTriggerReturn(u32 mask);
bool stGetPadTriggerReplaySave(u32 mask);

void stSetBottonConfig(gmGlobalModeMelee* melee);
