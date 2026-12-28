#pragma once

// The articles Lucas owns and the mediator that hands them out: PK Flash, PK Fire (two bolts), PK Thunder (two heads), PK
// Starstorm (sixteen stars) and the Rope Snake. The pools are chained base first, the last article at the lowest offset
// (see include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it
#ifndef FT_LUCAS_ARTICLES_FULL
#include <wn/lucas/wn_lucas_pk_flash.h>
#endif

// The fighter unit only builds the articles into its pools; their definitions live in the article units (see
// src/mo_fighter/ft_lucas/wn_lucas_*.cpp). Like R.O.B.'s pools this header declares them as opaque shells of the right size,
// so the native-builder macros of the article units do not leak into the fighter unit.
#ifdef FT_LUCAS_ARTICLES_FULL // the weak article destructors of the unit need the whole classes
// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <ft/ness/ft_ness_event_units.h>
#include <wn/lucas/wn_lucas_pkflash.h>
#include <wn/lucas/wn_lucas_pk_fire.h>
#include <wn/lucas/wn_lucas_pk_thunder.h>
#include <wn/lucas/wn_lucas_pk_star_storm.h>
#include <wn/lucas/wn_lucas_himohebi.h>
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)
#else
struct wnLucasPKFireData;
struct wnLucasPKThunderData;
struct wnLucasPKStarStormData;
struct wnLucasHimohebiData;
class Vec2f;
class Vec3f;

class wnLucasPKFire : public Weapon {
    u8 m_unreconstructed[0x2408 - sizeof(Weapon)];
public:
    wnLucasPKFire(s32 articleId, const wnArticleBuildInfo& info, const wnLucasPKFireData* data);
    virtual ~wnLucasPKFire();
    void activate(int founderTaskId, int team, Vec3f* pos, Vec2f* speed, float lr, float rot);
};
static_assert(sizeof(wnLucasPKFire) == 0x2408, "PK Fire layout is wrong!");

class wnLucasPKThunder : public Weapon {
    u8 m_unreconstructed[0xDE10 - sizeof(Weapon)];
public:
    wnLucasPKThunder(s32 articleId, const wnArticleBuildInfo& info, const wnLucasPKThunderData* data);
    virtual ~wnLucasPKThunder();
    void activate(int founderTaskId, int team, Vec3f* pos, float lr);
};
static_assert(sizeof(wnLucasPKThunder) == 0xDE10, "PK Thunder layout is wrong!");

class wnLucasPKStarStorm : public Weapon {
    u8 m_unreconstructed[0x1C10 - sizeof(Weapon)];
public:
    wnLucasPKStarStorm(s32 articleId, const wnArticleBuildInfo& info, const wnLucasPKStarStormData* data);
    virtual ~wnLucasPKStarStorm();
    void activate(int founderTaskId, int team, Vec3f* pos, float lr);
};
static_assert(sizeof(wnLucasPKStarStorm) == 0x1C10, "PK Starstorm layout is wrong!");

class wnLucasHimohebi : public Weapon {
    u8 m_unreconstructed[0x2104 - sizeof(Weapon)];
public:
    wnLucasHimohebi(s32 articleId, const wnArticleBuildInfo& info, const wnLucasHimohebiData* data);
    virtual ~wnLucasHimohebi();
    void activate(int founderTaskId, int kind, int team, float lr, int attach, int plain);
};
static_assert(sizeof(wnLucasHimohebi) == 0x2104, "Rope Snake layout is wrong!");

#endif

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Lucas> ftLucasArticleKindInfo;
typedef soInstancePoolInfo<wnLucasPKFlash, 1, wnInstanceHolder, soIntToType<0> > ftLucasFlashInfo;
typedef soInstancePoolInfo<wnLucasPKFire, 2, wnInstanceHolder, soIntToType<1> > ftLucasFireInfo;
typedef soInstancePoolInfo<wnLucasPKThunder, 2, wnInstanceHolder, soIntToType<2> > ftLucasThunderInfo;
typedef soInstancePoolInfo<wnLucasPKStarStorm, 16, wnInstanceHolder, soIntToType<3> > ftLucasStarStormInfo;
typedef soInstancePoolInfo<wnLucasHimohebi, 1, wnInstanceHolder, soIntToType<4> > ftLucasHimohebiInfo;
typedef soTypeList<ftLucasHimohebiInfo, soTypeListNullType> ftLucasArticleList4;
typedef soTypeList<ftLucasStarStormInfo, ftLucasArticleList4> ftLucasArticleList3;
typedef soTypeList<ftLucasThunderInfo, ftLucasArticleList3> ftLucasArticleList2;
typedef soTypeList<ftLucasFireInfo, ftLucasArticleList2> ftLucasArticleList1;
typedef soTypeList<ftLucasFlashInfo, ftLucasArticleList1> ftLucasArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftLucasArticleList4, soInstancePool, soInstancePoolRoot, ftLucasArticleKindInfo, 4> ftLucasHimohebiPool;
typedef soLineHierarchy<ftLucasArticleList3, soInstancePool, soInstancePoolRoot, ftLucasArticleKindInfo, 3> ftLucasStarStormPool;
typedef soLineHierarchy<ftLucasArticleList2, soInstancePool, soInstancePoolRoot, ftLucasArticleKindInfo, 2> ftLucasThunderPool;
typedef soLineHierarchy<ftLucasArticleList1, soInstancePool, soInstancePoolRoot, ftLucasArticleKindInfo, 1> ftLucasFirePool;
typedef soLineHierarchy<ftLucasArticleList, soInstancePool, soInstancePoolRoot, ftLucasArticleKindInfo, 0> ftLucasFlashPool;
typedef soInstancePool<ftLucasFlashInfo, ftLucasFirePool, ftLucasArticleKindInfo, 0> ftLucasFlashLevel;
typedef soInstancePool<ftLucasFireInfo, ftLucasThunderPool, ftLucasArticleKindInfo, 1> ftLucasFireLevel;
typedef soInstancePool<ftLucasThunderInfo, ftLucasStarStormPool, ftLucasArticleKindInfo, 2> ftLucasThunderLevel;
typedef soInstancePool<ftLucasStarStormInfo, ftLucasHimohebiPool, ftLucasArticleKindInfo, 3> ftLucasStarStormLevel;
typedef soInstancePool<ftLucasHimohebiInfo, soInstancePoolRoot, ftLucasArticleKindInfo, 4> ftLucasHimohebiLevel;

// The founders of the slots, from the RTTI string: PK Flash is also shot by the fighter.
class ftLucas;
typedef soArticleMediatorAssignmentInfo<ftLucas, soArticleMediatorAssignmentNull> ftLucasArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftLucas, ftLucas> ftLucasArticleAssignmentShoot;
typedef soTypeList<ftLucasArticleAssignmentShoot, soTypeList<ftLucasArticleAssignment, soTypeList<ftLucasArticleAssignment,
    soTypeList<ftLucasArticleAssignment, soTypeList<ftLucasArticleAssignment,
    soTypeListNullType> > > > > ftLucasArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftLucasArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftLucasFlashPool m_pools;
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
typedef soArticleMediatorImpl<ftLucasArticleList, ftLucasArticleAssignmentList, ftLucasArticleKindInfo, soTypeListNullType>
    ftLucasArticleMediator;

// The list of the articles of the module lives in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftLucasArticleMediator, 5> ftLucasArticleManageModuleBuilder;
static_assert(sizeof(ftLucasArticleManageModuleBuilder) == 0x40814, "Lucas article manage builder layout is wrong!");
