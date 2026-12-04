#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <sora_adv_stage/st_adventure_info_emboss.h>
#include <sora_adv_stage/st_adventure_info_emcorps.h>
#include <sora_adv_stage/st_adventure_info_emzako.h>
#include <types.h>

// The Subspace info task: owns the boss, corps and zako records and updates them each frame.
class stAdventureInfoMediation : public gfTask {
public:
    stAdventureInfoEmBoss m_emBoss;     // 0x40
    stAdventureInfoEmCorps m_emCorps;   // 0x9C
    stAdventureInfoEmZako m_emZako;     // 0xA4
#ifndef ST_ADVENTURE2_IMPL
    bool unkFC;                         // 0xFC
#endif

#ifdef ST_ADVENTURE_INFO_MEDIATION_NAMED_CTOR
    // BYTES: the original passes the task name literal from create (it lives in this unit's string pool, not in a
    // weak @STRING of an inline constructor). Only st_adventure_info_mediation.cpp asks for this form.
    stAdventureInfoMediation(const char* taskName) : gfTask(taskName, Category_Stage, 1, 13, true) {
        unkFC = false;
    }
#endif
    stAdventureInfoMediation() : gfTask("stAdventureInfoMediation", Category_Stage, 1, 13, true) {
#ifndef ST_ADVENTURE2_IMPL
        unkFC = false;
#endif
    }
    virtual void processUpdate();
    virtual void processEnd();
    virtual ~stAdventureInfoMediation();

    static stAdventureInfoMediation* getInstance();
    static void create();
    static void remove();
    stAdventureInfoEmBoss* getEmBoss();
    stAdventureInfoEmCorps* getEmCorps();
    stAdventureInfoEmZako* getEmZako();
    void notifyStepJump();
};
static_assert(sizeof(stAdventureInfoMediation) == 0x100, "Class is wrong size!");
