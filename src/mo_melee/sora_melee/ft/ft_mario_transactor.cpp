#define FT_MODULE_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_WEAPON_BUILDER
#define FT_REL_LINK_EXTERN
#include <StaticAssert.h>
#include <ft/mario/ft_mario_transactor.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/mario/wn_mario_fireball.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/so_module_accesser.h>
#include <so/team/so_team.h>

ftMarioTransactor::ftMarioTransactor() { }
ftMarioTransactor::~ftMarioTransactor() { }

// The fireball is article 0xd; Kirby's copy starts it from his own hand node with Mario's Kirby resource.
bool ftMarioTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xd) {
        wnMarioFireball* fireball = dynamic_cast<wnMarioFireball*>(article);
        if (fireball == NULL) {
            return false;
        }
        ftResourceIdAccesserImpl& resources = dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser());
        return activeArticle1(fireball, acc, resources.getKirbyResId(Fighter_Mario), 0x1b1);
    }
    return false;
}

bool ftMarioTransactor::activeArticle1(wnMarioFireball* weapon, soModuleAccesser* acc, u32 etcResId, int nodeId) {
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(nodeId, false);
    pos.m_z = acc->getGroundModule().getZ();
    soTeamModule& team = acc->getTeamModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    weapon->activate(founderTaskId, etcResId, team.getTeam()->getNo(), &pos, 0, acc->getPostureModule().getLr());
    return false;
}
