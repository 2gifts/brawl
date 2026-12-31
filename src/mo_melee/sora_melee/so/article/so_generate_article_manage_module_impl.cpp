#define SO_ARTICLE_EVENT_OBSERVER_FULL
#define SO_ARTICLE_EVENT_OBSERVER_ACCESSER
#define SO_GENERATE_ARTICLE_MANAGE_MODULE_DTOR_INLINE
#define WN_ARTICLE_ANIMCMD_INT // the observer callback takes an int index (so/anim/so_anim_cmd_event_presenter.h)
#define SO_VISIBILITY_WHOLE_BOOL
#define SO_EVENT_OBSERVER_CHECK_ORDER
#include <revolution/OS/OSError.h>
#include <so/article/so_article.h>
#include <so/article/so_article_mediator.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/event/so_event_system.h>
#include <so/so_array.h>
#include <so/so_value_accesser.h>
#include <so/link/so_link_module_impl.h>
#include <so/stageobject.h>
#include <types.h>

soGenerateArticleManageModuleImpl::soGenerateArticleManageModuleImpl(soModuleAccesser* acc, soArray<soArticle*>* articles, soArticleMediator* mediator,
                                                                     soArray<soArticleEventObserver>* observers) :
    soStatusEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    soLinkEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    m_moduleAccesser(acc),
    m_articles(articles),
    m_mediator(mediator),
    m_observers(observers),
    m_dynamicMediator(NULL) {
    m_articles->clear();
    s32 count = m_observers->size();
    for (s32 i = 0; i < count; i++) {
        m_observers->at(i).m_moduleAccesser = acc;
    }
}

soGenerateArticleManageModuleImpl::~soGenerateArticleManageModuleImpl() {
}

void soGenerateArticleManageModuleImpl::activate() {
}

inline void soGenerateArticleManageModuleImpl::deactivateArticles(bool treatAsRemoved) {
    if (treatAsRemoved == true) {
        int j;
        soArticle* article;
        s16 removeId;
        int i;
        soArticle* removed;
        for (i = m_articles->size() - 1; i >= 0; i--) {
            removed = m_articles->at(i);
            article = m_articles->at(i);
            int count = m_observers->size();
            for (j = 0; j < count; j++) {
                s16 manageId = article->getArticleEventManageId();
                soArticleEventObserver& observer = m_observers->at(j);
                if (manageId != -1) {
                    removeId = observer.m_manageID;
                    if (manageId == removeId) {
                        if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                            soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                        }
                        observer.m_sendID = -1;
                        observer.m_manageID = -1;
                    }
                }
            }
            m_articles->erase(i);
            article->unlinkOwner(1);
            removed->remove();
        }
        m_articles->clear();
        m_mediator->deactivate();
        if (m_dynamicMediator != NULL) {
            m_dynamicMediator->deactivate();
        }
    } else {
        for (int i = m_articles->size() - 1; i >= 0; i--) {
            if (m_articles->at(i) != NULL) {
                switch (m_articles->at(i)->getOwnerDeactiveTreatType()) {
                case 0: {
                    soArticle* removed;
                    int j;
                    soArticle* article;
                    s16 removeId;
                    removed = m_articles->at(i);
                    article = m_articles->at(i);
                    int count = m_observers->size();
                    for (j = 0; j < count; j++) {
                        s16 manageId = article->getArticleEventManageId();
                        soArticleEventObserver& observer = m_observers->at(j);
                        if (manageId != -1) {
                            removeId = observer.m_manageID;
                            if (manageId == removeId) {
                                if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                                    soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                                }
                                observer.m_sendID = -1;
                                observer.m_manageID = -1;
                            }
                        }
                    }
                    m_articles->erase(i);
                    article->unlinkOwner(1);
                    removed->remove();
                    break;
                }
                case 1: {
                    s16 removeId;
                    int j;
                    soArticle* article;
                    article = m_articles->at(i);
                    int count = m_observers->size();
                    for (j = 0; j < count; j++) {
                        s16 manageId = article->getArticleEventManageId();
                        soArticleEventObserver& observer = m_observers->at(j);
                        if (manageId != -1) {
                            removeId = observer.m_manageID;
                            if (manageId == removeId) {
                                if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                                    soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                                }
                                observer.m_sendID = -1;
                                observer.m_manageID = -1;
                            }
                        }
                    }
                    m_articles->erase(i);
                    article->unlinkOwner(1);
                    break;
                }
                case 2:
                    break;
                }
            }
        }
    }
}

void soGenerateArticleManageModuleImpl::deactivate(bool treatAsRemoved) {
    deactivateArticles(treatAsRemoved);
}

soArticle* soGenerateArticleManageModuleImpl::generate(int articleId, void* logAttackInfo, bool syncOwnerStatus) {
    soModuleAccesser* moduleAccesser = static_cast<soModuleAccesser*>(logAttackInfo);
    if (moduleAccesser == NULL) {
        moduleAccesser = m_moduleAccesser;
    }
    soArticle* article;
    if (articleId < m_mediator->getMediateNum()) {
        article = m_mediator->generate(articleId, moduleAccesser);
    } else {
        if (m_dynamicMediator == NULL) {
            return reinterpret_cast<soArticle*>(g_soArticleNull);
        }
        article = m_dynamicMediator->generate(articleId, moduleAccesser);
    }
    article->setSyncOwnerStatus(syncOwnerStatus);
    return article;
}

void soGenerateArticleManageModuleImpl::shoot(int articleId, int selector, bool unlink) {
    soArticle* article;
    switch (selector) {
    case 1:
        for (int i = m_articles->size() - 1; i >= 0; i--) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                int count = m_mediator->getMediateNum();
                article = m_articles->at(i);
                bool shot;
                if (article->getArticleId() < count) {
                    shot = static_cast<soArticleOperator&>(*m_mediator).shoot(m_moduleAccesser, article);
                } else {
                    if (m_dynamicMediator == NULL) {
                        shot = false;
                    } else {
                        shot = m_dynamicMediator->shoot(m_moduleAccesser, article);
                    }
                }
                if (unlink == true || !shot) {
                    eject(article->getTaskId());
                }
                break;
            }
        }
        break;
    case 0:
    case 2:
        for (int i = m_articles->size() - 1; i >= 0; i--) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                int count = m_mediator->getMediateNum();
                article = m_articles->at(i);
                bool shot;
                if (article->getArticleId() < count) {
                    shot = static_cast<soArticleOperator&>(*m_mediator).shoot(m_moduleAccesser, article);
                } else {
                    if (m_dynamicMediator == NULL) {
                        shot = false;
                    } else {
                        shot = m_dynamicMediator->shoot(m_moduleAccesser, article);
                    }
                }
                if (unlink == true || !shot) {
                    eject(article->getTaskId());
                }
                if (selector == 2) {
                    break;
                }
            }
        }
        break;
    }
}

void soGenerateArticleManageModuleImpl::remove(int articleId, int selector) {
    if (isExist(articleId)) {
        switch (selector) {
        case 1: {
            int j;
            soArticle* article;
            s32 removeId;
            for (int i = 0; i < m_articles->size(); i++) {
                if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                    soArticle* removed = m_articles->at(i);
                    article = m_articles->at(i);
                    int count = m_observers->size();
                    for (j = 0; j < count; j++) {
                        s16 manageId = article->getArticleEventManageId();
                        soArticleEventObserver& observer = m_observers->at(j);
                        if (manageId != -1) {
                            removeId = observer.m_manageID;
                            if (manageId == removeId) {
                                if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                                    soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                                }
                                observer.m_sendID = -1;
                                observer.m_manageID = -1;
                            }
                        }
                    }
                    m_articles->erase(i);
                    article->unlinkOwner(1);
                    removed->remove();
                    break;
                }
            }
            break;
        }
        case 0:
        case 2: {
            int i;
            soArticle* removed;
            s32 removeId;
            int j;
            soArticle* article;
            for (i = m_articles->size() - 1; i >= 0; i--) {
                if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                    removed = m_articles->at(i);
                    article = m_articles->at(i);
                    int count = m_observers->size();
                    for (j = 0; j < count; j++) {
                        s16 manageId = article->getArticleEventManageId();
                        soArticleEventObserver& observer = m_observers->at(j);
                        if (manageId != -1) {
                            removeId = observer.m_manageID;
                            if (manageId == removeId) {
                                if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                                    soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                                }
                                observer.m_sendID = -1;
                                observer.m_manageID = -1;
                            }
                        }
                    }
                    m_articles->erase(i);
                    article->unlinkOwner(1);
                    removed->remove();
                    if (selector == 2) {
                        break;
                    }
                }
            }
            break;
        }
        }
    }
}

void soGenerateArticleManageModuleImpl::removeExist(int articleId, int selector) {
    if (isExist(articleId) == true) {
        remove(articleId, selector);
    }
}

bool soGenerateArticleManageModuleImpl::isExist(int articleId) {
    for (int i = 0; i < m_articles->size(); i++) {
        if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
            return true;
        }
    }
    return false;
}

int soGenerateArticleManageModuleImpl::getNum(int articleId) {
    int num = 0;
    for (int i = 0; i < m_articles->size(); i++) {
        if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
            num++;
        }
    }
    return num;
}

void soGenerateArticleManageModuleImpl::changeMotion(int articleId, int motionKind, bool b) {
    if (!isExist(articleId)) {
        OSReport("\x91\xB6\x8D\xDD\x82\xB5\x82\xC8\x82\xA2" "Article" "\x82\xD6\x82\xCC" "changeMotion" "\x96\xBD\x97\xDF\x82\xC5\x82\xB7" " kind:%d");
        return;
    }
    for (int i = 0; i < m_articles->size(); i++) {
        if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
            m_articles->at(i)->changeMotion(motionKind, b);
        }
    }
}

void soGenerateArticleManageModuleImpl::setFrame(int articleId, float frame) {
    if (isExist(articleId)) {
        for (int i = 0; i < m_articles->size(); i++) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                m_articles->at(i)->setFrame(frame);
            }
        }
    }
}

void soGenerateArticleManageModuleImpl::setRate(int articleId, float rate) {
    if (isExist(articleId)) {
        for (int i = 0; i < m_articles->size(); i++) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                m_articles->at(i)->setRate(rate);
            }
        }
    }
}

void soGenerateArticleManageModuleImpl::changeStatus(int articleId, int statusKind, int selector) {
    int j;
    soArticle* article;
    s32 removeId;
    if (!isExist(articleId)) {
        OSReport("\x91\xB6\x8D\xDD\x82\xB5\x82\xC8\x82\xA2" "Article" "\x82\xD6\x82\xCC" "changeStatus" "\x96\xBD\x97\xDF\x82\xC5\x82\xB7" " kind:%d");
        return;
    }
    soArrayVector<soArticle*, 24> articles;
    getArticleList(&articles, articleId, selector);
    for (int i = 0; i < articles.size(); i++) {
        if (articles.at(i)->isSyncOwnerStatus() == true) {
            soArticle* removed = m_articles->at(i);
            article = m_articles->at(i);
            int count = m_observers->size();
            for (j = 0; j < count; j++) {
                s16 manageId = article->getArticleEventManageId();
                soArticleEventObserver& observer = m_observers->at(j);
                if (manageId != -1) {
                    removeId = observer.m_manageID;
                    if (manageId == removeId) {
                        if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                            soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                        }
                        observer.m_sendID = -1;
                        observer.m_manageID = -1;
                    }
                }
            }
            m_articles->erase(i);
            article->unlinkOwner(1);
            removed->remove();
        } else {
            articles.at(i)->changeStatus(statusKind);
        }
    }
}

void soGenerateArticleManageModuleImpl::setVisibilityWhole(int articleId, bool visible, int selector) {
    if (isExist(articleId)) {
        soArrayVector<soArticle*, 24> articles;
        getArticleList(&articles, articleId, selector);
        for (int i = 0; i < articles.size(); i++) {
            articles.at(i)->setVisibilityWhole(visible);
        }
    }
}

void soGenerateArticleManageModuleImpl::set2nd(int articleId, u8 second, int selector) {
    if (isExist(articleId)) {
        soArrayVector<soArticle*, 24> articles;
        getArticleList(&articles, articleId, selector);
        for (int i = 0; i < articles.size(); i++) {
            articles.at(i)->set2nd(second);
        }
    }
}

void soGenerateArticleManageModuleImpl::setSituationKind(int articleId, SituationKind situationKind) {
    if (isExist(articleId)) {
        for (int i = 0; i < m_articles->size(); i++) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                m_articles->at(i)->setSituationKind(situationKind);
            }
        }
    }
}

void soGenerateArticleManageModuleImpl::removeExistTaskId(int taskId) {
    int j;
    soArticle* article;
    s32 removeId;
    for (int i = m_articles->size() - 1; i >= 0; i--) {
        if (m_articles->at(i) != NULL && (u32)taskId == (u32)m_articles->at(i)->getTaskId()) {
            soArticle* removed = m_articles->at(i);
            article = m_articles->at(i);
            int count = m_observers->size();
            for (j = 0; j < count; j++) {
                s16 manageId = article->getArticleEventManageId();
                soArticleEventObserver& observer = m_observers->at(j);
                if (manageId != -1) {
                    removeId = observer.m_manageID;
                    if (manageId == removeId) {
                        if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                            soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                        }
                        observer.m_sendID = -1;
                        observer.m_manageID = -1;
                    }
                }
            }
            m_articles->erase(i);
            article->unlinkOwner(1);
            removed->remove();
        }
    }
}

void soGenerateArticleManageModuleImpl::eject(int taskId) {
    int j;
    soArticle* article;
    s32 removeId;
    for (int i = m_articles->size() - 1; i >= 0; i--) {
        if (m_articles->at(i) != NULL && (u32)taskId == (u32)m_articles->at(i)->getTaskId()) {
            article = m_articles->at(i);
            int count = m_observers->size();
            for (j = 0; j < count; j++) {
                s16 manageId = article->getArticleEventManageId();
                soArticleEventObserver& observer = m_observers->at(j);
                if (manageId != -1) {
                    removeId = observer.m_manageID;
                    if (manageId == removeId) {
                        if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                            soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                        }
                        observer.m_sendID = -1;
                        observer.m_manageID = -1;
                    }
                }
            }
            m_articles->erase(i);
            article->unlinkOwner(1);
        }
    }
}

// Weak in the original as well: the class's table is in another file.
inline void soArticleEventObserver::addObserver(short param1, s8 param2) {
    addObserverSub(param1, this, param2);
}

inline bool soGenerateArticleManageModuleImpl::isExistTaskId(int taskId) {
    for (int i = 0; i < m_articles->size(); i++) {
        if (m_articles->at(i) != NULL && (u32)taskId == (u32)m_articles->at(i)->getTaskId()) {
            return true;
        }
    }
    return false;
}

void soGenerateArticleManageModuleImpl::entry(soArticle* article) {
    m_articles->size();
    if (article->isNull() != true) {
        if (isExistTaskId(article->getTaskId()) != true) {
            article->linkOwner(1, m_moduleAccesser->m_stageObject->m_taskId);
            if (m_moduleAccesser->getLinkModule().searchNode(article->getTaskId()) != NULL) {
                m_articles->push(article);
                int count = m_observers->size();
                soArticleEventObserver* observer;
                for (int i = 0; i < count; i++) {
                    observer = &m_observers->at(i);
                    if (observer->m_manageID == -1) {
                        observer->addObserver(article->getArticleEventManageId(), -1);
                        return;
                    }
                }
            }
        }
    }
}

void soGenerateArticleManageModuleImpl::have(int articleId, int arg, int selector, int taskId) {
    if (isExist(articleId)) {
        if ((u32)taskId == (u32)-1) {
            taskId = m_moduleAccesser->m_stageObject->m_taskId;
        }
        soArrayVector<soArticle*, 24> articles;
        getArticleList(&articles, articleId, selector);
        for (int i = 0; i < articles.size(); i++) {
            articles.at(i)->have(taskId, arg, -1);
        }
    }
}

bool soGenerateArticleManageModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x15) {
        return false;
    }
    switch (acmd->getType()) {
    case 0:
    case 20: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int articleId = arg.getIntData();
        bool syncOwnerStatus = false;
        if (acmd->getArg(&arg, 1) == true && arg.getArgType() == 3) {
            syncOwnerStatus = arg.getBoolData();
        }
        if (acmd->getType() == 20 && !isGeneratable(articleId)) {
            return true;
        }
        soArticle* article = generate(articleId, NULL, syncOwnerStatus);
        if (!article->isNull()) {
            entry(article);
        }
        return true;
    }
    case 14: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        int linkNo = arg.getIntData();
        if (!acmd->getArg(&arg, 1)) {
            return true;
        }
        soArticle* article = m_moduleAccesser->getLinkModule().generateArticleLinkParents(linkNo, arg.getIntData(), m_moduleAccesser);
        if (!article->isNull()) {
            entry(article);
        }
        return true;
    }
    case 1:
    case 9: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0)) {
            return true;
        }
        int articleId = arg.getIntData();
        if (acmd->getType() == 9 && !isExist(articleId)) {
            return true;
        }
        int selector = 0;
        if (acmd->getArg(&arg, 1) == true) {
            selector = arg.getIntData();
        }
        shoot(articleId, selector, false);
        return true;
    }
    case 2: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        remove(arg.getIntData(), 0);
        return true;
    }
    case 3: {
        // HYPOTHESIS: without an argument the article id stays unset, as in the original.
        int articleId;
        acCmdArg arg;
        if (acmd->getArg(&arg, 0) == true) {
            if (arg.getArgType() == 0) {
                articleId = arg.getIntData();
            } else if (arg.getArgType() == 5) {
                articleId = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            }
        } else {
            return true;
        }
        removeExist(articleId, 0);
        return true;
    }
    case 4: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int articleId = arg.getIntData();
        int motionKind = 0;
        if (acmd->getArg(&arg, 1) == true) {
            if (arg.getArgType() == 0) {
                motionKind = arg.getIntData();
            } else if (arg.getArgType() == 5) {
                motionKind = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            }
        } else {
            return true;
        }
        bool flag = false;
        if (acmd->getArg(&arg, 2) == true && arg.getArgType() == 3) {
            flag = arg.getBoolData();
        }
        changeMotion(articleId, motionKind, flag);
        return true;
    }
    case 5: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& idArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& visibleArg = acGetCmdArg(args, 0);
        int selector = 0;
        acCmdArg arg;
        if (acmd->getArg(&arg, 2) == true) {
            selector = arg.getIntData();
        }
        setVisibilityWhole(idArg.getIntData(), visibleArg.getBoolData(), selector);
        return true;
    }
    case 16: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& idArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& motionArg = acGetCmdArg(args, 0);
        float value = 1.0f;
        if (acmd->getArgNum() >= 3) {
            acCmdArg arg;
            if (!acmd->getArg(&arg, 2)) {
                return true;
            }
            if (arg.getArgType() == 1) {
                value = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                value = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
        }
        int articleId = idArg.getIntData();
        int action = motionArg.getIntData();
        if (isExist(articleId)) {
            for (int i = 0; i < m_articles->size(); i++) {
                if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                    m_articles->at(i)->action(action, value);
                }
            }
        }
        return true;
    }
    case 6: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& idArg = acGetCmdArg(args, 0);
        if (idArg.getArgType() != 0) {
            return true;
        }
        acShiftCmdArg(args);
        const acCmdArg& situationArg = acGetCmdArg(args, 0);
        if (situationArg.getArgType() != 0) {
            return true;
        }
        setSituationKind(idArg.getIntData(), static_cast<SituationKind>(static_cast<u8>(situationArg.getIntData())));
        return true;
    }
    case 7:
    case 8: {
        // HYPOTHESIS: without the arguments the article id and the status stay unset, as in the original.
        int articleId;
        int statusKind;
        acCmdArg arg;
        if (acmd->getArg(&arg, 0) == true) {
            if (arg.getArgType() == 0) {
                articleId = arg.getIntData();
            } else if (arg.getArgType() == 5) {
                articleId = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            }
        } else {
            return true;
        }
        if (acmd->getType() == 8 && !isExist(articleId)) {
            return true;
        }
        if (acmd->getArg(&arg, 1) == true) {
            if (arg.getArgType() == 0) {
                statusKind = arg.getIntData();
            } else if (arg.getArgType() == 5) {
                statusKind = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            }
        } else {
            return true;
        }
        int selector = 0;
        acCmdArg selectorArg;
        if (acmd->getArg(&selectorArg, 2) == true) {
            selector = selectorArg.getIntData();
        }
        changeStatus(articleId, statusKind, selector);
        return true;
    }
    case 10: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int articleId = arg.getIntData();
        if (acmd->getType() == 8 && !isExist(articleId)) {
            return true;
        }
        int nodeId = -1;
        if (acmd->getArg(&arg, 1) == true) {
            nodeId = arg.getIntData();
        }
        int selector = 0;
        if (acmd->getArg(&arg, 2) == true) {
            selector = arg.getIntData();
        }
        have(articleId, nodeId, selector, -1);
        return true;
    }
    case 11: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int articleId = arg.getIntData();
        float frame = 0.0f;
        if (acmd->getArg(&arg, 1) == true) {
            if (arg.getArgType() == 1) {
                frame = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                frame = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            }
        } else {
            return true;
        }
        setFrame(articleId, frame);
        return true;
    }
    case 12: {
        acCmdArg arg;
        if (!acmd->getArg(&arg, 0) || arg.getArgType() != 0) {
            return true;
        }
        int articleId = arg.getIntData();
        float rate = 0.0f;
        if (acmd->getArg(&arg, 1) == true) {
            if (arg.getArgType() == 1) {
                rate = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                rate = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            }
        } else {
            return true;
        }
        setRate(articleId, rate);
        return true;
    }
    case 13: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg idArg = acGetCmdArg(args, 0);
        acCmdArg indexArg = acGetCmdArg(args, 1);
        int restNum = getGenerateRestNum(idArg.getIntData());
        moduleAccesser->getWorkManageModule().setInt(restNum, indexArg.getValueIndexData());
        return true;
    }
    case 15: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        const acCmdArg& idArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& visibleArg = acGetCmdArg(args, 0);
        acShiftCmdArg(args);
        const acCmdArg& indexArg = acGetCmdArg(args, 0);
        int articleId = idArg.getIntData();
        int visible = visibleArg.getIntData();
        int index = indexArg.getIntData();
        if (isExist(articleId)) {
            soArrayVector<soArticle*, 24> articles;
            getArticleList(&articles, articleId, 0);
            for (int i = 0; i < articles.size(); i++) {
                articles.at(i)->setVisibility(index, visible);
            }
        }
        return true;
    }
    case 17:
    case 18: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        if (acmd->getType() == 17) {
            set2nd(acGetCmdArg(args, 0).getIntData(), 1, 0);
        } else {
            set2nd(acGetCmdArg(args, 0).getIntData(), 0, 0);
        }
        return true;
    }
    case 19: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int articleId = acGetCmdArg(args, 0).getIntData();
        for (int i = 0; i < m_articles->size(); i++) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                m_articles->at(i)->updateLogAttackInfo();
            }
        }
        return true;
    }
    }
    return false;
}

bool soGenerateArticleManageModuleImpl::isObserv(char unk1) {
    return unk1 == 0x10;
}

bool soGenerateArticleManageModuleImpl::isGeneratable(int articleId) {
    if (articleId < m_mediator->getMediateNum()) {
        return m_mediator->isGeneratable(m_moduleAccesser, articleId);
    }
    if (m_dynamicMediator != NULL) {
        return m_dynamicMediator->isGeneratable(m_moduleAccesser, articleId);
    }
    return false;
}

int soGenerateArticleManageModuleImpl::getActiveNum(int articleId) {
    return m_mediator->getActiveNum(m_moduleAccesser, articleId);
}

int soGenerateArticleManageModuleImpl::getGenerateMaxNum(int articleId) {
    return m_mediator->getGenerateMaxNum(articleId);
}

int soGenerateArticleManageModuleImpl::getGenerateRestNum(int articleId) {
    return getGenerateMaxNum(articleId) - getActiveNum(articleId);
}

soArticle* soGenerateArticleManageModuleImpl::getArticle(int articleId) {
    for (int i = 0; i < m_articles->size(); i++) {
        if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
            return m_articles->at(i);
        }
    }
    return NULL;
}

soArticle* soGenerateArticleManageModuleImpl::getArticleFromNo(int articleId, int number) {
    int no = 0;
    for (int i = 0; i < m_articles->size(); i++) {
        if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
            if (number == no) {
                return m_articles->at(i);
            }
            no++;
        }
    }
    return NULL;
}

void soGenerateArticleManageModuleImpl::getArticleList(soArray<soArticle*>* articles, int articleId, int selector) {
    switch (selector) {
    case 0:
        for (int i = 0; i < m_articles->size(); i++) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                articles->push(m_articles->at(i));
            }
        }
        break;
    case 1:
        for (int i = 0; i < m_articles->size(); i++) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                articles->push(m_articles->at(i));
                break;
            }
        }
        break;
    case 2:
        for (int i = m_articles->size() - 1; i >= 0; i--) {
            if (m_articles->at(i) != NULL && articleId == m_articles->at(i)->getArticleId()) {
                articles->push(m_articles->at(i));
                break;
            }
        }
        break;
    }
}

void soGenerateArticleManageModuleImpl::notifyEventLink(soLinkEventArgs* eventInfo, soModuleAccesser* moduleAccesser, StageObject* stageObject, int unk4) {
    if (unk4 == 1 && eventInfo->m_eventKind == 0x3c) {
        eject(stageObject->m_taskId);
    }
}

void soGenerateArticleManageModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    int j;
    soArticle* article;
    s32 removeId;
    for (int i = 0; i < m_articles->size(); i++) {
        if (m_articles->at(i) != NULL) {
            soArticle* removed = m_articles->at(i);
            if (removed->isSyncOwnerStatus() == true) {
                article = m_articles->at(i);
                int count = m_observers->size();
                for (j = 0; j < count; j++) {
                    s16 manageId = article->getArticleEventManageId();
                    soArticleEventObserver& observer = m_observers->at(j);
                    if (manageId != -1) {
                        removeId = observer.m_manageID;
                        if (manageId == removeId) {
                            if (soEventSystem::getInstance()->getInstanceManager().isContain(removeId) == true) {
                                soEventSystem::getInstance()->getManager(observer.m_manageID)->eraseObserver(observer.m_unitID, observer.m_sendID);
                            }
                            observer.m_sendID = -1;
                            observer.m_manageID = -1;
                        }
                    }
                }
                m_articles->erase(i);
                article->unlinkOwner(1);
                removed->remove();
            }
        }
    }
}

void soGenerateArticleManageModuleImpl::setDynamicArticleMediator(soArticleMediator* mediator) {
    m_dynamicMediator = mediator;
}

void soGenerateArticleManageModuleImpl::setAutoRecycle(bool enabled) {
    m_mediator->setAutoRecycle(enabled);
    if (m_dynamicMediator != NULL) {
        m_dynamicMediator->setAutoRecycle(enabled);
    }
}
