#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define SO_COLLISION_GROUP_ALIGNED // BYTES: the attack builder of this unit places its group array 4-aligned
#define SO_ARTICLE_EVENT_OBSERVER_FULL // the builder constructor expands the full observer list constructor
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_ARTICLE_ANIMCMD_INT // BYTES: the builder vtable takes Weapon's int-index notifyEventAnimCmd thunk, as in the original
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#include <wn/wn_module_accesser_builder.h>
#include <wn/pikachu/wn_pikachu_thunder_jolt.h>
#include <wn/wn_class_info_impl.h>
#include <so/so_module_accesser.h>
#include <so/status/so_status_module_impl.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

wnPikachuThunderJolt::wnPikachuThunderJolt(s32 articleId, const wnArticleBuildInfo& info, const wnPikachuThunderJoltData* data) :
    wnWeaponBuilder<wnPikachuThunderJoltModuleAccesserBuildConfig>(
        "PikachuThunderJolt", articleId, info,
        wnModuleAccesserBuildData(9, data, info.getHeapModule()->getInstanceHeap(),
            info.getHeapModule()->getNWModelInstanceHeap(), info.getHeapModule()->getNWMotionInstanceHeap(),
            static_cast<u8>(data->m_resGroupNo), -1, &g_soParamAccesserNull, 0, 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param) {
    Weapon::deactivate(false);
}

ftOpaqueGenerateArticleManageModuleBuilder<0x6C, 9>::ftOpaqueGenerateArticleManageModuleBuilder(soModuleAccesser* acc) :
    m_articles(), m_observers(1, 0),
    m_module(acc, &m_articles, soSingletonHolder<soArticleMediatorNull>::getInstance(), &m_observers) { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPikachuThunderJoltModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>

// Registers the Pikachu thunder jolt article (kind 9) in the class info table during static initialization.
wnClassInfoImpl<9, wnPikachuThunderJolt, wnPikachuThunderJoltData> g_wnPikachuThunderJoltClassInfo;

#include <so/stageobject.h>
#include <so/kinetic/so_kinetic_energy.h>
// TODO: clean up, give variables real names
namespace jj_324C2C {
extern "C" void* fn_27_324C2C(void* self) {
    return reinterpret_cast<u8*>(self) + 0x7f8;
}
}

// TODO: clean up, give variables real names
namespace jj_325794 {
extern "C" void* fn_27_325794(void* self) {
    return reinterpret_cast<u8*>(self) + 0x30;
}
}

// TODO: clean up, give variables real names
namespace jj_32579C {
typedef unsigned char u8;
typedef int s32;

struct Base {
    void* m_v0;
    u8 m_flag;
};

struct fnSub : Base {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23();
    virtual void f24(); virtual void f25();
    void* m_self;
    s32 m_6;
    void* m_p18;
    s32 m_one;
    void* m_p1c;
    s32 m_one2;
};

struct fnOuter {
    u8 pad[0x20];
    fnSub sub;
};

extern "C" {
extern char __vt__19soGeneralWorkSimple[];

void* fn_27_32579C(fnOuter* p) {
    fnSub* s = &p->sub;
    s->m_flag = 0;
    s->m_self = p;
    *(void**)((char*)s + 8) = __vt__19soGeneralWorkSimple;
    s->m_v0 = (char*)__vt__19soGeneralWorkSimple + 8;
    s->m_6 = 6;
    s->m_p18 = (char*)p + 0x18;
    s->m_one = 1;
    s->m_p1c = (char*)p + 0x1c;
    s->m_one2 = 1;
    s->f25();
    return p;
}
}
}

// TODO: clean up, give variables real names
namespace jj_3259F0 {
extern "C" void* fn_27_3259F0(void* self) {
    return reinterpret_cast<u8*>(self) + 0x20;
}
}

// TODO: clean up, give variables real names
namespace jj_325C8C {
struct Flags {
    unsigned char first : 1, second : 1, third : 1, fourth : 1;
    unsigned char fifth : 1, sixth : 1, seventh : 1, eighth : 1;
    unsigned char ninth : 1, tenth : 1, reserved : 6;
};
struct Init {
    int resource, team, teamOwner, teamAnother, index, owner, reserved0, reserved1;
    Vec3f position;
    float facing;
    int parameter, variant, situation, status, reserved2, motion, reserved3;
    Flags flags;
};
struct LaunchParam { int first; float angle; float power; };
extern "C" {
extern char __RTTI__21wnKineticEnergyNormal[], __RTTI__15soKineticEnergy[];
void activate__6WeaponFP14wnActivateDesc(void*, const Init*);
void* __dynamic_cast(void*, long, const void*, const void*, long);
double sin(double);
double cos(double);
}
static inline const LaunchParam* getLaunchParam(const StageObject* object) {
    return *reinterpret_cast<const LaunchParam* const*>(reinterpret_cast<const char*>(object) + 0x1F90);
}
static inline void finish(StageObject* object, int workValue, float facing) {
    soModuleAccesser* acc = object->m_moduleAccesser;
    soWorkManageModule& work = acc->getWorkManageModule();
    work.setInt(getLaunchParam(object)->first, 0x10000003);
    work.setInt(getLaunchParam(object)->first, 0x10000004);
    soKineticEnergy* kinetic = acc->getKineticModule().getEnergy(0);
    char* energy = static_cast<char*>(__dynamic_cast(kinetic, 0, __RTTI__21wnKineticEnergyNormal, __RTTI__15soKineticEnergy, 1));
    float angle = getLaunchParam(object)->angle;
    float power = getLaunchParam(object)->power;
    float vy = power * (float)sin(angle);
    float vx = facing * (power * (float)cos(angle));
    Vec2f velocity(vx, vy);
    *reinterpret_cast<Vec2f*>(energy + 0x8) = velocity;
    acc->getStatusModule().changeStatusForce(0, acc);
    acc->getWorkManageModule().setInt(workValue, 0x10000005);
}
extern "C" void activate__20wnPikachuThunderJoltFiUlP5Vec3fiif(StageObject* object, int resource, int team, const Vec3f* position,
    int parameter, int workValue, float facing) {
    Init init;
    init.resource = resource;
    init.team = team;
    init.teamOwner = team;
    init.teamAnother = team;
    init.index = -1;
    init.owner = -1;
    init.reserved0 = 0;
    init.reserved1 = 0;
    __memcpy(&init.position, position, sizeof(Vec3f));
    init.facing = facing;
    init.parameter = parameter;
    init.variant = 0;
    init.situation = 2;
    init.status = 0x80;
    init.reserved2 = 0;
    init.motion = 0x35f;
    init.reserved3 = 0;
    init.flags.first = 1;
    init.flags.second = 0;
    init.flags.third = 0;
    init.flags.fourth = 0;
    init.flags.fifth = 1;
    init.flags.sixth = 0;
    init.flags.seventh = 0;
    init.flags.eighth = 0;
    init.flags.ninth = 0;
    init.flags.tenth = 0;
    activate__6WeaponFP14wnActivateDesc(object, &init);
    finish(object, workValue, facing);
}
}

// HYPOTHESIS: the command of type 6 hangs the generated article of this kind on the parent link, the type is the
// command's own and the group is the filter the weapon base class applies.
bool wnPikachuThunderJolt::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    if (Weapon::notifyEventAnimCmd(acmd, moduleAccesser, unk3)) {
        return true;
    }
    s8 type = acmd->getType();
    s8 group = acmd->getGroup();
    if (isObserv(group) == false) {
        return false;
    }
    if (type <= -1 || type >= 0xb) {
        return false;
    }
    switch (type) {
    case 6: {
        soModuleAccesser* acc = m_moduleAccesser;
        int id = acc->getWorkManageModule().getInt(0x10000005);
        if (id != -1) {
            acc->getLinkModule().generateArticleLinkParents(3, id, acc);
        }
        return true;
    }
    }
    return false;
}

#include <wn/pikachu/wn_pikachu_thunder_jolt2.h>
#include <so/ground/so_ground_module_impl.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/team/so_team_module.h>

extern "C" void fn_27_327E0C(wnPikachuThunderJolt2* jolt2, int founderTaskId, int resourceId, const Vec3f& pos, int team, float lr);

// HYPOTHESIS: the second stage starts at the ground position, facing out of a wall when the ground normal is nearly flat.
bool wnPikachuThunderJolt::activeArticle(wnPikachuThunderJolt2* jolt2, soModuleAccesser* acc) {
    if (dynamic_cast<wnPikachuThunderJolt*>(&acc->getStageObject()) == NULL) {
        return false;
    }
    soPostureModule& posture = acc->getPostureModule();
    soGroundModule& ground = acc->getGroundModule();
    float lr = posture.getLr();
    Vec3f pos = ground.getCorrectPos(0);
    Vec2f normal = ground.getTouchNormal(0xff, 0);
    Vec2f dir = normal;
    if (-0.05f <= dir.m_y && dir.m_y <= 0.05f) {
        lr *= -1.0f;
    }
    soTeamModule& teamModule = acc->getTeamModule();
    soResourceModule& resourceModule = acc->getResourceModule();
    int founderTaskId = acc->getStageObject().m_taskId;
    fn_27_327E0C(jolt2, founderTaskId, resourceModule.getResourceIdAccesser()->getAnmResId(), pos, teamModule.getTeam()->getNo(), lr);
    jolt2->setPosition(&pos, &dir, true, lr);
    return false;
}
