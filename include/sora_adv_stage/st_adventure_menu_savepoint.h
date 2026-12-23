#pragma once

#include <ad/ad_autosave.h>
#include <gf/gf_archive.h>
#include <gf/gf_resource_loader.h>
#include <gf/gf_task.h>
#include <gm/gm_global_record.h>
#include <mt/mt_vector.h>
#include <mu/adv/mu_adv_seal.h>
#include <mu/mu_adv_savepoint.h>
#include <mu/mu_adv_selchr_c.h>
#include <types.h>

// The task that runs the Subspace Emissary save point menu (character select and stock reset around the save).
// HYPOTHESIS: names of the fields without a use that names them; offsets are from the constructor and exitSavepointMenu.
class stAdventureMenuSavepoint : public gfTask {
public:
    float m_unk40;
    gmAdvData* m_advData; // 0x44
    muAdvSavePoint* m_task48;
    muAdvSealTask* m_task4C;
    adAutoSave* m_unk50;
    muAdvSelchrCResult m_unk54; // the characters that the players picked
    s32 m_unkBC;                // step of the character change: 0 stores the picks, 1 unloads, 2 loads, 3 done
    u8 m_unkC0;                 // step of the jump to another stage step
    u8 m_unkC1;                 // step of the sticker menu
    u8 _C2[2];
    float m_unkC4;
    s32 m_unkC8;                // the jump that the menu asked for
    s32 m_timer;
    u8 m_unkD0;
    u8 m_unkD1;
    u8 m_unkD2;
    u8 _D3;
    Vec2f m_unkD4;              // the camera target while the sticker menu was opened
    gfArchive* m_unkDC;
    gfResourceLoader* m_unkE0;

    stAdventureMenuSavepoint(const char* name);
    virtual void processBegin();
    virtual void processEnd();
    virtual ~stAdventureMenuSavepoint();
    static stAdventureMenuSavepoint* create();
    void checkSavePointInfo();
    void updateCharaSelPhase();
    void setSelChar();
    void stockReset();
    void exitSavepointMenu(bool unk1, bool keepSaveRequest);
};
static_assert(sizeof(stAdventureMenuSavepoint) == 0xE4, "Class is wrong size!");
