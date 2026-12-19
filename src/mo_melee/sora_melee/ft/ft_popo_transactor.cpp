// The ice shot is the real class (its builder is a base), so its RTTI and its builder's are emitted here for the
// dynamic_casts as in the original.
#define SO_COLLISION_GROUP_ALIGNED
#define FT_MODULE_BUILDER
#define SO_DAMAGE_OBSERVER_GENERIC_BASE
#define SO_DAMAGE_USER_DTOR
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_KINETIC_GENERIC_BUILDER
#define WN_KINETIC_NORMAL_HOLDER_DEFAULT
#define WN_KINETIC_NORMAL_EXTERN
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define WN_MARIO_FIREBALL_UNIT
#define WN_ZELDA_LIGHTING_BOW_UNIT
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define FT_POOL_ROOT_NONPOLYMORPHIC
#define WN_ANIMCMD_RESET_MODE_BOX
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_ANIMCMD_STACK_PTR
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#define MT_VEC3F_ADD_Z_FRESH
#define FT_KIRBY_ARTICLE_POOLS // ftData::unk64, the pool of Kirby's simple-article data
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#include <StaticAssert.h>
#include <ft/iceclimber/ft_iceclimber_transactor.h>
#include <wn/wn_module_accesser_builder.h>
#include <wn/zelda/wn_zelda_lighting_bow.h>
#include <wn/popo/wn_popo_ice_shot.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/so_module_accesser.h>
#include <wn/wn_simple_info.h>

// The simple article (wn/wn_simple.h needs the builder chain): the members this unit uses.
class wnSimple : public Weapon {
public:
    void activate(s32 founderTaskId, s32 resourceId, const wnSimpleData* data, bool unk0, bool unk1,
                  const Vec3f& position, s32 unk2, s32 unk3, s32 unk4, bool unk5, bool unk6, s32 unk7, s32 unk8,
                  bool unk9, s32 unk10, s32 unk11, bool unk12);
};


ftPopoTransactor::ftPopoTransactor() { }
ftPopoTransactor::~ftPopoTransactor() { }

// Any situation but the air (2) clears work flag 0x1200003d.
void ftPopoTransactor::notifyEventChangeSituation(int situationKind, int prevSituationKind, soModuleAccesser* moduleAccesser) {
    if (situationKind != 2) {
        moduleAccesser->getWorkManageModule().offFlag(0x1200003d);
    }
}

// The ice shot is article 0xd; Kirby's copy also draws simple article 0xe with entry 10 of Kirby's simple-article data.
bool ftPopoTransactor::activeArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xd) {
        wnPopoIceShot* shot = dynamic_cast<wnPopoIceShot*>(article);
        if (shot == NULL) {
            return false;
        }
        return activeArticle1(shot, acc,
            dynamic_cast<ftResourceIdAccesserImpl&>(*acc->getResourceModule().getResourceIdAccesser()).getKirbyResId(Fighter_Popo));
    }
    if (article->getArticleId() == 0xe) {
        int founderTaskId;
        wnSimple* simple;
        soResourceModule* resource;
        simple = dynamic_cast<wnSimple*>(article);
        if (simple == NULL) {
            return false;
        }
        Vec3f zero(0.0f, 0.0f, 0.0f);
        resource = &acc->getResourceModule();
        founderTaskId = acc->getStageObject().m_taskId;
        simple->activate(founderTaskId,
            dynamic_cast<ftResourceIdAccesserImpl&>(*resource->getResourceIdAccesser()).getKirbyResId(Fighter_Popo),
            &(*g_ftCommonDataAccesser.getData(Fighter_Kirby)->unk64)[10], false, false, zero,
            0xffff, 0xffff, 0, true, false, -1, 0, false, 2, 0, false);
        return true;
    }
    return false;
}

// The ice shot starts at the top node, pushed forward by the muzzle offset (scaled with the fighter) on the ground's plane;
// work int 0x10000041 is handed to the shot.
bool ftPopoTransactor::activeArticle1(wnPopoIceShot* weapon, soModuleAccesser* acc, u32 etcResId) {
    Vec3f pos = acc->getModelModule().getNodeGlobalPosition(0, false);
    float offsetY = acc->getConstantFloatKirby(0xfa3);
    float dir = acc->getPostureModule().getLr() < 0.0f ? -1 : 1;
    float offsetX = acc->getConstantFloatKirby(0xfa2);
    Vec3f offset(offsetX * dir, offsetY, 0.0f);
    Vec3fScale(&offset, &offset, acc->getPostureModule().getScale());
    Vec3fAdd(&pos, &pos, &offset);
    pos.m_z = acc->getGroundModule().getZ();
    soPostureModule& posture = acc->getPostureModule();
    soTeamModule& team = acc->getTeamModule();
    int taskId = acc->getStageObject().getTaskId();
    weapon->activate(taskId, etcResId, team.getTeam()->getNo(), &pos, posture.getLr(), acc->getWorkManageModule().getInt(0x10000041));
    return true;
}

// The ice shot is article 0xd.
bool ftPopoTransactor::shootArticle(soArticle* article, soModuleAccesser* acc) {
    if (article->getArticleId() == 0xd) {
        wnPopoIceShot* shot = dynamic_cast<wnPopoIceShot*>(article);
        if (shot == NULL) {
            return false;
        }
        shot->shoot();
        return false;
    }
    return false;
}
