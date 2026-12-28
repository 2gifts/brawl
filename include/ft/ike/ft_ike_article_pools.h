#pragma once

// The articles Ike owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec3f;
struct wnIkeSwordData;

// Ike's sword (wn/ike/wn_ike_sword.h). Opaque shell: the full class is a weapon builder that cannot coexist with this unit.
// The weapon builder base is a class of its own: the casts to the article emit the type information of the whole chain.
class wnIkeSwordModuleAccesserBuildConfig;
template <typename T> class wnWeaponBuilder;
template <>
class wnWeaponBuilder<wnIkeSwordModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x2300 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnIkeSword : public wnWeaponBuilder<wnIkeSwordModuleAccesserBuildConfig> {
public:
    wnIkeSword(s32 articleId, const wnArticleBuildInfo& info, const wnIkeSwordData* data);
    void toShoot(Vec3f* start, float lr, Vec3f* mid, Vec3f* end, int frames, float angle);
    virtual ~wnIkeSword();
    void activate(int founderTaskId, int resourceId, int team, Vec3f* position, float lr, int situationKind, bool followUp, bool unk);
};
static_assert(sizeof(wnIkeSword) == 0x2300, "wnIkeSword layout is wrong!");

#ifdef FT_IKE_LINK_FORM
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)

// The pool and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Ike> ftIkeArticleKindInfo;
typedef soInstancePoolInfo<wnIkeSword, 1, wnInstanceHolder, soIntToType<0> > ftIkeSwordInfo;
typedef soTypeList<ftIkeSwordInfo, soTypeListNullType> ftIkeArticleList;

// The hierarchy below the level and the level itself.
typedef soLineHierarchy<ftIkeArticleList, soInstancePool, soInstancePoolRoot, ftIkeArticleKindInfo, 0> ftIkeSwordPool;
typedef soInstancePool<ftIkeSwordInfo, soInstancePoolRoot, ftIkeArticleKindInfo, 0> ftIkeSwordLevel;

// HYPOTHESIS: the fighter starts and shoots the sword.
class ftIke;
typedef soArticleMediatorAssignmentInfo<ftIke, ftIke> ftIkeArticleAssignmentShoot;
typedef soTypeList<ftIkeArticleAssignmentShoot, soTypeListNullType> ftIkeArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftIkeArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftIkeSwordPool m_pools;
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
    virtual soArticle* generate(s32 articleId, soModuleAccesser* acc);
    virtual bool isGeneratable(soModuleAccesser* acc, s32 articleId);
    virtual s32 getActiveNum(soModuleAccesser* acc, s32 articleId);
    virtual s32 getGenerateMaxNum(s32 articleId);
    virtual bool shoot(soModuleAccesser* acc, soArticle* article);
    virtual void deactivate();
    virtual s32 getMediateNum();
    virtual void setAutoRecycle(bool enabled);
};
typedef soArticleMediatorImpl<ftIkeArticleList, ftIkeArticleAssignmentList, ftIkeArticleKindInfo, soTypeListNullType>
    ftIkeArticleMediator;

#else
typedef wnArticleHierarchy<wnIkeSword, 1, soInstancePoolRoot> ftIkeSwordPool;

class ftIkeArticleMediator : public soArticleMediator {
    ftIkeSwordPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftIkeArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftIkeArticleMediator();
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
FT_DOL_ARRAY_VECTOR(soArticle*, 1);

typedef wnArticleManageModuleBuilder<ftIkeArticleMediator, 1> ftIkeArticleManageModuleBuilder;
static_assert(sizeof(ftIkeArticleManageModuleBuilder) == 0x2384, "Ike article manage builder layout is wrong!");
