#pragma once

// The module configuration that Snake's ladder shares with the parts of his grenade launcher.

#include <wn/wn_weapon_builder.h>
#include <wn/wn_extend_param_accesser.h>
#include <wn/snake/wn_snake_status_builder.h>
#include <so/controller/so_controller_module_link_ref.h>

struct wnArticleBuildInfo;

// The one-status builder of the articles that move (the ladder and the grenade launcher parts). Unlike the C4 switch
// and the Nikita launcher (wn/snake/wn_snake_status_builder.h, followed by the empty null kinetic builder) it keeps the
// generic builder's tail word before their eight-energy kinetic builder. The native teardown of both is one function.
// HYPOTHESIS: a separate config type; both spellings tear down the same members.
#ifdef SO_STATUS_KINETIC_SLOT // the fighter unit keeps the tail word in the slot of ft/builder/ft_module_accesser_builder.h: one builder type
typedef wnSnakeOneStatusBuildConfig wnSnakeOneStatusMoveBuildConfig;
#else
struct wnSnakeOneStatusMoveBuildConfig : public wnSnakeOneStatusBuildConfig { };
// The generic builder with its tail word. Its process holder keeps the plain null-array spelling: with the singleton
// one (the C4 switch builder's) MWCC stops inlining the shared holder teardown in both builders.
// HYPOTHESIS: holder spelling of this stand-in type (natively both builders are one type).
template <>
class soStatusModuleBuilder<wnSnakeOneStatusMoveBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusTable;
    soGeneralWorkBuilder<soGeneralWorkBuildConfig<2, 2, 1> > m_generalWork;
    soTransitionModuleBuilder<soTransitionModuleBuildConfig<wnStatusTransitionTypeList> > m_transition;
    soArraySelectHolder<1, soArrayVector<soStatusUniqProcess*, 1>, soArrayNull<soStatusUniqProcess*> > m_processes;
    soArrayQueueImpl<soArrayVector<s32, 1> > m_requests;
    soStatusModuleImpl m_module;
    u32 m_tail;
public:
    soStatusModuleBuilder(soModuleAccesser* acc, const soStatusData* data, void* preCheck) :
        m_statusTable(data, 1), m_generalWork(), m_transition(), m_processes(), m_requests(-1),
        m_module(acc, &m_statusTable, (soArray<soStatusUniqProcess*>*)m_processes.get(), m_generalWork.getModule(),
                 m_transition.getModule(), &m_requests, preCheck, 1, 1) { }
    soStatusModule* getModule() { return &m_module; }
};
#endif


class wnSnakeLadderModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0, wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<5, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soGroundModuleBuildConfigNull GroundModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
#ifdef WN_SNAKE_RGB6SIGHT_UNIT
    // BYTES: in the sora_melee units of these articles the status builder ends without the tail word, as the sight's one.
    typedef wnSnakeOneStatusBuildConfig StatusModuleBuildConfig;
    typedef soGenerateArticleManageModuleBuilder<soGenerateArticleManageModuleBuildConfigNull> GenerateArticleManageModuleBuilder;
#else
    typedef wnSnakeOneStatusMoveBuildConfig StatusModuleBuildConfig; // the common eight-energy kinetic module follows
#endif
    typedef soGlowModuleBuildConfigNull GlowModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 5, 0, 0, 1, 5, 0, 0, 1, 5, 0, 0> AnimCmdModuleSubBuildConfig;
};
