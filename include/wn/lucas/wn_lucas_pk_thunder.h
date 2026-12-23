#pragma once

// Lucas's PK Thunder (article kind 79): the head of the lightning bolt that Lucas steers. It owns a chain of six trailing
// bolts (wnLucasPKThunderChild, article kind 105) that it generates one after the other while it flies.
// HYPOTHESIS: all field names; offsets follow the native code.

#include <wn/lucas/wn_lucas_pk_thunder_child.h>
#include <so/controller/so_controller_module_link_ref.h>
#include <wn/wn_article_pool.h>
#include <ft/builder/ft_dol_instances.h>

// The parameter block of the bolt: five floats (ids 4000..).
struct wnLucasPKThunderParam {
    s32 unk0;              // the one int parameter (id 24000)
    float m_speed;         // +4: speed of the head
    float m_startAngleMul; // +8: factor of the angle (degrees) the head starts with
    float m_aimTolerance;  // +0xC: distance to the aim on both axes below which the head stops steering
    float m_turnRate;      // +0x10: degrees per frame the head can turn
};

// The static data block of the article (read by its wnModuleAccesserBuildData). HYPOTHESIS: layout of the untouched part.
struct wnLucasPKThunderData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnLucasPKThunderParam* m_param; // +0x34
};

// Unlike Ness's (five floats), Lucas's accesser has four floats and one int: the map names the int query of
// wnExtendParamAccesser<3999,4,23999,1,0,0> in this REL, and the constructor stores the int pointer after the float table.
class wnLucasPKThunderParamAccesser : public wnExtendParamAccesser<3999, 4, 23999, 1, 0, 0> {
public:
    wnLucasPKThunderParamAccesser(const wnLucasPKThunderParam* param) : wnExtendParamAccesser<3999, 4, 23999, 1, 0, 0>(79) {
        m_floats[0] = &param->m_speed;
        m_floats[1] = &param->m_startAngleMul;
        m_floats[2] = &param->m_aimTolerance;
        m_floats[3] = &param->m_turnRate;
        m_ints[0] = &param->unk0;
    }
    virtual ~wnLucasPKThunderParamAccesser() { }
};

// The mediator with the pool of the six trailing bolts.
#ifdef WN_LUCAS_PK_THUNDER_LAZY_POOLS
// Under the template names of the original (wn/wn_article_pool_lazy.h), read from the RTTI name strings of the unit:
// soArticleMediatorImpl<soTypeList<soInstancePoolInfo<wnLucasPKThunderChild, 6, wnInstanceHolder, soIntToType<0>>, ...>,
// soTypeList<soArticleMediatorAssignmentInfo<wnLucasPKThunder, ...>, ...>, soKindInfoGeneric<2, 79>, soTypeListNullType>.
class wnLucasPKThunder;
#include <wn/wn_article_pool_lazy.h>
WN_ARTICLE_POOL_LAZY(wnLucasPKThunderLazy, wnLucasPKThunderChild, 6, wnLucasPKThunder, 79);
#ifdef WN_ARTICLE_POOL_LAZY_SUB_DTORS_INLINE // the fighter unit expands the pool teardown (wn/wn_article_pool_lazy.h)
inline soInstancePoolSub<soInstancePoolInfo<wnLucasPKThunderChild, 1, wnInstanceHolder, soIntToType<0> >, wnLucasPKThunderLazyKindInfo>::~soInstancePoolSub() { }
#endif
typedef wnLucasPKThunderLazyMediator wnLucasPKThunderMediator;
#else
typedef wnArticleHierarchy<wnLucasPKThunderChild, 6, soInstancePoolRoot> wnLucasPKThunderChildPool;
// The hierarchy emits its destructor first so that it can inline the (implicit) one of the pool.
template wnArticleHierarchy<wnLucasPKThunderChild, 6, soInstancePoolRoot>::~wnArticleHierarchy();
class wnLucasPKThunderMediator : public soArticleMediator {
    wnLucasPKThunderChildPool m_pools;
    u8 m_autoRecycle;
    WN_ARTICLE_SLOT_FRIENDS
public:
    wnLucasPKThunderMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~wnLucasPKThunderMediator();
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
    virtual void deactivate();
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
};

#endif

// The list of the articles of the module lives in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 6);

typedef wnArticleManageModuleBuilder<wnLucasPKThunderMediator, 6> wnLucasPKThunderArticleManageModuleBuilder;

class wnLucasPKThunderModuleAccesserBuildConfig : public wnLucasPKThunderChildModuleAccesserBuildConfig {
public:
    typedef soGroundModuleBuildConfig<1, soGroundModuleImpl> GroundModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef wnControllerModuleBuildConfig<soControllerModuleLinkRef, 0, 0> ControllerModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<1, soGeneralWorkBuildConfig<4, 2, 1>, 1, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnLucasPKThunderArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
};

class wnLucasPKThunder : public wnWeaponBuilder<wnLucasPKThunderModuleAccesserBuildConfig> {
public:
    const wnLucasPKThunderParam* m_param;          // +0xDDD0
    wnLucasPKThunderParamAccesser m_paramAccesser; // +0xDDD4
    wnLucasPKThunder(s32 articleId, const wnArticleBuildInfo& info, const wnLucasPKThunderData* data);
    virtual ~wnLucasPKThunder() { }
    void activate(int founderTaskId, int team, Vec3f* pos, float lr);
    virtual bool reflect();
    virtual bool notifyEventCollisionAttackCheck(u32 flags);
    // The activator of the bolts the mediator hands out.
    static bool activeArticle(wnLucasPKThunderChild* weapon, soModuleAccesser* acc);
};
