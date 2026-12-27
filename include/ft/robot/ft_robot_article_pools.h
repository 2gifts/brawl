#pragma once

// The articles R.O.B. owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

// Full article types let the fighter own their pools and teardown.
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ROBOT_GYRO_BUILDER
#define WN_ROBOT_GYRO_HOLDER_BUILDER
#define WN_ROBOT_BEAM_BUILDER
#define WN_ROBOT_FINAL_BEAM_BUILDER
#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it
// These observer lists call their shared sora_melee destructors (as in ft_pit_article_pools.h).
template <> class soEventUnitWithWorkArea<soStatusEventObserver, 16> : public soEventUnitImpl<soStatusEventObserver> {
    soInstanceManagerFullPropertyVector<soStatusEventObserver*, 16> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soStatusEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soAnimCmdEventObserver, 32> : public soEventUnitImpl<soAnimCmdEventObserver> {
    soInstanceManagerFullPropertyVector<soAnimCmdEventObserver*, 32> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soAnimCmdEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soLinkEventObserver, 2> : public soEventUnitImpl<soLinkEventObserver> {
    soInstanceManagerFullPropertyVector<soLinkEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soLinkEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soArticleEventObserver, 2> : public soEventUnitImpl<soArticleEventObserver> {
    soInstanceManagerFullPropertyVector<soArticleEventObserver*, 2> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soArticleEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
template <> class soEventUnitWithWorkArea<soTurnEventObserver, 4> : public soEventUnitImpl<soTurnEventObserver> {
    soInstanceManagerFullPropertyVector<soTurnEventObserver*, 4> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soTurnEventObserver>(managerId, eventId) { }
    virtual ~soEventUnitWithWorkArea();
    virtual u32 getObserverNum() const { return m_observerList.size(); }
};
#include <wn/wn_module_accesser_builder.h>
// The sora_melee vectors the articles share, before their first use.
FT_DOL_ARRAY_VECTOR(soModelNodeSetUp, 1);
FT_DOL_ARRAY_VECTOR(acCmdInterpreterStackData, 1);
FT_DOL_ARRAY_VECTOR(soCollisionAttackPart, 4);
// Link order: the type information comes out in the reverse order of the includes.
#include <wn/robot/wn_robot_gyro.h>
#include <wn/robot/wn_robot_gyro_holder.h>
#include <wn/robot/wn_robot_beam.h>
#include <wn/robot/wn_robot_final_beam.h>

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Robot> ftRobotArticleKindInfo;
typedef soInstancePoolInfo<wnRobotGyro, 1, wnInstanceHolder, soIntToType<0> > ftRobotGyroInfo;
typedef soInstancePoolInfo<wnRobotBeam, 2, wnInstanceHolder, soIntToType<1> > ftRobotBeamInfo;
typedef soInstancePoolInfo<wnRobotGyroHolder, 1, wnInstanceHolder, soIntToType<2> > ftRobotGyroHolderInfo;
typedef soInstancePoolInfo<wnRobotFinalBeam, 1, wnInstanceHolder, soIntToType<3> > ftRobotFinalBeamInfo;
typedef soTypeList<ftRobotFinalBeamInfo, soTypeListNullType> ftRobotArticleList3;
typedef soTypeList<ftRobotGyroHolderInfo, ftRobotArticleList3> ftRobotArticleList2;
typedef soTypeList<ftRobotBeamInfo, ftRobotArticleList2> ftRobotArticleList1;
typedef soTypeList<ftRobotGyroInfo, ftRobotArticleList1> ftRobotArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftRobotArticleList3, soInstancePool, soInstancePoolRoot, ftRobotArticleKindInfo, 3> ftRobotFinalBeamPool;
typedef soLineHierarchy<ftRobotArticleList2, soInstancePool, soInstancePoolRoot, ftRobotArticleKindInfo, 2> ftRobotGyroHolderPool;
typedef soLineHierarchy<ftRobotArticleList1, soInstancePool, soInstancePoolRoot, ftRobotArticleKindInfo, 1> ftRobotBeamPool;
typedef soLineHierarchy<ftRobotArticleList, soInstancePool, soInstancePoolRoot, ftRobotArticleKindInfo, 0> ftRobotGyroPool;
typedef soInstancePool<ftRobotGyroInfo, ftRobotBeamPool, ftRobotArticleKindInfo, 0> ftRobotGyroLevel;
typedef soInstancePool<ftRobotBeamInfo, ftRobotGyroHolderPool, ftRobotArticleKindInfo, 1> ftRobotBeamLevel;
typedef soInstancePool<ftRobotGyroHolderInfo, ftRobotFinalBeamPool, ftRobotArticleKindInfo, 2> ftRobotGyroHolderLevel;
typedef soInstancePool<ftRobotFinalBeamInfo, soInstancePoolRoot, ftRobotArticleKindInfo, 3> ftRobotFinalBeamLevel;

// The founders of the slots, from the RTTI string.
class ftRobot;
typedef soArticleMediatorAssignmentInfo<ftRobot, soArticleMediatorAssignmentNull> ftRobotArticleAssignment;
typedef soTypeList<ftRobotArticleAssignment, soTypeList<ftRobotArticleAssignment, soTypeList<ftRobotArticleAssignment,
    soTypeList<ftRobotArticleAssignment, soTypeListNullType> > > > ftRobotArticleAssignmentList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftRobotArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftRobotGyroPool m_pools;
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
typedef soArticleMediatorImpl<ftRobotArticleList, ftRobotArticleAssignmentList, ftRobotArticleKindInfo, soTypeListNullType>
    ftRobotArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 4);

typedef wnArticleManageModuleBuilder<ftRobotArticleMediator, 4> ftRobotArticleManageModuleBuilder;
static_assert(sizeof(ftRobotArticleManageModuleBuilder) == 0x9f64, "Article builder layout is wrong!");
