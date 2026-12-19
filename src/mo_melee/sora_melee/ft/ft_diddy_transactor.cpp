// The popgun's unit mode (wn_diddy_gun.cpp): the real class, so its RTTI and its builder's are emitted here for the
// dynamic_cast as in the original.
#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode the class layout is declared in
#define WN_ZELDA_LIGHTING_BOW_UNIT // the module builder member layout of that mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_WEAPON_NO_COMMON_ENERGIES // no kinetic module, so the weapon builder adds no energies
#define WN_DIDDY_GUN_UNIT // the real class and its builder (wn/diddy/wn_diddy_gun.h)
#define WN_WEAPON_BUILDER
#define WN_STATUS_NO_TAIL
#include <StaticAssert.h>
#include <ft/diddy/ft_diddy_transactor.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/diddy/wn_diddy_gun.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/kirby/ft_kirby_copy_ability_id_converter.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/link/so_link_event_presenter.h>
#include <so/stageobject.h>
#include <so/so_module_accesser.h>

ftDiddyTransactor::ftDiddyTransactor() { }
ftDiddyTransactor::~ftDiddyTransactor() { }

// Link event sent to the held popgun (soLinkEventArgs keeps its constructor protected).
class ftDiddyGunLinkEvent : public soLinkEventArgs {
public:
    ftDiddyGunLinkEvent(int eventKind) : soLinkEventArgs(eventKind) {}
};

// Leaving the popgun: the charge statuses keep the gun; the two shoot statuses tell it to fire (link events 0x838 /
// 0x839), any other status removes it.
void ftDiddyTransactor::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    switch (g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(0, statusKind, moduleAccesser, true)) {
    case 0x10c:
    case 0x112:
    case 0x117:
    case 0x118:
        return;
    case 0x119: {
        ftDiddyGunLinkEvent event(0x838);
        moduleAccesser->getLinkModule().sendEventNodes(1, event, 0);
        break;
    }
    case 0x11a: {
        ftDiddyGunLinkEvent event(0x839);
        moduleAccesser->getLinkModule().sendEventNodes(1, event, 0);
        break;
    }
    default:
        moduleAccesser->getGenerateArticleManageModule().removeExist(0xd, 0);
        break;
    }
}

// The popgun is article 0xd; it is started with Diddy's Kirby resource id.
bool ftDiddyTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xd) {
        wnDiddyGun* weapon = dynamic_cast<wnDiddyGun*>(article);
        if (weapon == NULL) {
            return false;
        }
        ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
        return activeArticle(weapon, acc, resources.getKirbyResId(Fighter_Diddy));
    }
    return false;
}

// Started from the popgun statuses the gun is held in the hand the draw animation flagged (left or right hand
// node); otherwise it is free.
bool ftDiddyTransactor::activeArticle(wnDiddyGun* weapon, soModuleAccesser* acc, u32 etcResId) {
    int status = g_ftKirbyCopyAbilityIdConverter.convCorrectToOrigId(0, acc->getStatusModule().getStatusKind(), acc, true);
    if (status == 0x116) {
        int node;
        if (acc->getWorkManageModule().isFlag(0x22000010)) {
            node = acc->getModelModule().getNodeId("LHaveN");
            acc->getWorkManageModule().offFlag(0x22000010);
        } else if (acc->getWorkManageModule().isFlag(0x22000011)) {
            node = acc->getModelModule().getNodeId("RHaveN");
            acc->getWorkManageModule().offFlag(0x22000011);
        }
        weapon->activate(acc->getStageObject().m_taskId, etcResId, true, node);
    } else if (status == 0x10f) {
        int node;
        if (acc->getWorkManageModule().isFlag(0x22000010)) {
            node = acc->getModelModule().getNodeId("LHaveN");
            acc->getWorkManageModule().offFlag(0x22000010);
        } else if (acc->getWorkManageModule().isFlag(0x22000011)) {
            node = acc->getModelModule().getNodeId("RHaveN");
            acc->getWorkManageModule().offFlag(0x22000011);
        }
        weapon->activate(acc->getStageObject().m_taskId, etcResId, true, node);
    } else {
        weapon->activate(acc->getStageObject().m_taskId, etcResId, false, -1);
    }
    return true;
}
