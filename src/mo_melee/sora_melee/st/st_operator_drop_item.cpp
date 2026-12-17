// IT_GEN_SHEET_KIND_INLINE_CTOR: processBegin builds the item sheet inline (no out-of-line constructor call).
#define IT_GEN_SHEET_KIND_INLINE_CTOR
#include <ec/ec_mgr.h>
#include <gm/gm_global.h>
#include <it/it_gen_archive.h>
#include <it/it_manager.h>
#include <mt/mt_prng.h>
#include <st/operator/st_operator_drop_item.h>
#include <st/stage.h>
#include <types.h>

// HYPOTHESIS: the item manager instance pointer, tested for NULL before the item manager is used.
extern itManager* g_ftItemEnabled;

stOperatorDropItemMelee::~stOperatorDropItemMelee() { }

void stOperatorDropItemMelee::startOperator() {
    m_state = 1;
    float frames[3][2] = {{1200.0f, 1500.0f}, {500.0f, 800.0f}, {300.0f, 500.0f}};
    m_framesElapsedItemDrop = 0.0f;
    m_framesRequiredItemDrop =
        frames[m_frequency][0] + (frames[m_frequency][1] - frames[m_frequency][0]) * randf();
}

// TODO: clean up, give variables real names
namespace jj_247420 {
extern "C" {
void* __ct__10stOperatorFPCc(void* self, const char* name);
extern const float lbl_27_rodata_3FC0;
extern unsigned char lbl_27_data_4EC38[];
}

struct Sub {
    char pad[0x16];
    signed char val;
};

struct Obj {
    char pad0[0x3C];
    void* vtbl;
    unsigned char b40;
    char pad41[3];
    Sub* sub;
    unsigned char b48;
    char pad49[3];
    float f4C;
    float f50;
    float f54;
    float f58;
    float f5C;
    float f60;
    float f64;
    float f68;
    unsigned char b6C;
};

extern "C" Obj* __ct__23stOperatorDropItemMeleeFPCc(Obj* self, const char* name) {
    __ct__10stOperatorFPCc(self, name);
    self->b6C = 0;
    self->vtbl = lbl_27_data_4EC38;
    self->f60 = lbl_27_rodata_3FC0;
    self->f64 = lbl_27_rodata_3FC0;
    self->f68 = lbl_27_rodata_3FC0;
    self->b40 = 0;
    signed char v = self->sub->val;
    if (v != 0) {
        self->b6C = (v - 1) & 3;
    }
    self->b48 = 0;
    self->f54 = lbl_27_rodata_3FC0;
    self->f58 = lbl_27_rodata_3FC0;
    self->f5C = lbl_27_rodata_3FC0;
    self->f4C = lbl_27_rodata_3FC0;
    self->f50 = lbl_27_rodata_3FC0;
    return self;
}
}


void stOperatorDropItemMelee::processBegin() {
    if (m_isPause != true && m_isExit != true && m_state != 0) {
        m_framesElapsedItemDrop += g_GameGlobal->getGameFrameDelta();
        m_framesElapsed += g_GameGlobal->getGameFrameDelta();
        if (g_ftItemEnabled != NULL) {
            itManager::getInstance()->m_frameCount = m_framesElapsed;
        }
        if (!m_isSuddenDeath) {
            switch (m_state) {
                case 1:
                    if (m_condition->m_meleeInitData.m_itemFrequency != 0 && m_framesElapsedItemDrop >= m_framesRequiredItemDrop) {
                        m_state = 3;
                    }
                    break;
                case 3:
                    if (g_Stage != NULL && g_ftItemEnabled != NULL && g_Stage->getIteamDropStatus()) {
                        g_Stage->getRandItemPos(&m_posItemDrop);
                        itGenSheetKind sheet(static_cast<Stages::srStageKind>(m_condition->m_meleeInitData.m_stageKind), 0);
                        if (itManager::getInstance()->lotCreateItem(sheet, static_cast<itGenId>(10000), &m_posItemDrop, -1, -1,
                                                                    static_cast<itKind>(-1)) == 3) {
                            g_ecMgr->setEffect(static_cast<EfID>(0x37), &m_posItemDrop);
                        }
                        m_state = 1;
                        float frames[3][2] = {{1200.0f, 1500.0f}, {500.0f, 800.0f}, {300.0f, 500.0f}};
                        m_framesElapsedItemDrop = 0.0f;
                        m_framesRequiredItemDrop =
                            frames[m_frequency][0] + (frames[m_frequency][1] - frames[m_frequency][0]) * randf();
                    }
                    break;
            }
        } else if (m_framesElapsedStartBombDrop >= FRAMES_REQUIRED_START_BOMB_DROP) {
            m_framesElapsedBombDrop += g_GameGlobal->getGameFrameDelta();
            if (m_framesElapsedBombDrop >= 30.0f) {
                Vec3f pos;
                g_Stage->getRandItemPos(&pos);
                itManager::getInstance()->createItem(&pos, 1.0f, Item_Bombhei, 1);
                g_ecMgr->setEffect(static_cast<EfID>(0x37), &pos);
                m_framesElapsedBombDrop = 0.0f;
            }
        } else {
            m_framesElapsedStartBombDrop += g_GameGlobal->getGameFrameDelta();
        }
    }
}

// HYPOTHESIS: two constructed pairs (kind, variant) used by the item drops.
struct DropPair {
    int m_kind;
    int m_variant;
    DropPair(int kind, int variant) : m_kind(kind), m_variant(variant) { }
};
static DropPair s_dropA(255, 0);
static DropPair s_dropB(255, 1);
