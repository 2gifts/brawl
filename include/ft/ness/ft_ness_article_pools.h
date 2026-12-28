#pragma once

// The articles Ness owns and the mediator that hands them out: PK Flash, PK Fire (two flames), PK Thunder (two heads), PK
// Starstorm (sixteen stars), the Yo-Yo and its head. The pools are chained base first, the last article at the lowest offset
// (see include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <ft/ness/ft_ness_event_units.h>

// The three-status builder of the Yo-Yo and its head: in this unit its uniq process selection is the singleton null holder
// (the out-of-line holder destructor's name), while the one-status articles keep the plain null array.
#ifndef WN_NESS_YOYO_PROC_VECTOR
#define WN_NESS_YOYO_PROC_VECTOR // the process vector of wn/ness/wn_ness_yoyo.h, declared before the builder names it
WN_STATUS_PROC_VECTOR_ARG_CTOR(3);
#endif
template <typename GeneralWorkConfig, typename TransitionConfig>
class soStatusModuleBuilder<wnStatusModuleBuildConfig<3, GeneralWorkConfig, 3, TransitionConfig> > {
    soArrayContractibleTable<const soStatusData> m_statusTable;
    soGeneralWorkBuilder<GeneralWorkConfig> m_generalWorkBuilder;
    soTransitionModuleBuilder<TransitionConfig> m_transitionBuilder;
    soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, 3>, soSingletonHolder<soArrayNull<soStatusUniqProcess*> > > m_uniqProcs;
    soArrayQueueImpl<soArrayVector<s32, 1> > m_changeRequests;
    soStatusModuleImpl m_module;
    u32 unkEB4;
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* statusData, void* preCheckData) :
        m_statusTable(statusData, 3),
        m_generalWorkBuilder(),
        m_transitionBuilder(),
        m_uniqProcs(),
        m_changeRequests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)m_uniqProcs.get(), m_generalWorkBuilder.getModule(),
                 m_transitionBuilder.getModule(), &m_changeRequests, preCheckData, 3, 1) { }
    soStatusModule* getModule() { return &m_module; }
};

// The PK Flash's four-entry process vector is a sora_melee instance here too (its teardown calls the destructor out of line).
SO_DECLARE_STATUS_PROC_VECTOR(4, (s32));

#include <wn/ness/wn_ness_pkflash.h>
#include <wn/ness/wn_ness_pk_fire.h>
#include <wn/ness/wn_ness_pk_thunder.h>
#include <wn/ness/wn_ness_pk_star_storm.h>
#include <wn/ness/wn_ness_yoyo.h>
#include <wn/ness/wn_ness_yoyo_head.h>
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Ness> ftNessArticleKindInfo;
typedef soInstancePoolInfo<wnNessPKFlash, 1, wnInstanceHolder, soIntToType<0> > ftNessFlashInfo;
typedef soInstancePoolInfo<wnNessPKFire, 2, wnInstanceHolder, soIntToType<1> > ftNessFireInfo;
typedef soInstancePoolInfo<wnNessPKThunder, 2, wnInstanceHolder, soIntToType<2> > ftNessThunderInfo;
typedef soInstancePoolInfo<wnNessPKStarStorm, 16, wnInstanceHolder, soIntToType<3> > ftNessStarStormInfo;
typedef soInstancePoolInfo<wnNessYoyo, 1, wnInstanceHolder, soIntToType<4> > ftNessYoyoInfo;
typedef soInstancePoolInfo<wnNessYoyoHead, 1, wnInstanceHolder, soIntToType<5> > ftNessYoyoHeadInfo;
typedef soTypeList<ftNessYoyoHeadInfo, soTypeListNullType> ftNessArticleList5;
typedef soTypeList<ftNessYoyoInfo, ftNessArticleList5> ftNessArticleList4;
typedef soTypeList<ftNessStarStormInfo, ftNessArticleList4> ftNessArticleList3;
typedef soTypeList<ftNessThunderInfo, ftNessArticleList3> ftNessArticleList2;
typedef soTypeList<ftNessFireInfo, ftNessArticleList2> ftNessArticleList1;
typedef soTypeList<ftNessFlashInfo, ftNessArticleList1> ftNessArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftNessArticleList5, soInstancePool, soInstancePoolRoot, ftNessArticleKindInfo, 5> ftNessYoyoHeadPool;
typedef soLineHierarchy<ftNessArticleList4, soInstancePool, soInstancePoolRoot, ftNessArticleKindInfo, 4> ftNessYoyoPool;
typedef soLineHierarchy<ftNessArticleList3, soInstancePool, soInstancePoolRoot, ftNessArticleKindInfo, 3> ftNessStarStormPool;
typedef soLineHierarchy<ftNessArticleList2, soInstancePool, soInstancePoolRoot, ftNessArticleKindInfo, 2> ftNessThunderPool;
typedef soLineHierarchy<ftNessArticleList1, soInstancePool, soInstancePoolRoot, ftNessArticleKindInfo, 1> ftNessFirePool;
typedef soLineHierarchy<ftNessArticleList, soInstancePool, soInstancePoolRoot, ftNessArticleKindInfo, 0> ftNessFlashPool;
typedef soInstancePool<ftNessFlashInfo, ftNessFirePool, ftNessArticleKindInfo, 0> ftNessFlashLevel;
typedef soInstancePool<ftNessFireInfo, ftNessThunderPool, ftNessArticleKindInfo, 1> ftNessFireLevel;
typedef soInstancePool<ftNessThunderInfo, ftNessStarStormPool, ftNessArticleKindInfo, 2> ftNessThunderLevel;
typedef soInstancePool<ftNessStarStormInfo, ftNessYoyoPool, ftNessArticleKindInfo, 3> ftNessStarStormLevel;
typedef soInstancePool<ftNessYoyoInfo, ftNessYoyoHeadPool, ftNessArticleKindInfo, 4> ftNessYoyoLevel;
typedef soInstancePool<ftNessYoyoHeadInfo, soInstancePoolRoot, ftNessArticleKindInfo, 5> ftNessYoyoHeadLevel;

// The founders of the slots, from the RTTI string: PK Flash is also shot by the fighter.
class ftNess;
typedef soArticleMediatorAssignmentInfo<ftNess, soArticleMediatorAssignmentNull> ftNessArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftNess, ftNess> ftNessArticleAssignmentShoot;
typedef soTypeList<ftNessArticleAssignmentShoot, soTypeList<ftNessArticleAssignment, soTypeList<ftNessArticleAssignment,
    soTypeList<ftNessArticleAssignment, soTypeList<ftNessArticleAssignment, soTypeList<ftNessArticleAssignment,
    soTypeListNullType> > > > > > ftNessArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftNessArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftNessFlashPool m_pools;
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
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
};
typedef soArticleMediatorImpl<ftNessArticleList, ftNessArticleAssignmentList, ftNessArticleKindInfo, soTypeListNullType>
    ftNessArticleMediator;

// The lists of the module hold five entries although the mediator knows six articles. They live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftNessArticleMediator, 5> ftNessArticleManageModuleBuilder;
static_assert(sizeof(ftNessArticleManageModuleBuilder) == 0x42A0C, "Ness article manage builder layout is wrong!");
