#pragma once
// Local BrawlHeaders shadow: adds the stLoader constructor (sora_melee 0x23AAC4) that the info loaders call.
// The rest of the class is unchanged.

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <types.h>

class stLoader : public gfTask {
public:
    gmGlobalModeMelee* m_globalModeMelee;
    u8 m_state;
    // HYPOTHESIS: the names of the three flags, from the helpers below that set and test them.
    bool m_isEntity;        // 0x45: between entryEntity and removeEntity
    bool m_isRequested;     // 0x46: requestOnce was called; the loaders do nothing before that
    bool m_isLockRequested; // 0x47: setLockRequested was called; the loader frees its data and stays finished

    stLoader(const char* taskName);

    virtual void processBegin();
    virtual ~stLoader();
    virtual void entryEntity();
    virtual void removeEntity();
    virtual bool isLoad();
    virtual bool isEmpty();
    // TODO: clean up - placeholder names for the non-virtual helpers (the map only names isEntity).
    bool isFinish();            // sora_melee 0x23ABC4
    bool isEntity();            // sora_melee 0x23AC10: the entity is entered
    void setLockRequested();    // sora_melee 0x23AC3C
    bool requestOnce();         // sora_melee 0x23AC48
    void setGlobalModeMelee(gmGlobalModeMelee* globalModeMelee); // sora_melee 0x23AC6C
};
static_assert(sizeof(stLoader) == 0x48, "Class is wrong size!");
