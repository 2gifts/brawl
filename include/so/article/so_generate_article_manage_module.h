#pragma once
#include <types.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/status/so_status_event_presenter.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/link/so_link_event_presenter.h>
#include <StaticAssert.h>
#include <so/article/so_generate_article_manage_module_iface.h>
// Primary base verified by implementation RTTI at offset zero; the observer bases and fields follow the constructor.
class soGenerateArticleManageModuleImpl : public soGenerateArticleManageModule, public soStatusEventObserver,
                                          public soAnimCmdEventObserver, public soLinkEventObserver {
public:
    soModuleAccesser* m_moduleAccesser;
    soArray<soArticle*>* m_articles;
    soArticleMediator* m_mediator;
    soArray<soArticleEventObserver>* m_observers;
    soArticleMediator* m_dynamicMediator;

    soGenerateArticleManageModuleImpl(soModuleAccesser*, soArray<soArticle*>*,
        soArticleMediator*, soArray<soArticleEventObserver>*);
    virtual ~soGenerateArticleManageModuleImpl();
    virtual void getArticleList(soArray<soArticle*>*, int articleId, int selector);
    virtual void shoot(int articleId, int selector, bool);
    virtual void remove(int articleId, int selector);
    virtual void changeStatus(int articleId, int statusKind, int selector);
    virtual soArticle* generate(int articleId, void* logAttackInfo, bool);
    virtual void setVisibilityWhole(int articleId, SO_VISIBILITY_WHOLE_ARG, int selector);
    virtual void set2nd(int articleId, u8, int selector);
    virtual void removeExistTaskId(int taskId);
    virtual void eject(int taskId);
    virtual void have(int articleId, int, int selector, int taskId);
#if !defined(SO_GENERATE_ARTICLE_MANAGE_MODULE_DTOR_INLINE) && !defined(SO_GENERATE_ARTICLE_MANAGE_MODULE_FULL)
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
#endif
    virtual void activate();
    virtual void changeMotion(int articleId, int motionKind, bool);
    virtual void setFrame(int articleId, float);
    virtual void setRate(int articleId, float);
    virtual void setSituationKind(int articleId, SituationKind);
    virtual void removeExist(int articleId, int selector);
    virtual bool isExist(int articleId);
    virtual int getNum(int articleId);
    virtual bool isGeneratable(int articleId);
    virtual int getActiveNum(int articleId);
    virtual int getGenerateMaxNum(int articleId);
    virtual int getGenerateRestNum(int articleId);
    virtual soArticle* getArticle(int articleId);
    virtual soArticle* getArticleFromNo(int articleId, int number);
    virtual void setDynamicArticleMediator(soArticleMediator* mediator);
    virtual void setAutoRecycle(bool);
    virtual bool isObserv(char unk1);
#if defined(SO_GENERATE_ARTICLE_MANAGE_MODULE_FULL) || defined(SO_GENERATE_ARTICLE_MANAGE_MODULE_DTOR_INLINE)
    // Overrides the observer's int-index callback (these units define WN_ARTICLE_ANIMCMD_INT).
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
#elif defined(SO_ANIM_CMD_EVENT_OBSERVER_PURE)
    // The observer's slots are pure in such a unit (so/anim/so_anim_cmd_event_presenter.h): the override.
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, soAnimCmdEventS32 unk3);
#endif
    virtual void notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4);
#if defined(SO_GENERATE_ARTICLE_MANAGE_MODULE_DTOR_INLINE) || defined(SO_GENERATE_ARTICLE_MANAGE_MODULE_FULL)
    // The complete class, for the implementation unit and for a unit that derives from it and emits the table
    // (SO_GENERATE_ARTICLE_MANAGE_MODULE_FULL). The table has the status callback last.
    virtual void deactivate(bool treatAsRemoved);
    virtual void entry(soArticle* article);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    // HYPOTHESIS: names; inlined into entry and deactivate.
    bool isExistTaskId(int taskId);
    void deactivateArticles(bool treatAsRemoved);
#endif
};
static_assert(sizeof(soGenerateArticleManageModuleImpl) == 0x3c, "Article module layout is wrong!");
