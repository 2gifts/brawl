// Local BrawlHeaders shadow: expose the fighter collision-hit accessor.
#pragma once

#include <StaticAssert.h>
#include <ft/fighter.h>
#include <types.h>

class soDamageModule;
class grCollisionLineWork;

namespace ftExternalValueAccesser {
    // HYPOTHESIS: audience parameters are returned as a table of words.
    u32* getAudienceData();
    soCollisionHitModule* getsoCollisionHitModule(Fighter* fighter);
    soDamageModule* getDamageModule(Fighter* fighter);
    float getWeight(Fighter* fighter);
    float getReactionCheer(Fighter* fighter);
    Vec3f getHipPos(Fighter* fighter);
    Vec3f getCursorPos(Fighter* fighter);
    int getNoDiscretionFinalCount();
    // HYPOTHESIS: parameter and return types; the fighter's Final Smash hit target entry for the index, 0 outside the table.
    int getHitTarget(Fighter* fighter, int index);
    // The same entry read without the table check.
    int getHitTargetNo(Fighter* fighter, int index);
    // HYPOTHESIS: maps a hit number of the attack module to the model node it hits (used by the Pikmin chain-up).
    int getNodeIdFromHitNo(u8 hitNo);
    // HYPOTHESIS: the model node of the Metroid latch.
    int getMetroidNodeId();
    // HYPOTHESIS: the parameter and return types of these six (the names are from the module map).
    grCollisionLineWork* getGroundTouchLineWork(StageObject* object, int touchId);
    u32 getCallFgm(Fighter* fighter);
    bool isDownWait(int statusKind);
    bool isSmashHold(int statusKind);
    bool isKirbyCopyDedede(Fighter* fighter);
    bool isCanCapture(Fighter* fighter);
}
