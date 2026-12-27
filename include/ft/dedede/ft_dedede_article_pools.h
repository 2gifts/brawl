#pragma once

// The articles Dedede owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

class Vec3f;
struct wnDededeStarData;
struct wnDededeJethammerData;
struct wnDededeStarmissileData;
struct wnDededeWaddledooBeamData;
struct wnDededeFollowerData;

// The star article of Dedede (HYPOTHESIS: the name follows the module map). Opaque shell: the unit of the class holds no reconstruction yet.
// The weapon builder base is a class of its own: the casts to the article emit the type information of the whole chain.
class wnDededeStarModuleAccesserBuildConfig;
template <typename T> class wnWeaponBuilder;
template <>
class wnWeaponBuilder<wnDededeStarModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x1ED0 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnDededeStar : public wnWeaponBuilder<wnDededeStarModuleAccesserBuildConfig> {
public:
    wnDededeStar(s32 articleId, const wnArticleBuildInfo& info, const wnDededeStarData* data);
    virtual ~wnDededeStar();
    void activate(int founderTaskId, int unused, int team, const Vec3f* position, float dir, float angle, bool flip);
};
static_assert(sizeof(wnDededeStar) == 0x1ED0, "wnDededeStar layout is wrong!");

// The Jet Hammer (the class is in the REL, wn_dedede_jethammer). Opaque shell for the same reason.
class wnDededeJethammerModuleAccesserBuildConfig;
template <>
class wnWeaponBuilder<wnDededeJethammerModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x1D44 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnDededeJethammer : public wnWeaponBuilder<wnDededeJethammerModuleAccesserBuildConfig> {
public:
    wnDededeJethammer(s32 articleId, const wnArticleBuildInfo& info, const wnDededeJethammerData* data);
    virtual ~wnDededeJethammer();
    void activate(int founderTaskId, int modelResourceId, float lr);
};
static_assert(sizeof(wnDededeJethammer) == 0x1D44, "wnDededeJethammer layout is wrong!");

// The star missile (wn/dedede/wn_dedede_starmissile.h in sora_melee). Opaque shell: that header's class is a weapon builder specialization.
// HYPOTHESIS: the size is calibrated against the size of the builder (the class info allocation says 0x1FB8).
class wnDededeStarmissileModuleAccesserBuildConfig;
template <>
class wnWeaponBuilder<wnDededeStarmissileModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x1FB8 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnDededeStarmissile : public wnWeaponBuilder<wnDededeStarmissileModuleAccesserBuildConfig> {
public:
    wnDededeStarmissile(s32 articleId, const wnArticleBuildInfo& info, const wnDededeStarmissileData* data);
    virtual ~wnDededeStarmissile();
};
static_assert(sizeof(wnDededeStarmissile) == 0x1FB8, "wnDededeStarmissile layout is wrong!");

// The beam of the Waddle Doo (wn/dedede/wn_dedede_waddledoo_beam.h). Opaque shell for the same reason.
class wnDededeWaddledooBeamModuleAccesserBuildConfig;
template <>
class wnWeaponBuilder<wnDededeWaddledooBeamModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x1FB8 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnDededeWaddledooBeam : public wnWeaponBuilder<wnDededeWaddledooBeamModuleAccesserBuildConfig> {
public:
    wnDededeWaddledooBeam(s32 articleId, const wnArticleBuildInfo& info, const wnDededeWaddledooBeamData* data);
    virtual ~wnDededeWaddledooBeam();
};
static_assert(sizeof(wnDededeWaddledooBeam) == 0x1FB8, "wnDededeWaddledooBeam layout is wrong!");

// The Waddle Dee / Waddle Doo followers (wn/dedede/wn_dedede_follower.h). Opaque shell for the same reason.
class wnDededeFollowerModuleAccesserBuildConfig;
template <>
class wnWeaponBuilder<wnDededeFollowerModuleAccesserBuildConfig> : public Weapon {
    u8 m_unreconstructed[0x27C0 - sizeof(Weapon)];
public:
    virtual ~wnWeaponBuilder();
};
class wnDededeFollower : public wnWeaponBuilder<wnDededeFollowerModuleAccesserBuildConfig> {
public:
    wnDededeFollower(s32 articleId, const wnArticleBuildInfo& info, const wnDededeFollowerData* data);
    virtual ~wnDededeFollower();
    void activate(int founderTaskId, int resourceId, int team, Vec3f* pos, float lr, int kind, bool isFinal);
    void toShoot(Vec3f* pos, float lr, float unk1, float unk2, bool unk3);
    static bool activeArticle(wnDededeWaddledooBeam* weapon, soModuleAccesser* acc);
    bool isFinal();
};
static_assert(sizeof(wnDededeFollower) == 0x27C0, "wnDededeFollower layout is wrong!");

#ifdef FT_DEDEDE_LINK_FORM
#undef WN_ARTICLE_NATIVE_BUILDERS // the fighter defines the shared kinetic destructor out of line (ft_builder_noinline.h)

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Dedede> ftDededeArticleKindInfo;
typedef soInstancePoolInfo<wnDededeStar, 2, wnInstanceHolder, soIntToType<0> > ftDededeStarInfo;
typedef soInstancePoolInfo<wnDededeJethammer, 1, wnInstanceHolder, soIntToType<1> > ftDededeJethammerInfo;
typedef soInstancePoolInfo<wnDededeStarmissile, 1, wnInstanceHolder, soIntToType<2> > ftDededeStarmissileInfo;
typedef soInstancePoolInfo<wnDededeWaddledooBeam, 4, wnInstanceHolder, soIntToType<3> > ftDededeWaddledooBeamInfo;
typedef soInstancePoolInfo<wnDededeFollower, 19, wnInstanceHolder, soIntToType<4> > ftDededeFollowerInfo;
typedef soTypeList<ftDededeFollowerInfo, soTypeListNullType> ftDededeArticleList4;
typedef soTypeList<ftDededeWaddledooBeamInfo, ftDededeArticleList4> ftDededeArticleList3;
typedef soTypeList<ftDededeStarmissileInfo, ftDededeArticleList3> ftDededeArticleList2;
typedef soTypeList<ftDededeJethammerInfo, ftDededeArticleList2> ftDededeArticleList1;
typedef soTypeList<ftDededeStarInfo, ftDededeArticleList1> ftDededeArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftDededeArticleList4, soInstancePool, soInstancePoolRoot, ftDededeArticleKindInfo, 4> ftDededeFollowerPool;
typedef soLineHierarchy<ftDededeArticleList3, soInstancePool, soInstancePoolRoot, ftDededeArticleKindInfo, 3> ftDededeWaddledooBeamPool;
typedef soLineHierarchy<ftDededeArticleList2, soInstancePool, soInstancePoolRoot, ftDededeArticleKindInfo, 2> ftDededeStarmissilePool;
typedef soLineHierarchy<ftDededeArticleList1, soInstancePool, soInstancePoolRoot, ftDededeArticleKindInfo, 1> ftDededeJethammerPool;
typedef soLineHierarchy<ftDededeArticleList, soInstancePool, soInstancePoolRoot, ftDededeArticleKindInfo, 0> ftDededeStarPool;
typedef soInstancePool<ftDededeStarInfo, ftDededeJethammerPool, ftDededeArticleKindInfo, 0> ftDededeStarLevel;
typedef soInstancePool<ftDededeJethammerInfo, ftDededeStarmissilePool, ftDededeArticleKindInfo, 1> ftDededeJethammerLevel;
typedef soInstancePool<ftDededeStarmissileInfo, ftDededeWaddledooBeamPool, ftDededeArticleKindInfo, 2> ftDededeStarmissileLevel;
typedef soInstancePool<ftDededeWaddledooBeamInfo, ftDededeFollowerPool, ftDededeArticleKindInfo, 3> ftDededeWaddledooBeamLevel;
typedef soInstancePool<ftDededeFollowerInfo, soInstancePoolRoot, ftDededeArticleKindInfo, 4> ftDededeFollowerLevel;

// The founders and shooters of the slots, from the RTTI string: the fighter starts every article but the beam, which the follower
// (the Waddle Doo) starts; the fighter shoots the Jet Hammer and the followers.
class ftDedede;
typedef soArticleMediatorAssignmentInfo<ftDedede, soArticleMediatorAssignmentNull> ftDededeArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftDedede, ftDedede> ftDededeArticleAssignmentShoot;
typedef soArticleMediatorAssignmentInfo<wnDededeFollower, soArticleMediatorAssignmentNull> ftDededeArticleAssignmentFollower;
typedef soTypeList<ftDededeArticleAssignment, soTypeList<ftDededeArticleAssignmentShoot, soTypeList<ftDededeArticleAssignment,
    soTypeList<ftDededeArticleAssignmentFollower, soTypeList<ftDededeArticleAssignmentShoot, soTypeListNullType> > > > >
    ftDededeArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftDededeArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftDededeStarPool m_pools;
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
typedef soArticleMediatorImpl<ftDededeArticleList, ftDededeArticleAssignmentList, ftDededeArticleKindInfo, soTypeListNullType>
    ftDededeArticleMediator;

#else
typedef wnArticleHierarchy<wnDededeFollower, 19, soInstancePoolRoot> ftDededeFollowerPool;
typedef wnArticleHierarchy<wnDededeWaddledooBeam, 4, ftDededeFollowerPool> ftDededeWaddledooBeamPool;
typedef wnArticleHierarchy<wnDededeStarmissile, 1, ftDededeWaddledooBeamPool> ftDededeStarmissilePool;
typedef wnArticleHierarchy<wnDededeJethammer, 1, ftDededeStarmissilePool> ftDededeJethammerPool;
typedef wnArticleHierarchy<wnDededeStar, 2, ftDededeJethammerPool> ftDededeStarPool;

class ftDededeArticleMediator : public soArticleMediator {
    ftDededeStarPool m_pools;
    u8 m_autoRecycle;
    // The slot members (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain.
    WN_ARTICLE_SLOT_FRIENDS
public:
    ftDededeArticleMediator(soModuleAccesser* acc) : soArticleMediator(acc), m_pools(acc), m_autoRecycle(false) { }
    virtual ~ftDededeArticleMediator();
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
FT_DOL_ARRAY_VECTOR(soArticle*, 25);

typedef wnArticleManageModuleBuilder<ftDededeArticleMediator, 25> ftDededeArticleManageModuleBuilder;
static_assert(sizeof(ftDededeArticleManageModuleBuilder) == 0x3F000, "Dedede article manage builder layout is wrong!");
