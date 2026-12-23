#pragma once

#include <sora_adv_stage/st_act_trigger_kind.h>
#include <st/st_trigger.h>
#include <types.h>

class grAdventureMove4Ground;

// The trigger callbacks that start and stop one motion path of a grAdventureMove4Ground (class names from their RTTI;
// userProc and the destructors are in st_trigger_actor.cpp). Same layout as the local copies in st_trigger_actor.cpp.
// HYPOTHESIS: the inline constructor fills the ground and the path index, as grAdventureMove4Ground::startup does.
// The word at 0x8 is the stActTriggerKind base: startup stores it before the vtable, as for the other adventure callbacks.
class stActTriggerMotionPathMove4Start : public stTriggerCB, public stActTriggerKind {
public:
    grAdventureMove4Ground* unkC;
    u8 unk10;

    stActTriggerMotionPathMove4Start(grAdventureMove4Ground* ground, u8 index) : stActTriggerKind(0) {
        unkC = ground;
        unk10 = index;
    }
    virtual ~stActTriggerMotionPathMove4Start();
    virtual void userProc();
};
