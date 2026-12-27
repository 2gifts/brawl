#define FT_MODULE_BUILDER
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode the class layout is declared in
#define WN_ZELDA_LIGHTING_BOW_UNIT // the module builder member layout of that mode (wn/zelda/wn_zelda_lighting_bow.h)
#define WN_WEAPON_BUILDER
#define WN_STATUS_NO_TAIL
#include <StaticAssert.h>
#include <ft/yoshi/ft_yoshi_transactor.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/yoshi/wn_yoshi_tamago.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <ft/kirby/ft_kirby_copy_ability_id_converter.h>
#include <so/link/so_link_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <so/status/so_status_module_impl.h>
#include <so/team/so_team.h>
#include <types.h>

// Asks the captured fighter for the model node that the egg closes around.
struct ftYoshiCaptureNodeEvent : soLinkEventArgs {
    int captureNode;
    ftYoshiCaptureNodeEvent() : soLinkEventArgs(0x1f), captureNode(-1) { }
};

ftYoshiTransactor::ftYoshiTransactor() { }
ftYoshiTransactor::~ftYoshiTransactor() { }

// BYTES: the original expands activeArticle1 into activeArticle and also emits it out of line; the inline helper
// reproduces the expansion (its own copy of the same body) while activeArticle1 below keeps the standalone code.
// Places the egg around the fighter that Egg Lay caught (the capture status), or at the throwing hand for Egg Throw.
static inline bool activateTamago(wnYoshiTamago* weapon, soModuleAccesser* acc, u32 resourceId) {
    int founderTaskId;
    int captureNode = -1;
    int captureStatus = g_ftKirbyCopyAbilityIdConverter.convOrigToCorrectId(0, 0x118, acc, 0);
    Vec3f position(0.0f, 0.0f, 0.0f);
    if (acc->getStatusModule().getStatusKind() == captureStatus) {
        founderTaskId = acc->getLinkModule().getNodeTaskId(0);
        ftYoshiCaptureNodeEvent event;
        acc->getLinkModule().sendEventNodes(0, event, 0);
        captureNode = event.captureNode;
    } else {
        int node = acc->getModelModule().getCorrectNodeId(0x131);
        position = acc->getModelModule().getNodeGlobalPosition(node, false);
        founderTaskId = acc->getStageObject().m_taskId;
    }
    soTeamModule& team = acc->getTeamModule();
    float lr = acc->getPostureModule().getLr();
    int teamNo = team.getTeam()->getNo();
    weapon->activate(founderTaskId, resourceId, teamNo, &position, captureNode, lr);
    return true;
}

bool ftYoshiTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    switch (article->getArticleId()) {
    case 13: {
        wnYoshiTamago* weapon = dynamic_cast<wnYoshiTamago*>(article);
        ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(
            *acc->getResourceModule().getResourceIdAccesser());
        return activateTamago(weapon, acc, resources.getKirbyResId(4));
    }
    default:
        return false;
    }
}

bool ftYoshiTransactor::activeArticle1(wnYoshiTamago* weapon, soModuleAccesser* acc, u32 resourceId) {
    int founderTaskId;
    int captureNode = -1;
    int captureStatus = g_ftKirbyCopyAbilityIdConverter.convOrigToCorrectId(0, 0x118, acc, 0);
    Vec3f position(0.0f, 0.0f, 0.0f);
    if (acc->getStatusModule().getStatusKind() == captureStatus) {
        founderTaskId = acc->getLinkModule().getNodeTaskId(0);
        ftYoshiCaptureNodeEvent event;
        acc->getLinkModule().sendEventNodes(0, event, 0);
        captureNode = event.captureNode;
    } else {
        int node = acc->getModelModule().getCorrectNodeId(0x131);
        position = acc->getModelModule().getNodeGlobalPosition(node, false);
        founderTaskId = acc->getStageObject().m_taskId;
    }
    soTeamModule& team = acc->getTeamModule();
    float lr = acc->getPostureModule().getLr();
    int teamNo = team.getTeam()->getNo();
    weapon->activate(founderTaskId, resourceId, teamNo, &position, captureNode, lr);
    return true;
}
