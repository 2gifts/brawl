#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <gm/gm_global_record.h>
#include <types.h>

// The task that runs the Subspace Emissary save point menu (character select and stock reset around the save).
// HYPOTHESIS: names of the fields without a use that names them; offsets are from the constructor and exitSavepointMenu.
class stAdventureMenuSavepoint : public gfTask {
public:
    float m_unk40;
    gmAdvData* m_advData; // 0x44
    gfTask* m_task48;
    gfTask* m_task4C;
    u32 m_unk50;
    u8 m_unk54[0x68];
    s32 m_unkBC;
    u8 m_unkC0;
    u8 m_unkC1;
    u8 _C2[2];
    float m_unkC4;
    s32 m_unkC8;
    s32 m_timer;
    u8 m_unkD0;
    u8 m_unkD1;
    u8 m_unkD2;
    u8 _D3[9];
    s32 m_unkDC;
    s32 m_unkE0;

    stAdventureMenuSavepoint(const char* name);
    virtual ~stAdventureMenuSavepoint();
    static stAdventureMenuSavepoint* create();
    void exitSavepointMenu(bool unk1, bool keepSaveRequest);
};

stAdventureMenuSavepoint* stAdventureMenuSavepoint::create() {
    return new (Heaps::StageInstance) stAdventureMenuSavepoint("stAdventureMenuSavepoint");
}

stAdventureMenuSavepoint::stAdventureMenuSavepoint(const char* name) :
    gfTask(name, Category_None, 13, 6, true), m_unk40(0.0f), m_advData(NULL), m_task48(NULL), m_task4C(NULL), m_unk50(0),
    m_unkBC(0), m_unkC0(0), m_unkC1(0), m_unkC4(0.0f), m_unkC8(0), m_unkD0(0), m_unkD1(1), m_unkD2(1), m_unkDC(0), m_unkE0(0) {
    unk2C_b1 = false;
    m_advData = g_GameGlobal->m_advData;
}

stAdventureMenuSavepoint::~stAdventureMenuSavepoint() { }

void stAdventureMenuSavepoint::exitSavepointMenu(bool unk1, bool keepSaveRequest) {
    if (m_task48 != NULL) {
        m_task48->exit();
    }
    m_task48 = NULL;
    m_unkD1 = unk1;
    if (m_task4C != NULL) {
        m_task4C->exit();
    }
    m_task4C = NULL;
    m_unkBC = 0;
    m_unk40 = 0.0f;
    m_unkC0 = 0;
    m_unkC1 = 0;
    m_unkC4 = 0.0f;
    m_unkD0 = 0;
    if (!keepSaveRequest) {
        m_advData->m_saveRequest = 0;
    }
}
