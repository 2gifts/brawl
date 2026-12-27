#pragma once

// The articles Snake owns and the mediator that hands them out. The pools are chained base first (see
// include/wn/wn_article_pool.h).
// HYPOTHESIS: all class names that are not in the module map.

#include <wn/wn_article_pool.h>
#include <wn/wn_article_build_info.h>
#include <wn/weapon.h>
#pragma dont_inline off // it/it_gen_archive.h (reached through weapon.h) leaves dont_inline on for everything parsed after it

// These article observer lists call their shared sora_melee destructors (as in ft_mario.cpp).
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
template <> class soEventUnitWithWorkArea<soModelEventObserver, 5> : public soEventUnitImpl<soModelEventObserver> {
    soInstanceManagerFullPropertyVector<soModelEventObserver*, 5> m_observerList;
public:
    soEventUnitWithWorkArea(s16 managerId, s16 eventId) : soEventUnitImpl<soModelEventObserver>(managerId, eventId) { }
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

// Full article types let the fighter own their pools and teardown (the destructors are weak copies in this unit).
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#include <wn/wn_module_accesser_builder.h>
// Link order: the type names of these articles come out in the reverse order of their classes (simple, mine, RPG-7, Cypher,
// C4, C4 switch, ladder).
#define WN_SIMPLE_AFTER_ARTICLE_BUILDERS
// The simple article's color blend builder is the cypher's type (its teardown calls __dt__89soColorBlendModuleBuilder<60soColorBlendModuleBuildConfig<-1,0,...>>).
#define WN_SIMPLE_COLOR_BLEND_BUILD_CONFIG soColorBlendModuleBuildConfig<-1, 0, soColorBlendModuleImpl>
// Its visibility builder is the articles' simple one (the teardown calls the mortar's out-of-line copy, fn 0x44FC).
#define WN_SIMPLE_VISIBILITY_BUILDER soVisibilityModuleBuilder<soVisibilityModuleBuildConfig<soVisibilityModuleSimple, 1> >
#include <wn/wn_simple.h>
#include <wn/snake/wn_snake_mine.h>
#define WN_SNAKE_NIKITA_ARRAYS // the mortar's modules use them too
WN_STATUS_PROC_VECTOR_ARG_CTOR(3);
FT_DOL_ARRAY_VECTOR(soArticle*, 2);
#define WN_ARTICLE_POOL_LAZY_SUB_DTORS_INLINE
#define WN_ARTICLE_POOL_LAZY_LIST_SIZE 2
#include <wn/wn_article_pool_lazy.h>
// Link order: the type names of the articles come out in the reverse order of their classes, so the mortar is defined before
// the Nikita launcher and the grenade launcher before its sight.
// The mortar shell (article kind 0x1A... pooled by the mortar, three at a time): three statuses, a camera, collision
// search for what it lands on, and its own gravity (kinetic energy 2). The class is sora_melee's.
// HYPOTHESIS: meaning of the parameter block beyond the gravity values the constructor reads (+0x18, +0x1C).
struct wnSnakeTrenchMortarBulletParam {
    u8 unk0[0x18];
    float m_gravity;    // +0x18 (negated)
    float m_speedLimit; // +0x1C
};

class wnSnakeTrenchMortarBulletModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0, wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soPostureModuleBuildConfig<3, soPostureModuleImpl> PostureModuleBuildConfig;
    typedef soMotionModuleBuildConfig<2, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soSituationModuleBuildConfigNull SituationModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Fighter, 1, 0, soCollisionAttackModuleImpl, 1, false, true>
        CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef ftSnakeCollisionSearchModuleBuilder CollisionSearchModuleBuilder; // the fighter's search builder
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soStopModuleBuildConfigNull StopModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef soCameraModuleBuildConfigNoSubject<soCameraModuleSimple> CameraModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfig<2, 2, 1>, 3, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef soReflectModuleBuildConfig<1, soReflectModuleImpl> ReflectModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 3, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0> AnimCmdModuleSubBuildConfig;
};

class wnSnakeTrenchMortarBullet : public wnWeaponBuilder<wnSnakeTrenchMortarBulletModuleAccesserBuildConfig>,
                                  public soCollisionSearchEventObserver {
public:
    const wnSnakeTrenchMortarBulletParam* m_param; // +0x21FC
    u32 unk2200;
    const wnSnakeTrenchMortarBulletParam* unk2204; // HYPOTHESIS: the parameter block again
    float unk2208;
    Vec3f unk220C;
    wnKineticEnergyGravity m_energyGravity; // +0x2218: kinetic energy 2
    float unk222C;

    virtual ~wnSnakeTrenchMortarBullet() { }
};
static_assert(sizeof(wnSnakeTrenchMortarBullet) == 0x2230, "wnSnakeTrenchMortarBullet layout is wrong!");

// The mediator of the mortar's article manage module: one pool of three shells (wn/wn_article_pool_lazy.h).
class wnSnakeTrenchMortar;
WN_ARTICLE_POOL_LAZY(wnSnakeTrenchMortar, wnSnakeTrenchMortarBullet, 3, wnSnakeTrenchMortar, 19);
inline soInstancePoolSub<soInstancePoolInfo<wnSnakeTrenchMortarBullet, 1, wnInstanceHolder, soIntToType<0> >, wnSnakeTrenchMortarKindInfo>::~soInstancePoolSub() { }

// HYPOTHESIS: the article-side manage module is an inline subclass of the so module: the native teardown destroys it
// as a base subobject (null-checked, non-deleting), where the fighter's builder destroys a plain member.
class wnGenerateArticleManageModuleImpl : public soGenerateArticleManageModuleImpl {
public:
    wnGenerateArticleManageModuleImpl(soModuleAccesser* acc, soArray<soArticle*>* articles, soArticleMediator* mediator,
                                      soArray<soArticleEventObserver>* observers) :
        soGenerateArticleManageModuleImpl(acc, articles, mediator, observers) { }
};

// HYPOTHESIS: soGenerateArticleManageModuleBuilder<Config> of an article (the mortar's): wnArticleManageModuleBuilder
// with the article module type above.
template <class Mediator, int N>
class wnArticleSideManageModuleBuilder {
    soArrayVector<soArticle*, N> m_articles;
    soArrayVector<soArticleEventObserver, N> m_observers;
    wnSelectedArticleMediator<Mediator> m_mediator;
    wnGenerateArticleManageModuleImpl m_module;
public:
    wnArticleSideManageModuleBuilder(soModuleAccesser* acc) :
        m_articles(0), m_observers(N, 0), m_mediator(acc), m_module(acc, &m_articles, m_mediator.getMediator(), &m_observers) { }
    ~wnArticleSideManageModuleBuilder() { }
    void* getModule() { return &m_module; }
    soArticleMediator* getMediator() { return m_mediator.getMediator(); }
};

// The mortar Snake sets up for his down special... no: his side tilt? HYPOTHESIS: the grenade mortar of his
// final smash set. Only command thread 1, no status, kinetic, attack or situation module.
struct wnSnakeTrenchMortarData {
    s32 m_resGroupNo;
};

class wnSnakeTrenchMortarModuleAccesserBuildConfig : public wnCommonBuildConfig {
public:
    typedef soInsideEventManageModuleBuildConfig<16, 32, 4, 2, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 1, 1, 0, 0, 0, wnInsideEventManageModuleTypes>
        InsideEventManageModuleBuildConfig;
    typedef soModelModuleBuildConfig<5, 0, soModelModuleImpl> ModelModuleBuildConfig;
    typedef soMotionModuleBuildConfig<3, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soGroundModuleBuildConfigNull GroundModuleBuildConfig;
    typedef soSituationModuleBuildConfigNull SituationModuleBuildConfig;
    typedef soCollisionAttackModuleBuildConfigNull CollisionAttackModuleBuildConfig;
    typedef soCollisionHitModuleBuildConfigNull CollisionHitModuleBuildConfig;
    typedef soDamageModuleBuildConfigNull DamageModuleBuildConfig;
    typedef soLinkModuleBuildConfigCap<5, soLinkModuleImpl> LinkModuleBuildConfig;
    typedef soStatusModuleBuildConfigNull StatusModuleBuildConfig;
    typedef soKineticModuleBuildConfigNull KineticModuleBuildConfig;
    typedef wnArticleSideManageModuleBuilder<wnSnakeTrenchMortarMediator, 2> GenerateArticleManageModuleBuilder;
    typedef wnAnimCmdModuleSubBuildConfigNoUniq<0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0> AnimCmdModuleSubBuildConfig;
};

template <>
class wnWeaponBuilder<wnSnakeTrenchMortarModuleAccesserBuildConfig> : public Weapon {
protected:
    wnModuleAccesserBuilder<wnSnakeTrenchMortarModuleAccesserBuildConfig> m_modules;
    // HYPOTHESIS: as in the C4 switch builder; the native disabled command units take a word each (four here, one in
    // our empty null unit builders).
    u32 m_modulesPad[3];
public:
    template <class BuildData>
    wnWeaponBuilder(const char* name, s32 articleId, const wnArticleBuildInfo& info, const BuildData& bd,
                    bool weaponFlag = true) :
        Weapon(name, bd.m_kind, bd.m_data, articleId, &info, this->m_modules.getModuleAccesser(), weaponFlag),
        m_modules(this, bd) {
        Weapon::initialize();
    }
    virtual ~wnWeaponBuilder() { }
    virtual void deactivateDescendantForce() { wnDeactivateArticleDescendants(m_modules.m_generateArticleBuilder); }
};

class wnSnakeTrenchMortar : public wnWeaponBuilder<wnSnakeTrenchMortarModuleAccesserBuildConfig> {
public:
    wnSnakeTrenchMortar(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeTrenchMortarData* data);
    virtual ~wnSnakeTrenchMortar() { }
    void activate(int etcResourceId, int team, float lr, int founderTaskId);
};
static_assert(sizeof(wnSnakeTrenchMortar) == 0x7CE8, "wnSnakeTrenchMortar layout is wrong!");

#define WN_SNAKE_NIKITA_LAUNCHER_TU // the fighter owns the launcher, so its module storage is spelled out here too
#include <wn/snake/wn_snake_nikita.h>
// The launcher's last missile pool (its teardown is expanded into the launcher's).
inline soInstancePoolSub<soInstancePoolInfo<wnSnakeNikitaMissile, 1, wnInstanceHolder, soIntToType<0> >, wnSnakeNikitaKindInfo>::~soInstancePoolSub() { }
#include <wn/snake/wn_snake_rpg7.h>
#include <wn/snake/wn_snake_cypher.h>
#define WN_SNAKE_C4_MINE_BUILDERS // natively the charge and the mine share one search and one camera builder teardown
#include <wn/snake/wn_snake_c4.h>
#include <wn/snake/wn_snake_c4_switch.h>
#include <so/motion/so_motion_event_presenter.h>
#define SO_KINETIC_ENERGY_3F_FULL // the RGB6 bullet owns one (torn down inline)
#include <so/kinetic/so_kinetic_energy_3f.h>
// The fighter's own builders keep their out-of-line teardown (ft/builder/ft_builder_noinline.h), as in ft_mario.cpp.
#undef WN_ARTICLE_NATIVE_BUILDERS

class Vec3f;
class BaseItem;
class soArticle;

// HYPOTHESIS: the helper of the generic article mediator that creates an item as an article of a slot.
class soArticleMediatorHelper {
public:
    static BaseItem* createItem(int itemKind, int articleId, int ownerTaskId);
    static soArticle* castArticle(BaseItem* item);
};


#include <wn/snake/wn_snake_ladder_build_config.h>

// The ladder Snake's final smash helicopter drops (article kind 0x86 in its parameter accesser; the class and its
// constructor are sora_melee's). One status, an attack, a kinetic module with eight energies, no ground.
// HYPOTHESIS: meaning of the parameter.
struct wnSnakeLadderParam {
    float unk0;
};
struct wnSnakeLadderData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeLadderParam* m_param; // +0x34
};

class wnSnakeLadderParamAccesser : public wnExtendParamAccesser<3999, 1, 23999, 0, 0, 0> {
public:
    wnSnakeLadderParamAccesser(const wnSnakeLadderParam* param) : wnExtendParamAccesser<3999, 1, 23999, 0, 0, 0>(0x86) {
        m_floats[0] = &param->unk0;
    }
    virtual ~wnSnakeLadderParamAccesser() { }
};

class wnSnakeLadder : public wnWeaponBuilder<wnSnakeLadderModuleAccesserBuildConfig> {
public:
    const wnSnakeLadderParam* m_param;         // +0x1EF8
    wnSnakeLadderParamAccesser m_paramAccesser; // +0x1EFC

    wnSnakeLadder(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeLadderData* data);
    virtual ~wnSnakeLadder() { }
    void activate(int founderTaskId, int finalResourceId);
};
static_assert(sizeof(wnSnakeLadder) == 0x1F28, "wnSnakeLadder layout is wrong!");

// The grenade launcher Snake fires in his final smash (parameter accesser kind 0x87). It listens for motion changes.
// HYPOTHESIS: meaning of the parameters.
struct wnSnakeRgb6Param {
    float unk0;
    float unk4;
    float unk8;
};
struct wnSnakeRgb6Data {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeRgb6Param* m_param; // +0x34
};

class wnSnakeRgb6ParamAccesser : public wnExtendParamAccesser<3999, 3, 23999, 0, 0, 0> {
public:
    wnSnakeRgb6ParamAccesser(const wnSnakeRgb6Param* param) : wnExtendParamAccesser<3999, 3, 23999, 0, 0, 0>(0x87) {
        m_floats[0] = &param->unk0;
        m_floats[1] = &param->unk4;
        m_floats[2] = &param->unk8;
    }
    virtual ~wnSnakeRgb6ParamAccesser() { }
};

class wnSnakeRgb6ModuleAccesserBuildConfig : public wnSnakeLadderModuleAccesserBuildConfig {
public:
    typedef soMotionModuleBuildConfig<3, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0> AnimCmdModuleSubBuildConfig;
};

class wnSnakeRgb6 : public wnWeaponBuilder<wnSnakeRgb6ModuleAccesserBuildConfig>, public soMotionEventObserver {
public:
    const wnSnakeRgb6Param* m_param;         // +0x1F20
    wnSnakeRgb6ParamAccesser m_paramAccesser; // +0x1F24

    wnSnakeRgb6(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6Data* data);
    virtual ~wnSnakeRgb6() { }
    void activate(int founderTaskId, int finalResourceId, int team);
    Vec3f getShootPos(); // the muzzle position (sora_melee getShootPos__11wnSnakeRgb6Fv)
};
static_assert(sizeof(wnSnakeRgb6) == 0x1F58, "wnSnakeRgb6 layout is wrong!");

#include <wn/snake/wn_snake_rgb6_sight_parts.h> // the grenade launcher sight
#include <so/so_photo_call_back.h> // link order: after the articles

// The empty grenade clip the launcher drops (parameter accesser kind 0x89).
// HYPOTHESIS: meaning of the parameter.
struct wnSnakeRgb6ClipParam {
    float unk0;
};
struct wnSnakeRgb6ClipData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeRgb6ClipParam* m_param; // +0x34
};

class wnSnakeRgb6ClipParamAccesser : public wnExtendParamAccesser<3999, 1, 23999, 0, 0, 0> {
public:
    wnSnakeRgb6ClipParamAccesser(const wnSnakeRgb6ClipParam* param) : wnExtendParamAccesser<3999, 1, 23999, 0, 0, 0>(0x89) {
        m_floats[0] = &param->unk0;
    }
    virtual ~wnSnakeRgb6ClipParamAccesser() { }
};

class wnSnakeRgb6ClipModuleAccesserBuildConfig : public wnSnakeLadderModuleAccesserBuildConfig {
public:
    // HYPOTHESIS: one motion and one command per thread (only this article uses these counts).
    typedef soMotionModuleBuildConfig<1, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soVisibilityModuleBuildConfig<soVisibilityModuleImpl, 1> VisibilityModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0> AnimCmdModuleSubBuildConfig;
};

class wnSnakeRgb6Clip : public wnWeaponBuilder<wnSnakeRgb6ClipModuleAccesserBuildConfig> {
public:
    const wnSnakeRgb6ClipParam* m_param;         // +0x1F14
    wnSnakeRgb6ClipParamAccesser m_paramAccesser; // +0x1F18

    wnSnakeRgb6Clip(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6ClipData* data);
    virtual ~wnSnakeRgb6Clip() { }
    void activate(int founderTaskId, int finalResourceId);
};
static_assert(sizeof(wnSnakeRgb6Clip) == 0x1F44, "wnSnakeRgb6Clip layout is wrong!");

// The grenade launcher's grenade (parameter accesser kind 0x8A): three statuses, a camera, and its own 3D flight energy
// (kinetic energy 2).
// HYPOTHESIS: meaning of the parameters.
struct wnSnakeRgb6BulletParam {
    s32 unk0;
    float unk4;
};
struct wnSnakeRgb6BulletData {
    s32 m_resGroupNo;
    u8 unk4[0x30];
    const wnSnakeRgb6BulletParam* m_param; // +0x34
};

class wnSnakeRgb6BulletParamAccesser : public wnExtendParamAccesser<3999, 1, 23999, 1, 0, 0> {
public:
    wnSnakeRgb6BulletParamAccesser(const wnSnakeRgb6BulletParam* param) : wnExtendParamAccesser<3999, 1, 23999, 1, 0, 0>(0x8A) {
        m_floats[0] = &param->unk4;
        m_ints[0] = &param->unk0;
    }
    virtual ~wnSnakeRgb6BulletParamAccesser() { }
};

class wnSnakeRgb6BulletModuleAccesserBuildConfig : public wnSnakeLadderModuleAccesserBuildConfig {
public:
    typedef soMotionModuleBuildConfig<2, soMotionModuleImpl, 0, 0, soTransitionModuleBuildConfig<wnMotionTransitionTypeList>,
                                      soMotionAnimObjCacheModuleBuildConfig<0, soMotionAnimObjCacheModuleNull> > MotionModuleBuildConfig;
    typedef soCameraModuleBuildConfigNoSubject<soCameraModuleSimple> CameraModuleBuildConfig;
    typedef wnStatusModuleBuildConfig<3, soGeneralWorkBuildConfig<2, 2, 1>, 3, soTransitionModuleBuildConfig<wnStatusTransitionTypeList> >
        StatusModuleBuildConfig;
    typedef wnAnimCmdModuleSubBuildConfigDefault<1, 3, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0> AnimCmdModuleSubBuildConfig;
};

class wnSnakeRgb6Bullet : public wnWeaponBuilder<wnSnakeRgb6BulletModuleAccesserBuildConfig> {
public:
    const wnSnakeRgb6BulletParam* m_param;         // +0x1F1C
    wnSnakeRgb6BulletParamAccesser m_paramAccesser; // +0x1F20
    soKineticEnergy3f m_energy3f;                  // +0x1F50: kinetic energy 2, the flight
    Vec3f unk1F98;                                 // HYPOTHESIS: not written by the constructor

    wnSnakeRgb6Bullet(s32 articleId, const wnArticleBuildInfo& info, const wnSnakeRgb6BulletData* data);
    virtual ~wnSnakeRgb6Bullet() { }
    // sora_melee fn_27_3B5B50. HYPOTHESIS: name and the pointer parameters (muzzle position, aimed point).
    void activate(int founderTaskId, int finalResourceId, int team, const Vec3f* shootPos, Vec3f* target);
};
static_assert(sizeof(wnSnakeRgb6Bullet) == 0x1FA4, "wnSnakeRgb6Bullet layout is wrong!");

// The pools and the mediator under the original's names (RTTI): one soInstancePool level per article id over the kind info of the
// owner (category 0, the fighter kind).
typedef soKindInfoGeneric<0, Fighter_Snake> ftSnakeArticleKindInfo;
typedef soInstancePoolInfo<wnSnakeMine, 1, wnInstanceHolder, soIntToType<0> > ftSnakeMineInfo;
typedef soInstancePoolInfo<wnSnakeTrenchMortar, 1, wnInstanceHolder, soIntToType<1> > ftSnakeTrenchMortarInfo;
typedef soInstancePoolInfo<wnSnakeRpg7, 1, wnInstanceHolder, soIntToType<2> > ftSnakeRpg7Info;
typedef soInstancePoolInfo<wnSnakeCypher, 1, wnInstanceHolder, soIntToType<3> > ftSnakeCypherInfo;
typedef soInstancePoolInfo<wnSnakeC4, 1, wnInstanceHolder, soIntToType<4> > ftSnakeC4Info;
typedef soInstancePoolInfo<wnSnakeC4Switch, 1, wnInstanceHolder, soIntToType<5> > ftSnakeC4SwitchInfo;
typedef soInstancePoolInfo<wnSnakeNikita, 1, wnInstanceHolder, soIntToType<6> > ftSnakeNikitaInfo;
typedef soInstancePoolInfo<wnSnakeLadder, 1, wnInstanceHolder, soIntToType<7> > ftSnakeLadderInfo;
typedef soInstancePoolInfo<wnSnakeRgb6, 1, wnInstanceHolder, soIntToType<8> > ftSnakeRgb6Info;
typedef soInstancePoolInfo<wnSnakeRgb6Sight, 1, wnInstanceHolder, soIntToType<9> > ftSnakeRgb6SightInfo;
typedef soInstancePoolInfo<wnSnakeRgb6Clip, 1, wnInstanceHolder, soIntToType<10> > ftSnakeRgb6ClipInfo;
typedef soInstancePoolInfo<wnSnakeRgb6Bullet, 1, wnInstanceHolder, soIntToType<11> > ftSnakeRgb6BulletInfo;
typedef soInstancePoolInfo<wnSimple, 2, wnInstanceHolder, soIntToType<12> > ftSnakeSimpleInfo;
typedef soTypeList<ftSnakeSimpleInfo, soTypeListNullType> ftSnakeArticleList12;
typedef soTypeList<ftSnakeRgb6BulletInfo, ftSnakeArticleList12> ftSnakeArticleList11;
typedef soTypeList<ftSnakeRgb6ClipInfo, ftSnakeArticleList11> ftSnakeArticleList10;
typedef soTypeList<ftSnakeRgb6SightInfo, ftSnakeArticleList10> ftSnakeArticleList9;
typedef soTypeList<ftSnakeRgb6Info, ftSnakeArticleList9> ftSnakeArticleList8;
typedef soTypeList<ftSnakeLadderInfo, ftSnakeArticleList8> ftSnakeArticleList7;
typedef soTypeList<ftSnakeNikitaInfo, ftSnakeArticleList7> ftSnakeArticleList6;
typedef soTypeList<ftSnakeC4SwitchInfo, ftSnakeArticleList6> ftSnakeArticleList5;
typedef soTypeList<ftSnakeC4Info, ftSnakeArticleList5> ftSnakeArticleList4;
typedef soTypeList<ftSnakeCypherInfo, ftSnakeArticleList4> ftSnakeArticleList3;
typedef soTypeList<ftSnakeRpg7Info, ftSnakeArticleList3> ftSnakeArticleList2;
typedef soTypeList<ftSnakeTrenchMortarInfo, ftSnakeArticleList2> ftSnakeArticleList1;
typedef soTypeList<ftSnakeMineInfo, ftSnakeArticleList1> ftSnakeArticleList;

// The hierarchy below each level and the level itself.
typedef soLineHierarchy<ftSnakeArticleList12, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 12> ftSnakeSimplePool;
typedef soLineHierarchy<ftSnakeArticleList11, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 11> ftSnakeRgb6BulletPool;
typedef soLineHierarchy<ftSnakeArticleList10, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 10> ftSnakeRgb6ClipPool;
typedef soLineHierarchy<ftSnakeArticleList9, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 9> ftSnakeRgb6SightPool;
typedef soLineHierarchy<ftSnakeArticleList8, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 8> ftSnakeRgb6Pool;
typedef soLineHierarchy<ftSnakeArticleList7, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 7> ftSnakeLadderPool;
typedef soLineHierarchy<ftSnakeArticleList6, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 6> ftSnakeNikitaPool;
typedef soLineHierarchy<ftSnakeArticleList5, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 5> ftSnakeC4SwitchPool;
typedef soLineHierarchy<ftSnakeArticleList4, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 4> ftSnakeC4Pool;
typedef soLineHierarchy<ftSnakeArticleList3, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 3> ftSnakeCypherPool;
typedef soLineHierarchy<ftSnakeArticleList2, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 2> ftSnakeRpg7Pool;
typedef soLineHierarchy<ftSnakeArticleList1, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 1> ftSnakeTrenchMortarPool;
typedef soLineHierarchy<ftSnakeArticleList, soInstancePool, soInstancePoolRoot, ftSnakeArticleKindInfo, 0> ftSnakeMinePool;
typedef soInstancePool<ftSnakeMineInfo, ftSnakeTrenchMortarPool, ftSnakeArticleKindInfo, 0> ftSnakeMineLevel;
typedef soInstancePool<ftSnakeTrenchMortarInfo, ftSnakeRpg7Pool, ftSnakeArticleKindInfo, 1> ftSnakeTrenchMortarLevel;
typedef soInstancePool<ftSnakeRpg7Info, ftSnakeCypherPool, ftSnakeArticleKindInfo, 2> ftSnakeRpg7Level;
typedef soInstancePool<ftSnakeCypherInfo, ftSnakeC4Pool, ftSnakeArticleKindInfo, 3> ftSnakeCypherLevel;
typedef soInstancePool<ftSnakeC4Info, ftSnakeC4SwitchPool, ftSnakeArticleKindInfo, 4> ftSnakeC4Level;
typedef soInstancePool<ftSnakeC4SwitchInfo, ftSnakeNikitaPool, ftSnakeArticleKindInfo, 5> ftSnakeC4SwitchLevel;
typedef soInstancePool<ftSnakeNikitaInfo, ftSnakeLadderPool, ftSnakeArticleKindInfo, 6> ftSnakeNikitaLevel;
typedef soInstancePool<ftSnakeLadderInfo, ftSnakeRgb6Pool, ftSnakeArticleKindInfo, 7> ftSnakeLadderLevel;
typedef soInstancePool<ftSnakeRgb6Info, ftSnakeRgb6SightPool, ftSnakeArticleKindInfo, 8> ftSnakeRgb6Level;
typedef soInstancePool<ftSnakeRgb6SightInfo, ftSnakeRgb6ClipPool, ftSnakeArticleKindInfo, 9> ftSnakeRgb6SightLevel;
typedef soInstancePool<ftSnakeRgb6ClipInfo, ftSnakeRgb6BulletPool, ftSnakeArticleKindInfo, 10> ftSnakeRgb6ClipLevel;
typedef soInstancePool<ftSnakeRgb6BulletInfo, ftSnakeSimplePool, ftSnakeArticleKindInfo, 11> ftSnakeRgb6BulletLevel;
typedef soInstancePool<ftSnakeSimpleInfo, soInstancePoolRoot, ftSnakeArticleKindInfo, 12> ftSnakeSimpleLevel;

// The founders of the slots and the items of slots 13 and 14, from the RTTI string.
class ftSnake;
typedef soArticleMediatorAssignmentInfo<ftSnake, soArticleMediatorAssignmentNull> ftSnakeArticleAssignment;
typedef soArticleMediatorAssignmentInfo<ftSnake, ftSnake> ftSnakeArticleAssignmentShoot;
typedef soTypeList<ftSnakeArticleAssignmentShoot, soTypeList<ftSnakeArticleAssignment, soTypeList<ftSnakeArticleAssignment,
    soTypeList<ftSnakeArticleAssignmentShoot, soTypeList<ftSnakeArticleAssignmentShoot, soTypeList<ftSnakeArticleAssignment,
    soTypeList<ftSnakeArticleAssignment, soTypeList<ftSnakeArticleAssignment, soTypeList<ftSnakeArticleAssignment,
    soTypeList<ftSnakeArticleAssignment, soTypeList<ftSnakeArticleAssignment, soTypeList<ftSnakeArticleAssignment,
    soTypeList<ftSnakeArticleAssignment, soTypeList<ftSnakeArticleAssignmentShoot, soTypeList<ftSnakeArticleAssignmentShoot, soTypeListNullType> > > > > > > > > > > > > > > ftSnakeArticleAssignmentList;
template <int ItemKind, int Num> struct soArticleMediatorItemInfo { };
typedef soTypeList<soArticleMediatorItemInfo<0x59, 2>, soTypeList<soArticleMediatorItemInfo<0x53, 1>, soTypeListNullType> > ftSnakeArticleItemList;

template <class PoolList, class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl;

// Counts the articles a check accepts and refuses (map: soEachCounter<bool (soArticle&)>::operator()<wnSimple>).
template <class Check>
struct soEachCounter {
    Check* m_check;
    s32 m_trueNum;
    s32 m_falseNum;
    soEachCounter(Check* check) : m_check(check), m_trueNum(0), m_falseNum(0) { }
    template <class T>
    bool operator()(T& instance) {
        if (m_check(instance) == true) {
            ++m_trueNum;
        } else {
            ++m_falseNum;
        }
        return true;
    }
};

// BYTES, link order: a function of its own under the mediator's member; the pools' weak lookups then come out innermost level first.
template <class Pool, class Mediator>
inline s32 ftSnakeSlotActiveNum(Mediator* mediator, const soIntToType<0>&, const soIntToType<0>&) {
    soEachCounter<bool(soArticle&)> counter(soArticle::checkActivate);
    for (s32 i = 0; i < Pool::Num; ++i) {
        soEachCounter<bool(soArticle&)>* c = &counter;
        if (!(*c)(*static_cast<Pool&>(mediator->m_pools).getSub().getInstanceAt(i))) {
            break;
        }
    }
    return counter.m_trueNum;
}

// BYTES: the form for this article list stays a template, so that its members come out in the template sweep.
template <class AssignmentList, class KindInfo, class Extra>
class soArticleMediatorImpl<ftSnakeArticleList, AssignmentList, KindInfo, Extra> : public soArticleMediator {
public:
    // Public: the slot functions (wnArticleSlot*, wn/wn_article_pool.h) read the pool chain, and MWCC does not take
    // WN_ARTICLE_SLOT_FRIENDS in a class template.
    ftSnakeMinePool m_pools;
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
        return ftSnakeSlotActiveNum<Pool>(this, slot, level);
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
typedef soArticleMediatorImpl<ftSnakeArticleList, ftSnakeArticleAssignmentList, ftSnakeArticleKindInfo, ftSnakeArticleItemList>
    ftSnakeArticleMediator;

// The lists of the module live in sora_melee (only declared here).
FT_DOL_ARRAY_VECTOR(soArticle*, 7);

typedef wnArticleManageModuleBuilder<ftSnakeArticleMediator, 7> ftSnakeArticleManageModuleBuilder;
static_assert(sizeof(ftSnakeArticleManageModuleBuilder) == 0x249E4, "Snake article manage builder layout is wrong!");
