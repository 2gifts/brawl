#pragma once

// The articles Mr. Game & Watch owns (0 Sausage, 1 Rescue, 2 Parachute, 3 Panel, 4 Oil, 5 Octopus, 6 NormalWeapon) and the mediator
// that hands them out. The pools are chained base first (see include/wn/wn_article_pool.h).

#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it
#include <wn/wn_module_accesser_builder.h>
// Link order: the type information comes out in the reverse order of the includes.
#include <wn/gamewatch/wn_game_watch_sausage.h>
#include <wn/gamewatch/wn_game_watch_rescue.h>
#include <wn/gamewatch/wn_game_watch_parachute.h>
#include <wn/gamewatch/wn_game_watch_panel.h>
#include <wn/gamewatch/wn_game_watch_oil.h>
#include <wn/gamewatch/wn_game_watch_octopus.h>
#include <wn/gamewatch/wn_game_watch_normal_weapon.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, 18> ftGameWatchArticleKindInfo;
typedef soInstancePoolInfo<wnGameWatchSausage, 5, wnInstanceHolder, soIntToType<0> > ftGameWatchSausageInfo;
typedef soInstancePoolInfo<wnGameWatchRescue, 1, wnInstanceHolder, soIntToType<1> > ftGameWatchRescueInfo;
typedef soInstancePoolInfo<wnGameWatchParachute, 1, wnInstanceHolder, soIntToType<2> > ftGameWatchParachuteInfo;
typedef soInstancePoolInfo<wnGameWatchPanel, 1, wnInstanceHolder, soIntToType<3> > ftGameWatchPanelInfo;
typedef soInstancePoolInfo<wnGameWatchOil, 1, wnInstanceHolder, soIntToType<4> > ftGameWatchOilInfo;
typedef soInstancePoolInfo<wnGameWatchOctopus, 1, wnInstanceHolder, soIntToType<5> > ftGameWatchOctopusInfo;
typedef soInstancePoolInfo<wnGameWatchNormalWeapon, 1, wnInstanceHolder, soIntToType<6> > ftGameWatchNormalWeaponInfo;
typedef soTypeList<ftGameWatchNormalWeaponInfo, soTypeListNullType> ftGameWatchArticleList6;
typedef soTypeList<ftGameWatchOctopusInfo, ftGameWatchArticleList6> ftGameWatchArticleList5;
typedef soTypeList<ftGameWatchOilInfo, ftGameWatchArticleList5> ftGameWatchArticleList4;
typedef soTypeList<ftGameWatchPanelInfo, ftGameWatchArticleList4> ftGameWatchArticleList3;
typedef soTypeList<ftGameWatchParachuteInfo, ftGameWatchArticleList3> ftGameWatchArticleList2;
typedef soTypeList<ftGameWatchRescueInfo, ftGameWatchArticleList2> ftGameWatchArticleList1;
typedef soTypeList<ftGameWatchSausageInfo, ftGameWatchArticleList1> ftGameWatchArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftGameWatchArticleList6, soInstancePool, soInstancePoolRoot, ftGameWatchArticleKindInfo, 6> ftGameWatchNormalWeaponPool;
typedef soLineHierarchy<ftGameWatchArticleList5, soInstancePool, soInstancePoolRoot, ftGameWatchArticleKindInfo, 5> ftGameWatchOctopusPool;
typedef soLineHierarchy<ftGameWatchArticleList4, soInstancePool, soInstancePoolRoot, ftGameWatchArticleKindInfo, 4> ftGameWatchOilPool;
typedef soLineHierarchy<ftGameWatchArticleList3, soInstancePool, soInstancePoolRoot, ftGameWatchArticleKindInfo, 3> ftGameWatchPanelPool;
typedef soLineHierarchy<ftGameWatchArticleList2, soInstancePool, soInstancePoolRoot, ftGameWatchArticleKindInfo, 2> ftGameWatchParachutePool;
typedef soLineHierarchy<ftGameWatchArticleList1, soInstancePool, soInstancePoolRoot, ftGameWatchArticleKindInfo, 1> ftGameWatchRescuePool;
typedef soLineHierarchy<ftGameWatchArticleList, soInstancePool, soInstancePoolRoot, ftGameWatchArticleKindInfo, 0> ftGameWatchSausagePool;
typedef soInstancePool<ftGameWatchSausageInfo, ftGameWatchRescuePool, ftGameWatchArticleKindInfo, 0> ftGameWatchSausageLevel;
typedef soInstancePool<ftGameWatchRescueInfo, ftGameWatchParachutePool, ftGameWatchArticleKindInfo, 1> ftGameWatchRescueLevel;
typedef soInstancePool<ftGameWatchParachuteInfo, ftGameWatchPanelPool, ftGameWatchArticleKindInfo, 2> ftGameWatchParachuteLevel;
typedef soInstancePool<ftGameWatchPanelInfo, ftGameWatchOilPool, ftGameWatchArticleKindInfo, 3> ftGameWatchPanelLevel;
typedef soInstancePool<ftGameWatchOilInfo, ftGameWatchOctopusPool, ftGameWatchArticleKindInfo, 4> ftGameWatchOilLevel;
typedef soInstancePool<ftGameWatchOctopusInfo, ftGameWatchNormalWeaponPool, ftGameWatchArticleKindInfo, 5> ftGameWatchOctopusLevel;
typedef soInstancePool<ftGameWatchNormalWeaponInfo, soInstancePoolRoot, ftGameWatchArticleKindInfo, 6> ftGameWatchNormalWeaponLevel;

// The founders of the slots, from the RTTI string.
class ftGameWatch;
typedef soArticleMediatorAssignmentInfo<ftGameWatch, soArticleMediatorAssignmentNull> ftGameWatchArticleAssignment;
typedef soTypeList<ftGameWatchArticleAssignment, soTypeListNullType> ftGameWatchArticleAssignmentList6;
typedef soTypeList<ftGameWatchArticleAssignment, ftGameWatchArticleAssignmentList6> ftGameWatchArticleAssignmentList5;
typedef soTypeList<ftGameWatchArticleAssignment, ftGameWatchArticleAssignmentList5> ftGameWatchArticleAssignmentList4;
typedef soTypeList<ftGameWatchArticleAssignment, ftGameWatchArticleAssignmentList4> ftGameWatchArticleAssignmentList3;
typedef soTypeList<ftGameWatchArticleAssignment, ftGameWatchArticleAssignmentList3> ftGameWatchArticleAssignmentList2;
typedef soTypeList<ftGameWatchArticleAssignment, ftGameWatchArticleAssignmentList2> ftGameWatchArticleAssignmentList1;
typedef soTypeList<ftGameWatchArticleAssignment, ftGameWatchArticleAssignmentList1> ftGameWatchArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftGameWatchArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftGameWatchSausagePool m_pools;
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
typedef soArticleMediatorImpl<ftGameWatchArticleList, ftGameWatchArticleAssignmentList, ftGameWatchArticleKindInfo, soTypeListNullType>
    ftGameWatchArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 5);

typedef wnArticleManageModuleBuilder<ftGameWatchArticleMediator, 5> ftGameWatchArticleManageModuleBuilder;
static_assert(sizeof(ftGameWatchArticleManageModuleBuilder) == 0x1771C, "GameWatch article manage builder layout is wrong!");
