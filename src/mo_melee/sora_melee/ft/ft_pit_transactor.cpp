// The bow and its arrow are the real classes (their builders are bases), so their RTTI and their builders' are
// emitted here for the dynamic_casts as in the original.
#define FT_MODULE_BUILDER // the native Fighter observer layout (keeps the getOwner vtable slot)
#define WN_WEAPON_BUILDER // the weapon builder templates
#define WN_PIT_BOW_FULL_BUILDER // the real bow and arrow classes (wn/pit/wn_pit_bow.h, wn_pit_bow_arrow.h)
#include <StaticAssert.h>
#include <ft/pit/ft_pit_transactor.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/pit/wn_pit_bow.h>
#include <wn/pit/wn_pit_bow_arrow.h>
#include <ft/ft_owner.h>
#include <ft/fighter.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/so_module_accesser.h>

ftPitTransactor::ftPitTransactor() { }
ftPitTransactor::~ftPitTransactor() { }

// The bow is article 0xd and its arrow 0xe; both use Pit's Kirby resource id.
bool ftPitTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    switch (article->getArticleId()) {
    case 0xd: {
        wnPitBow* bow = dynamic_cast<wnPitBow*>(article);
        ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
        u32 resId = resources.getKirbyResId(Fighter_Pit);
        return activeArticle(bow, acc, resId, resId, true, true);
    }
    case 0xe: {
        wnPitBowArrow* arrow = dynamic_cast<wnPitBowArrow*>(article);
        ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
        return activeArticle1(arrow, acc, resources.getKirbyResId(Fighter_Pit));
    }
    default:
        return false;
    }
}

bool ftPitTransactor::activeArticle(wnPitBow* weapon, soModuleAccesser* acc, u32 mdlResId, u32 texResId, bool unk1, bool unk2) {
    weapon->activate(acc->getStageObject().m_taskId, mdlResId, texResId, unk1, unk2);
    return true;
}

bool ftPitTransactor::activeArticle1(wnPitBowArrow* weapon, soModuleAccesser* acc, u32 etcResId) {
    Fighter& fighter = dynamic_cast<Fighter&>(acc->getStageObject());
    int founderTaskId = fighter.m_taskId;
    weapon->activate(founderTaskId, etcResId, fighter.getOwner()->getTeam());
    return true;
}

bool ftPitTransactor::shootArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xe) {
        wnPitBowArrow* arrow = dynamic_cast<wnPitBowArrow*>(article);
        return shootArticle(arrow, acc);
    }
    return false;
}

// Releases the arrow: work int 0x20000000 is the charge, work flag 0x22000011 marks a full charge; the facing is
// the first parameter of toFly (the original evaluates the facing last, as the leftmost argument).
bool ftPitTransactor::shootArticle(wnPitBowArrow* weapon, soModuleAccesser* acc) {
    soWorkManageModule& work = acc->getWorkManageModule();
    soPostureModule& posture = acc->getPostureModule();
    weapon->toFly(posture.getLr(), work.isFlag(0x22000011), work.getInt(0x20000000));
    return false;
}
