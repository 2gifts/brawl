#pragma once

// The articles Donkey owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// Full article types let the fighter own their pools and teardown.
#define WN_STATUS_PROC_VECTOR2_DEFAULT_CTOR
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
// The barrel conga uses five model observers; its teardown calls sora_melee's event unit teardown out of line (the
// same declaration as wn/wn_simple_builder.h and ft_ganon_article_pools.h).
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <wn/donkey/wn_donkey_barrel_conga.h>
#include <wn/donkey/wn_donkey_sound_effect.h>

#ifdef FT_DONKEY_LINK_FORM
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Donkey> ftDonkeyArticleKindInfo;
typedef soInstancePoolInfo<wnDonkeyBarrelConga, 1, wnInstanceHolder, soIntToType<0> > ftDonkeyBarrelCongaInfo;
typedef soInstancePoolInfo<wnDonkeySoundEffect, 4, wnInstanceHolder, soIntToType<1> > ftDonkeySoundEffectInfo;
typedef soTypeList<ftDonkeySoundEffectInfo, soTypeListNullType> ftDonkeyArticleList1;
typedef soTypeList<ftDonkeyBarrelCongaInfo, ftDonkeyArticleList1> ftDonkeyArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftDonkeyArticleList1, soInstancePool, soInstancePoolRoot, ftDonkeyArticleKindInfo, 1> ftDonkeySoundEffectPool;
typedef soLineHierarchy<ftDonkeyArticleList, soInstancePool, soInstancePoolRoot, ftDonkeyArticleKindInfo, 0> ftDonkeyBarrelCongaPool;
typedef soInstancePool<ftDonkeyBarrelCongaInfo, ftDonkeySoundEffectPool, ftDonkeyArticleKindInfo, 0> ftDonkeyBarrelCongaLevel;
typedef soInstancePool<ftDonkeySoundEffectInfo, soInstancePoolRoot, ftDonkeyArticleKindInfo, 1> ftDonkeySoundEffectLevel;

// The founders of the slots, from the RTTI string: the fighter starts both.
class ftDonkey;
typedef soArticleMediatorAssignmentInfo<ftDonkey, soArticleMediatorAssignmentNull> ftDonkeyArticleAssignment;
typedef soTypeList<ftDonkeyArticleAssignment, soTypeList<ftDonkeyArticleAssignment, soTypeListNullType> > ftDonkeyArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftDonkeyArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftDonkeyBarrelCongaPool m_pools;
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
typedef soArticleMediatorImpl<ftDonkeyArticleList, ftDonkeyArticleAssignmentList, ftDonkeyArticleKindInfo, soTypeListNullType>
    ftDonkeyArticleMediator;

#else
typedef wnArticleHierarchy<wnDonkeySoundEffect, 4, soInstancePoolRoot> ftDonkeySoundEffectPool;
typedef wnArticleHierarchy<wnDonkeyBarrelConga, 1, ftDonkeySoundEffectPool> ftDonkeyBarrelCongaPool;

class ftDonkeyArticleMediator : public soArticleMediator {
    ftDonkeyBarrelCongaPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftDonkeyArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftDonkeyArticleMediator();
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

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftDonkeyArticleMediator, 5> ftDonkeyArticleManageModuleBuilder;
static_assert(sizeof(ftDonkeyArticleManageModuleBuilder) == 0xA0B0, "Donkey article manage builder layout is wrong!");
