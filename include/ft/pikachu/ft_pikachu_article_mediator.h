#pragma once

// The articles Pikachu owns and the mediator that hands them out, as the fighter's own unit builds them (the article units keep
// the view of ft/pikachu/ft_pikachu_article_pools.h). The pools are chained base first (see include/wn/wn_article_pool.h): the
// Thunder Jolt (article 0) is the outermost level, its second stage (article 3) the innermost.
// HYPOTHESIS: all class names that are not in the type information.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec2f;
class Vec3f;
struct wnPikachuThunderJoltData;
struct wnPikachuThunderJolt2Data;
class wnPikachuThunderJolt2;
template <typename T> class wnWeaponBuilder;

// The two stages of the Thunder Jolt are built and destroyed by their own units in sora_melee: only the call side is needed here.
class wnPikachuThunderJolt2ModuleAccesserBuildConfig;
template <>
class wnWeaponBuilder<wnPikachuThunderJolt2ModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x1FB8 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnPikachuThunderJolt2 : public wnWeaponBuilder<wnPikachuThunderJolt2ModuleAccesserBuildConfig> {
    u8 m_unreconstructed[0xC];
public:
    wnPikachuThunderJolt2(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJolt2Data* data);
    virtual ~wnPikachuThunderJolt2();
};
static_assert(sizeof(wnPikachuThunderJolt2) == 0x1FC4, "Pikachu thunder jolt 2 layout is wrong!");

class wnPikachuThunderJoltModuleAccesserBuildConfig;
template <>
class wnWeaponBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x1F90 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnPikachuThunderJolt : public wnWeaponBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig> {
    u8 m_unreconstructed[4];
public:
    wnPikachuThunderJolt(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJoltData* data);
    virtual ~wnPikachuThunderJolt();
    // Starts the second stage from the jolt that owns the accesser (its position and direction).
    static bool activeArticle(wnPikachuThunderJolt2* jolt2, soModuleAccesser* acc);
};
static_assert(sizeof(wnPikachuThunderJolt) == 0x1F94, "Pikachu thunder jolt layout is wrong!");

// The teardowns of the cloud (with its four bolts) and of the vortex belong to the fighter, so their complete types are required.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_module_accesser_builder.h>
#include <wn/pikachu/wn_pikachu_cloud.h>
#include <wn/pikachu/wn_pikachu_vortex.h>
#pragma dont_inline off

// The fighter's own builders keep their out-of-line teardown (ft/builder/ft_builder_noinline.h).
#undef WN_ARTICLE_NATIVE_BUILDERS
#undef WN_WEAPON_BUILDER
#undef WN_SHARED_ARRAYS_1

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Pikachu> ftPikachuArticleKindInfo;
typedef soInstancePoolInfo<wnPikachuThunderJolt, 3, wnInstanceHolder, soIntToType<0> > ftPikachuThunderJoltInfo;
typedef soInstancePoolInfo<wnPikachuCloud, 2, wnInstanceHolder, soIntToType<1> > ftPikachuCloudInfo;
typedef soInstancePoolInfo<wnPikachuVortex, 1, wnInstanceHolder, soIntToType<2> > ftPikachuVortexInfo;
typedef soInstancePoolInfo<wnPikachuThunderJolt2, 3, wnInstanceHolder, soIntToType<3> > ftPikachuThunderJolt2Info;
typedef soTypeList<ftPikachuThunderJolt2Info, soTypeListNullType> ftPikachuArticleList3;
typedef soTypeList<ftPikachuVortexInfo, ftPikachuArticleList3> ftPikachuArticleList2;
typedef soTypeList<ftPikachuCloudInfo, ftPikachuArticleList2> ftPikachuArticleList1;
typedef soTypeList<ftPikachuThunderJoltInfo, ftPikachuArticleList1> ftPikachuArticleList;


// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftPikachuArticleList3, soInstancePool, soInstancePoolRoot, ftPikachuArticleKindInfo, 3> ftPikachuThunderJolt2Pool;
typedef soLineHierarchy<ftPikachuArticleList2, soInstancePool, soInstancePoolRoot, ftPikachuArticleKindInfo, 2> ftPikachuVortexPool;
typedef soLineHierarchy<ftPikachuArticleList1, soInstancePool, soInstancePoolRoot, ftPikachuArticleKindInfo, 1> ftPikachuCloudPool;
typedef soLineHierarchy<ftPikachuArticleList, soInstancePool, soInstancePoolRoot, ftPikachuArticleKindInfo, 0> ftPikachuThunderJoltPool;
typedef soInstancePool<ftPikachuThunderJoltInfo, ftPikachuCloudPool, ftPikachuArticleKindInfo, 0> ftPikachuThunderJoltLevel;
typedef soInstancePool<ftPikachuCloudInfo, ftPikachuVortexPool, ftPikachuArticleKindInfo, 1> ftPikachuCloudLevel;
typedef soInstancePool<ftPikachuVortexInfo, ftPikachuThunderJolt2Pool, ftPikachuArticleKindInfo, 2> ftPikachuVortexLevel;
typedef soInstancePool<ftPikachuThunderJolt2Info, soInstancePoolRoot, ftPikachuArticleKindInfo, 3> ftPikachuThunderJolt2Level;

// The founders of the slots, from the RTTI string: the second stage of the Thunder Jolt is started by the first.
class ftPikachu;
typedef soArticleMediatorAssignmentInfo<ftPikachu, soArticleMediatorAssignmentNull> ftPikachuArticleAssignment;
typedef soArticleMediatorAssignmentInfo<wnPikachuThunderJolt, soArticleMediatorAssignmentNull> ftPikachuThunderJolt2Assignment;
typedef soTypeList<ftPikachuArticleAssignment, soTypeList<ftPikachuArticleAssignment, soTypeList<ftPikachuArticleAssignment,
    soTypeList<ftPikachuThunderJolt2Assignment, soTypeListNullType> > > > ftPikachuArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftPikachuArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftPikachuThunderJoltPool m_pools;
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
typedef soArticleMediatorImpl<ftPikachuArticleList, ftPikachuArticleAssignmentList, ftPikachuArticleKindInfo, soTypeListNullType>
    ftPikachuArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftPikachuArticleMediator, 5> ftPikachuArticleManageModuleBuilder;
static_assert(sizeof(ftPikachuArticleManageModuleBuilder) == 0x22AE8, "Pikachu article manage builder layout is wrong!");
