#define SO_STATUS_UNIQ_PROCESS_OUT_OF_LINE
#include <so/article/so_generate_article_manage_module.h>
#include <so/catch/so_catch_module.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/link/so_link_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/so_module_accesser.h>
#include <so/stageobject.h>
#include <so/status/so_status_module_impl.h>
#include <so/work/so_work_manage_module_impl.h>
#include <types.h>

// Egg Lay capture status, shared with Kirby's copied ability.
class ftYoshiStatusUniqProcessSpecialNSwallow : public soStatusUniqProcess {
public:
    virtual ~ftYoshiStatusUniqProcessSpecialNSwallow() { }
    virtual void exitStatus(soModuleAccesser* moduleAccesser, int);
    virtual void execFixPosCounter(soModuleAccesser* moduleAccesser);
    virtual bool checkDamage(soModuleAccesser* moduleAccesser, void*);
};

// Catch-module view: the header covers the vtable prefix up to catchCut (0x2c); the slots after it are
// not named yet, so they are kept as unkN. unk3C is the checkDamage hook of the catch module.
class ftYoshiCatchModuleView : public soCatchModule {
public:
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual bool unk3C(soModuleAccesser* moduleAccesser, void* data);
};

ftYoshiStatusUniqProcessSpecialNSwallow g_ftYoshiStatusUniqProcessSpecialNSwallow;

// Fighter::notifyEventLink handles 0x1d by hiding the captured fighter and
// disabling its hit/ground collision. Event 0x1e selects its egg-capture status
// and returns the hit group and hit number used by the absolute attack.
struct ftYoshiSwallowCaptureEvent : soLinkEventArgs {
    ftYoshiSwallowCaptureEvent() : soLinkEventArgs(0x1d) { }
};
struct ftYoshiSwallowHitEvent : soLinkEventArgs {
    int unk8;
    int targetGroup;
    int targetNo;
    int unk14;
    float unk18;
    bool unk1c;
    ftYoshiSwallowHitEvent() : soLinkEventArgs(0x1e), unk8(-1),
        targetGroup(-1), targetNo(-1), unk14(-1), unk18(1.0f), unk1c(true) { }
};
static_assert(sizeof(ftYoshiSwallowHitEvent) == 0x20, "Egg Lay event layout is wrong!");

void ftYoshiStatusUniqProcessSpecialNSwallow::execFixPosCounter(soModuleAccesser* moduleAccesser) {
    soGenerateArticleManageModule* articles;
    soCollisionAttackModule* attack;
    soWorkManageModule* work = moduleAccesser->m_enumerationStart->m_workManageModule;
    articles = static_cast<soGenerateArticleManageModule*>(
        moduleAccesser->m_enumerationStart->m_generateArticleManageModule);
    attack = moduleAccesser->m_enumerationStart->m_collisionAttackModule;
    soLinkModule* link = moduleAccesser->m_enumerationStart->m_linkModule;
    if (work->isFlag(0x22000012)) {
        ftYoshiSwallowCaptureEvent event;
        link->sendEventNodes(0, event, 0);
        work->offFlag(0x22000012);
    }
    if (work->isFlag(0x22000013)) {
        int kind = moduleAccesser->getStageObject().soGetSubKind();
        int articleId = 0;
        if (kind == 4) {
            articleId = 1;
        } else if (kind == 5) {
            articleId = 13;
        }
        articles->generate(articleId, false, false);
        int targetTaskId = link->getNodeTaskId(0);
        ftYoshiSwallowHitEvent event;
        link->sendEventNodes(0, event, 0);
        int node = moduleAccesser->m_enumerationStart->m_modelModule->getCorrectNodeId(0x12c);
        attack->hitAbsolute(0, node, targetTaskId, event.targetGroup, event.targetNo);
        work->offFlag(0x22000013);
    }
}

void ftYoshiStatusUniqProcessSpecialNSwallow::exitStatus(soModuleAccesser* moduleAccesser, int nextStatus) {
    if (nextStatus == 0x118) {
        return;
    }
    if (nextStatus == 0x15b) {
        return;
    }
    static_cast<soCatchModule*>(moduleAccesser->m_enumerationStart->m_catchModule)->catchCut(false, false);
}

bool ftYoshiStatusUniqProcessSpecialNSwallow::checkDamage(soModuleAccesser* moduleAccesser, void* data) {
    return static_cast<ftYoshiCatchModuleView*>(moduleAccesser->m_enumerationStart->m_catchModule)->unk3C(moduleAccesser, data);
}
