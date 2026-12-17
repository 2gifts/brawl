#pragma once

#include <st/st_trigger.h>
#include <types.h>

class grAdventureMove4Ground;

// The trigger callbacks that start and stop one motion path of a grAdventureMove4Ground (class names from their RTTI;
// userProc and the destructors are in st_trigger_actor.cpp). Same layout as the local copies in st_trigger_actor.cpp.
// HYPOTHESIS: the inline constructor fills the ground and the path index, as grAdventureMove4Ground::startup does.
class stActTriggerMotionPathMove4Start : public stTriggerCB {
public:
    u32 unk8;
    grAdventureMove4Ground* unkC;
    u8 unk10;

    stActTriggerMotionPathMove4Start(grAdventureMove4Ground* ground, u8 index) {
        unk8 = 0;
        unkC = ground;
        unk10 = index;
    }
    virtual ~stActTriggerMotionPathMove4Start();
    virtual void userProc();
};
