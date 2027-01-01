// MATCH-ONLY: the holder's article base constructor inlines the presenter lookup.
#define SO_ARTICLE_CTOR_DEFAULT_NULLABLE
#define SO_PRESENTER_CTOR_PARAM_ID
#define SO_PRESENTER_CTOR_PARAM_ID_S16
#define YK_STAGE_FULL
#define WN_ARTICLE_ANIMCMD_INT
#define SO_ARTICLE_DTOR_INLINE // the holder emits the article base destructor as a weak copy
#define WN_WEAPON_BUILDER
// The holder unit owns soArticle's empty action and intrudeLogAttackInfo; wnemSimple's vtable points at the same copies.
#define SO_ARTICLE_EMPTY_ACTION_OUT_OF_LINE
#define FT_MODULE_BUILDER
#define WN_EM_SIMPLE_UNIT
#define FT_REL_LINK_EXTERN
#define SO_INSTANCE_MANAGER_FULL_PROPERTY_DTOR_OUT_OF_LINE

#include <wn/wn_module_accesser_builder.h>
#include <em/em_weapon_manager.h>
#include <wn/wn_em_simple.h>
#include <wn/wn_em_sw_holder.h>
#include <em/wnem/wn_em_heap_module_impl.h>
#include <so/so_singleton_concrete.h>

// HYPOTHESIS: the presenter ids of the article base (manage id -1, unit id 0xB) are constants of the holder; the second
// constructor argument is not used.
wnemSwHolder::wnemSwHolder(s32 articleId, s16 manageId, const soArticleConstructInfo& info, const wnemDummy_Param* param) :
    soArticle(-1, 0xB), m_weapon(NULL), m_articleId(articleId) { }

wnemSwHolder::~wnemSwHolder() { }

// Takes a wnemSimple from the weapon pool and starts it with the shot.
void wnemSwHolder::active(Vec3f* pos, float lr, int team, int p10, int founderTaskId, int resourceId, wnemSimple_Data* work,
                          float speed, bool flag, u32 life) {
    if (m_weapon == NULL) {
        wnemSimple* wnem = static_cast<wnemSimple*>(emWeaponManager::getInstance()->getObject(true));
        if (wnem != NULL) {
            emWeaponManager::getInstance()->activateObject(wnem, founderTaskId, resourceId, work, 0, pos, lr, team, speed,
                                                          p10, flag, life, -1);
            wnem->m_holder = this;
            wnem->m_isFromPool = true;
            m_isActive = true;
            m_weapon = wnem;
        }
    }
}

void wnemSwHolder::deactivate() {
    if (m_weapon != NULL) {
        m_weapon->m_holder = NULL;
        m_weapon = NULL;
    }
    m_isActive = false;
}

s16 wnemSwHolder::getArticleEventManageId() {
    if (m_weapon != NULL) {
        return m_weapon->getArticleEventManageId();
    }
    return -1;
}

void wnemSwHolder::linkOwner(int ownerId, int p2) {
    if (m_weapon != NULL) {
        m_weapon->linkOwner(ownerId, p2);
    }
}

void wnemSwHolder::unlinkOwner(int ownerId) {
    if (m_weapon != NULL) {
        m_weapon->unlinkOwner(ownerId);
    }
}

void wnemSwHolder::have(int, int, int) { }

bool wnemSwHolder::isConstraint(bool unk) {
    if (m_weapon != NULL) {
        return m_weapon->isConstraint(unk);
    }
    return false;
}

void wnemSwHolder::setAttackPowerMulPattern(float) { }

float wnemSwHolder::getActiveGlobalFrame() {
    return -1.0f;
}

void soArticle::intrudeLogAttackInfo() { }

void wnemSwHolder::updateLogAttackInfo() { }

soLogAttackInfo wnemSwHolder::getLogAttackInfo() const {
    return soLogAttackInfo(0, 0);
}

void wnemSwHolder::setLogAttackInfo(soLogAttackInfo*) { }

u32 wnemSwHolder::getFounderTaskId() {
    return -1;
}

int wnemSwHolder::getOwnerDeactiveTreatType() {
    return 0;
}

void wnemSwHolder::deactivateDescendantForce() { }

void wnemSwHolder::setSituationKind(SituationKind) { }

void soArticle::action(int, float) { }

void wnemSwHolder::set2nd(u8) { }

void wnemSwHolder::setVisibility(int, int) { }

void wnemSwHolder::setVisibilityWhole(bool) { }

void wnemSwHolder::changeStatus(int) { }

void wnemSwHolder::setRate(float) { }

void wnemSwHolder::setFrame(float) { }

bool wnemSwHolder::isActive() {
    return m_isActive;
}

void wnemSwHolder::deactivateArticle() {
    deactivate();
}

bool wnemSwHolder::isActiveArticle() {
    return isActive();
}

void wnemSwHolder::setSyncOwnerStatus(bool) { }

bool wnemSwHolder::isSyncOwnerStatus() {
    return false;
}

int wnemSwHolder::getTaskId() {
    return m_weapon->m_taskId;
}

int wnemSwHolder::getArticleId() {
    return m_articleId;
}

void wnemSwHolder::remove() {
    deactivate();
}
