#pragma once

// The articles Sonic owns and the mediator that hands them out: the spring (article 0) and Super Sonic (article 1). The pools
// are chained base first, the last article at the lowest offset (see include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it
#ifdef FT_SONIC_FULL_ARTICLES
// Full article types let the fighter own their pools and teardown. Each article needs its own unit configuration.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_WEAPON_BUILDER_CTOR_EXTERN
#define WN_ANIMCMD_UNIT5_SELECT
#define WN_STATUS_PROC_VECTOR_BOTH_CTORS
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#include <wn/wn_module_accesser_builder.h>
#define MT_VEC2F_CTOR_NOINLINE
#define MT_VEC3F_FROM_VEC2_CTOR_NOINLINE
#define MT_VEC3F_CTOR_NOINLINE
#define SO_EVENT_OBSERVER_CTOR_EXTERN
#define SO_GIMMICK_EVENT_OBSERVER_INLINE
WN_STATUS_PROC_VECTOR_DEFAULT_CTOR(4);
#define WN_STATUS_PROC_VECTOR_4_DECLARED
FT_DOL_ARRAY_VECTOR(soAreaContactLog, 4);
#include <wn/sonic/wn_sonic_gimmick_jump.h>
#undef SO_EVENT_OBSERVER_CTOR_EXTERN
#undef SO_GIMMICK_EVENT_OBSERVER_INLINE
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#include <wn/sonic/wn_sonic_super_sonic.h>
#ifndef FT_SONIC_LINK_FORM
#undef FT_REL_LINK_EXTERN // the fighter itself instantiates the queue destructor
#endif
#else
#include <wn/sonic/wn_sonic_gimmick_jump.h>
#include <wn/sonic/wn_sonic_super_sonic.h>
#endif

#ifdef FT_SONIC_LINK_FORM
// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Sonic> ftSonicArticleKindInfo;
typedef soInstancePoolInfo<wnSonicGimmickJump, 1, wnInstanceHolder, soIntToType<0> > ftSonicGimmickJumpInfo;
typedef soInstancePoolInfo<wnSonicSuperSonic, 1, wnInstanceHolder, soIntToType<1> > ftSonicSuperSonicInfo;
typedef soTypeList<ftSonicSuperSonicInfo, soTypeListNullType> ftSonicArticleList1;
typedef soTypeList<ftSonicGimmickJumpInfo, ftSonicArticleList1> ftSonicArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftSonicArticleList1, soInstancePool, soInstancePoolRoot, ftSonicArticleKindInfo, 1> ftSonicSuperSonicPool;
typedef soLineHierarchy<ftSonicArticleList, soInstancePool, soInstancePoolRoot, ftSonicArticleKindInfo, 0> ftSonicGimmickJumpPool;
typedef soInstancePool<ftSonicGimmickJumpInfo, ftSonicSuperSonicPool, ftSonicArticleKindInfo, 0> ftSonicGimmickJumpLevel;
typedef soInstancePool<ftSonicSuperSonicInfo, soInstancePoolRoot, ftSonicArticleKindInfo, 1> ftSonicSuperSonicLevel;

// The founders of the slots, from the RTTI string: the fighter shoots the spring itself.
class ftSonic;
typedef soArticleMediatorAssignmentInfo<ftSonic, ftSonic> ftSonicArticleAssignmentShoot;
typedef soArticleMediatorAssignmentInfo<ftSonic, soArticleMediatorAssignmentNull> ftSonicArticleAssignment;
typedef soTypeList<ftSonicArticleAssignmentShoot, soTypeList<ftSonicArticleAssignment, soTypeListNullType> > ftSonicArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftSonicArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftSonicGimmickJumpPool m_pools;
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
typedef soArticleMediatorImpl<ftSonicArticleList, ftSonicArticleAssignmentList, ftSonicArticleKindInfo, soTypeListNullType>
    ftSonicArticleMediator;

#else
typedef wnArticleHierarchy<wnSonicSuperSonic, 1, soInstancePoolRoot> ftSonicSuperSonicPool;
typedef wnArticleHierarchy<wnSonicGimmickJump, 1, ftSonicSuperSonicPool> ftSonicGimmickJumpPool;

class ftSonicArticleMediator : public soArticleMediator {
    ftSonicGimmickJumpPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftSonicArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftSonicArticleMediator();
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

typedef wnArticleManageModuleBuilder<ftSonicArticleMediator, 5> ftSonicArticleManageModuleBuilder;
static_assert(sizeof(ftSonicArticleManageModuleBuilder) == 0x4FFC, "Sonic article manage builder layout is wrong!");
