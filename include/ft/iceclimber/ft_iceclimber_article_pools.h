#pragma once

// The articles Popo owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: the type names below the mediator's (the pool lists, levels and kind info follow the RTTI strings).

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <wn/popo/wn_popo_blizzard.h>
#include <wn/popo/wn_popo_ice_shot.h>
#include <wn/popo/wn_popo_ice_berg.h>
#include <wn/popo/wn_popo_rubber.h>
#include <wn/popo/wn_popo_ice_berg_wind.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id (0 Blizzard,
// 1 ice shots, 2 iceberg, 3 the rubber cord, 4 the iceberg's wind) over the kind info of Popo (category 0, his fighter kind).
typedef soKindInfoGeneric<0, Fighter_Popo> ftPopoArticleKindInfo;
typedef soInstancePoolInfo<wnPopoBlizzard, 3, wnInstanceHolder, soIntToType<0> > ftPopoBlizzardInfo;
typedef soInstancePoolInfo<wnPopoIceShot, 5, wnInstanceHolder, soIntToType<1> > ftPopoIceShotInfo;
typedef soInstancePoolInfo<wnPopoIceBerg, 1, wnInstanceHolder, soIntToType<2> > ftPopoIceBergInfo;
typedef soInstancePoolInfo<wnPopoRubber, 1, wnInstanceHolder, soIntToType<3> > ftPopoRubberInfo;
typedef soInstancePoolInfo<wnPopoIceBergWind, 1, wnInstanceHolder, soIntToType<4> > ftPopoIceBergWindInfo;
typedef soTypeList<ftPopoIceBergWindInfo, soTypeListNullType> ftPopoArticleList4;
typedef soTypeList<ftPopoRubberInfo, ftPopoArticleList4> ftPopoArticleList3;
typedef soTypeList<ftPopoIceBergInfo, ftPopoArticleList3> ftPopoArticleList2;
typedef soTypeList<ftPopoIceShotInfo, ftPopoArticleList2> ftPopoArticleList1;
typedef soTypeList<ftPopoBlizzardInfo, ftPopoArticleList1> ftPopoArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftPopoArticleList4, soInstancePool, soInstancePoolRoot, ftPopoArticleKindInfo, 4> ftPopoIceBergWindPool;
typedef soLineHierarchy<ftPopoArticleList3, soInstancePool, soInstancePoolRoot, ftPopoArticleKindInfo, 3> ftPopoRubberPool;
typedef soLineHierarchy<ftPopoArticleList2, soInstancePool, soInstancePoolRoot, ftPopoArticleKindInfo, 2> ftPopoIceBergPool;
typedef soLineHierarchy<ftPopoArticleList1, soInstancePool, soInstancePoolRoot, ftPopoArticleKindInfo, 1> ftPopoIceShotPool;
typedef soLineHierarchy<ftPopoArticleList, soInstancePool, soInstancePoolRoot, ftPopoArticleKindInfo, 0> ftPopoBlizzardPool;
typedef soInstancePool<ftPopoBlizzardInfo, ftPopoIceShotPool, ftPopoArticleKindInfo, 0> ftPopoBlizzardLevel;
typedef soInstancePool<ftPopoIceShotInfo, ftPopoIceBergPool, ftPopoArticleKindInfo, 1> ftPopoIceShotLevel;
typedef soInstancePool<ftPopoIceBergInfo, ftPopoRubberPool, ftPopoArticleKindInfo, 2> ftPopoIceBergLevel;
typedef soInstancePool<ftPopoRubberInfo, ftPopoIceBergWindPool, ftPopoArticleKindInfo, 3> ftPopoRubberLevel;
typedef soInstancePool<ftPopoIceBergWindInfo, soInstancePoolRoot, ftPopoArticleKindInfo, 4> ftPopoIceBergWindLevel;

// Popo founds his articles and shoots the ice shots himself; the iceberg founds its wind.
class ftPopo;
typedef soArticleMediatorAssignmentInfo<ftPopo, soArticleMediatorAssignmentNull> ftPopoArticleAssignment;
typedef soTypeList<ftPopoArticleAssignment,
    soTypeList<soArticleMediatorAssignmentInfo<ftPopo, ftPopo>,
    soTypeList<ftPopoArticleAssignment,
    soTypeList<ftPopoArticleAssignment,
    soTypeList<soArticleMediatorAssignmentInfo<wnPopoIceBerg, soArticleMediatorAssignmentNull>,
    soTypeListNullType> > > > > ftPopoArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// Popo's mediator is the form of the class template for his article list.
// BYTES: it stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftPopoArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftPopoBlizzardPool m_pools;
private:
    u8 m_autoRecycle;
public:
    soArticleMediatorImpl(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~soArticleMediatorImpl() { }
    // Declared in the order of their code (the vtable order comes from the bases).
    // BYTES, link order: member templates; MWCC emits the pools' weak lookups innermost level first through them.
    template <class Pool>
    bool isGeneratableSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotIsGeneratable<Pool>(this, slot, level);
    }
    template <class Pool>
    s32 getActiveNumSlot(const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotActiveNum<Pool, wnArticleSlotCounter>(this, slot, level);
    }
    template <class W>
    bool shootSlot(soArticle* article, const soIntToType<0>& slot, const soIntToType<0>& level) {
        return wnArticleSlotShoot<W>(article, slot, level);
    }
    // The ice shots have a shoot assignment (Popo): the mediator fires the shot itself.
    bool shootSlotIceShot(soArticle* article, const soIntToType<0>&, const soIntToType<0>&) {
        dynamic_cast<wnPopoIceShot&>(*article).shoot();
        return false;
    }
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
};
typedef soArticleMediatorImpl<ftPopoArticleList, ftPopoArticleAssignmentList, ftPopoArticleKindInfo, soTypeListNullType>
    ftPopoArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftPopoArticleMediator, 5> ftPopoArticleManageModuleBuilder;
static_assert(sizeof(ftPopoArticleManageModuleBuilder) == 0x17ACC, "Popo article manage builder layout is wrong!");
