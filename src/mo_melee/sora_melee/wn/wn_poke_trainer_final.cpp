#define SO_ARRAY_VECTOR_NATIVE // BYTES: the original declaration order of the array vector members (so_array.h)
#define SO_ARRAY_VECTOR_SIZE_CTOR_BELOW // BYTES: the size constructor below the class, so the vector vtables come with the pending members (so_array.h)
#define WN_ANIMCMD_SUB_BUILDER_LATE // BYTES: the weak anim cmd sub builder constructor is emitted after the module builders
#define WN_PARAM_CUSTOMIZE_INLINE_DTOR // BYTES: the builder destructors expand the empty param customize module destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR // BYTES: the empty soParamAccesser base destructor is inlined in sora_melee
#define WN_MARIO_FIREBALL_UNIT // the sora_melee article unit mode shared with the Mario fireball (builders out of line)
#define WN_ZELDA_LIGHTING_BOW_UNIT // the member layout and constructor of the module builder of this unit mode
#define WN_POKE_TRAINER_FINAL_UNIT
#define FT_MODULE_BUILDER
#define FT_SHADOW_BUILDER_CTOR_LATE
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_WEAPON_NO_COMMON_ENERGIES
#define WN_STATUS_NO_TAIL
#define WN_TRANSITION_CTOR_INLINE
#define WN_ANIMCMD_RESET_MODE_BOX
#define WN_ANIMCMD_PRESENTER_LOCAL_STORE
#define WN_ANIMCMD_STACK_PTR
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define SO_NULLABLE_INLINE_CTOR
#define SO_OTHER_ANIM_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define FT_POKETRAINER_MOTION_DTOR
#define FT_POKETRAINER_ATTACK_SEVEN
#define WN_POKE_TRAINER_FINAL_ATTACK_DEPENDENT // BYTES: the attack builder vectors are named at instantiation (wn_module_accesser_builder.h)
#include <wn/wn_module_accesser_builder.h>
#include <wn/poke/wn_poke_trainer_final.h>
#include <so/so_module_accesser.h>
#include <so/collision/so_collision_attack_module_impl.h>
#include <so/model/so_model_module_impl.h>
#include <so/status/so_status_module_impl.h>
#include <so/so_slow.h>
#include <so/so_value_accesser.h>
#include <gf/gf_task_scheduler.h>
#include <wn/wn_activate_desc.h>

// BYTES: the empty base destructors that sora_melee always expands (they have no out-of-line copy there).
inline soTeam::~soTeam() { }
inline soSound3dGeneratorAccesserImpl::~soSound3dGeneratorAccesserImpl() { }
inline soResourceIdAccesser::~soResourceIdAccesser() { }

#pragma push
#pragma pool_data off
wnPokeTrainerFinal::wnPokeTrainerFinal(s32 articleId, const wnArticleBuildInfo& info, const wnPokeTrainerFinalData* data) :
    wnWeaponBuilder<wnPokeTrainerFinalModuleAccesserBuildConfig>(
        "PokeTrainerFinal", articleId, info,
        wnModuleAccesserBuildData(0x12, data, info.getHeapModule()->getInstanceHeap(), static_cast<Heaps::HeapType>(0x1F), // HYPOTHESIS: heap type of the model instances
                                  info.getHeapModule()->getNWMotionInstanceHeap(), static_cast<u8>(data->m_resGroupNo), -1,
                                  &m_paramAccesser, reinterpret_cast<s32>(data->unk38), 0, 0, 0, 0, 0, 0)),
    m_param(data->m_param), m_paramAccesser(data->m_param) {
    Weapon::deactivate(false);
}
#pragma pop

wnPokeTrainerFinalParamAccesser::~wnPokeTrainerFinalParamAccesser() { }

#define WN_ZELDA_LIGHTING_BOW_BUILDER_CONFIG wnPokeTrainerFinalModuleAccesserBuildConfig
#include <wn/zelda/wn_zelda_lighting_bow_builder_ctor.h>
template <>
wnAnimCmdModuleSubBuilder<wnPokeTrainerFinalModuleAccesserBuildConfig::AnimCmdModuleSubBuildConfig>::wnAnimCmdModuleSubBuilder(
    soModuleAccesser* acc, const soModuleAccesserBuildData& bd) :
    m_unit0(acc, bd.getAnimCmdData(0, 0), bd.getAnimCmdData(0, 1), bd.getAnimCmdData(0, 2)),
    m_unit1(acc, bd.getAnimCmdData(1, 0), bd.getAnimCmdData(1, 1), bd.getAnimCmdData(1, 2)),
    m_unit2(acc, bd.getAnimCmdData(2, 0), bd.getAnimCmdData(2, 1), bd.getAnimCmdData(2, 2)),
    m_unit3(acc, bd.getAnimCmdData(3, 0), bd.getAnimCmdData(3, 1), bd.getAnimCmdData(3, 2)),
    m_unit4(acc),
    m_unit5(acc, bd.getAnimCmdData(5, 0), bd.getAnimCmdData(5, 1), bd.getAnimCmdData(5, 2)) { }

template <typename BC>
soShadowModuleBuilder<BC>::soShadowModuleBuilder(soModuleAccesser* acc) : m_module(acc, 10.0f, 0) { }
template soShadowModuleBuilder<wnPokeTrainerFinalModuleAccesserBuildConfig::ShadowModuleBuildConfig>::soShadowModuleBuilder(soModuleAccesser* acc);

// HYPOTHESIS: the Final Smash interface task (if_pokemon_final_task.cpp, no source yet); only its task id and its two
// unnamed functions are referenced here.
class IfPokemonFinalTask : public gfTask {
public:
    virtual ~IfPokemonFinalTask();
    void fn_27_38A164(int index);
};
// The unnamed creator of the interface task (if_pokemon_final_task.cpp). HYPOTHESIS: the data file, a heap type, a flag.
extern "C" IfPokemonFinalTask* fn_27_389E84(void* data, int heapType, int flag);

void wnPokeTrainerFinal::activate(int founderTaskId, int ownerTaskId, int kind, int resourceId, u32 anmResId, int team,
                                  const Vec3f* pos, float lr) {
    wnActivateDesc desc(founderTaskId, resourceId, resourceId, resourceId, -1, -1, 0, 0, *pos, lr, team, 0, 2, 0x80, 0,
                        0, 0);
    desc.flagsHigh = 1;
    desc.flagsMidHigh = 0;
    desc.flagsMidLow = 1;
    desc.flag4DBit7 = 0;
    desc.flag4DBit6 = 0;
    desc.unk44 = 0x40;
    desc.flagsLowNibble = 0;
    Weapon::activate(&desc);
    m_moduleAccesser->getResourceModule().getResourceIdAccesser()->setAnmResId(anmResId);
    if (m_moduleAccesser->getGroundModule().attachGround(0) == true) {
        m_moduleAccesser->getSituationModule().setKind(static_cast<SituationKind>(0), false);
        m_moduleAccesser->getGroundModule().setCorrect(static_cast<soGroundShapeImpl::CorrectKind>(2), 0);
    } else {
        m_moduleAccesser->getSituationModule().setKind(static_cast<SituationKind>(2), false);
    }
    if (m_moduleAccesser->getLinkModule().link(5, ownerTaskId) == true) {
        m_moduleAccesser->getLinkModule().setAttribute(5, static_cast<soLinkConnection::Attribute>(2), true);
        float scale = m_moduleAccesser->getLinkModule().getLinkScale();
        m_moduleAccesser->getPostureModule().setOwnerScale(scale);
        m_moduleAccesser->getLinkModule().setAttribute(5, static_cast<soLinkConnection::Attribute>(2), false);
        m_moduleAccesser->getLinkModule().setAttribute(5, static_cast<soLinkConnection::Attribute>(0xE), true);
    }
    int pokemon0;
    int pokemon1;
    int pokemon2;
    int pokemon3;
    int pokemon4;
    int pokemon5;
    if (kind == 0) {
        pokemon0 = 0;
        pokemon1 = 3;
        pokemon2 = 6;
        pokemon3 = 9;
        pokemon4 = 0xC;
        pokemon5 = 0xF;
    } else if (kind == 1) {
        pokemon0 = 2;
        pokemon1 = 5;
        pokemon2 = 8;
        pokemon3 = 0xB;
        pokemon4 = 0xE;
        pokemon5 = 0x11;
    } else if (kind == 2) {
        pokemon0 = 1;
        pokemon1 = 4;
        pokemon2 = 7;
        pokemon3 = 0xA;
        pokemon4 = 0xD;
        pokemon5 = 0x10;
    }
    m_moduleAccesser->getWorkManageModule().setInt(pokemon0, 0x10000005);
    m_moduleAccesser->getWorkManageModule().setInt(pokemon1, 0x10000006);
    m_moduleAccesser->getWorkManageModule().setInt(pokemon2, 0x10000007);
    m_moduleAccesser->getWorkManageModule().setInt(pokemon3, 0x10000008);
    m_moduleAccesser->getWorkManageModule().setInt(pokemon4, 0x10000009);
    m_moduleAccesser->getWorkManageModule().setInt(pokemon5, 0x1000000A);
    m_moduleAccesser->getWorkManageModule().setInt(kind, 0x1000000C);
    m_moduleAccesser->getStatusModule().changeStatusForce(0, m_moduleAccesser);
    m_moduleAccesser->getWorkManageModule().onFlag(0x12000000);
    m_moduleAccesser->getCameraModule().setPri(3, -1);
    u32 binResId = m_moduleAccesser->getResourceModule().getResourceIdAccesser()->getMdlResId();
    void* data = m_moduleAccesser->getResourceModule().getBinFile(binResId, 0, -1);
    if (data != nullptr) {
        IfPokemonFinalTask* task = fn_27_389E84(data, 0x1F, 1);
        if (task != nullptr) {
            m_moduleAccesser->getWorkManageModule().setInt(task->m_taskId, 0x1000000B);
            task->fn_27_38A164(0);
        }
    }
    for (int i = 0; i < 3; i++) {
        m_pokemonEffects[i].m_effectHandle = 0;
        m_pokemonEffects[i].m_attackIndex = 0;
        m_pokemonEffects[i].m_nodeId = 0;
    }
}

// HYPOTHESIS: the link event the article sends its owner when it ends, with the article position.
class wnPokeTrainerFinalEndEvent : public soLinkEventArgs {
public:
    Vec3f m_pos;
    wnPokeTrainerFinalEndEvent(int eventKind, const Vec3f& pos) : soLinkEventArgs(eventKind), m_pos(pos) { }
};

void wnPokeTrainerFinal::onDeactivate() {
    soModuleAccesser* moduleAccesser = m_moduleAccesser;
    u32 taskId = moduleAccesser->getWorkManageModule().getInt(0x1000000B);
    if (taskId != 0) {
        gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Info, taskId);
        if (task != nullptr) {
            task->exit();
        }
        m_moduleAccesser->getWorkManageModule().setInt(0, 0x1000000B);
    }
    for (u32 i = 0; i < 3; i++) {
        if (m_pokemonEffects[i].m_effectHandle != 0) {
            moduleAccesser->getEffectModule().remove(m_pokemonEffects[i].m_effectHandle);
            m_pokemonEffects[i].m_effectHandle = 0;
        }
    }
    wnPokeTrainerFinalEndEvent event(0x458, Vec3f(0.0f, 0.0f, 0.0f));
    event.m_pos = moduleAccesser->getPostureModule().getPos();
    moduleAccesser->getLinkModule().sendEventParents(3, event);
}

void wnPokeTrainerFinal::processUpdate() {
    Weapon::processUpdate();
}

void wnPokeTrainerFinal::processFixPosition() {
    soModuleAccesser* acc = m_moduleAccesser;
    Weapon::processFixPosition();
    if (!acc->getWorkManageModule().isFlag(0x22000000)) {
        int limit = soValueAccesser::getConstantInt(acc, 0x5DC0, 0);
        if (acc->getWorkManageModule().getInt(0x20000000) > limit) {
            u32 taskId = acc->getWorkManageModule().getInt(0x1000000B);
            if (taskId != 0) {
                gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Info, taskId);
                if (task != nullptr) {
                    dynamic_cast<IfPokemonFinalTask*>(task)->fn_27_38A164(1);
                }
            }
            acc->getWorkManageModule().onFlag(0x22000000);
        }
    }
    if (soSlow::getInstance()->isAdjust() == true) {
        for (u32 i = 0; i < 3; i++) {
            const u32& handle = m_pokemonEffects[i].m_effectHandle;
            if (handle == 0) {
                continue;
            }
            if (!acc->getEffectModule().isExistEffect(m_pokemonEffects[i].m_effectHandle)) {
                m_pokemonEffects[i].m_effectHandle = 0;
                if (m_pokemonEffects[i].m_attackIndex != 0) {
                    acc->getCollisionAttackModule().clear(m_pokemonEffects[i].m_attackIndex);
                    m_pokemonEffects[i].m_attackIndex = 0;
                }
                continue;
            }
            Vec3f trans = acc->getMotionModule().getNodeTranslate(m_pokemonEffects[i].m_frame, 0x12, 0, true);
            Vec3f pos = m_pokemonEffects[i].m_offset;
            pos.m_x += trans.m_z * acc->getPostureModule().getLr();
            pos.m_y += trans.m_y;
            pos.m_z += trans.m_x;
            acc->getEffectModule().setPos(m_pokemonEffects[i].m_effectHandle, &pos);
            if (m_pokemonEffects[i].m_attackIndex != 0) {
                Vec3f local = acc->getMotionModule().getNodeTranslate(m_pokemonEffects[i].m_frame, 0x12, 0, false);
                acc->getModelModule().setNodeTranslate(m_pokemonEffects[i].m_nodeId, &local);
            }
            m_pokemonEffects[i].m_frame += acc->getMotionModule().getRate();
        }
    }
}

Vec3f wnPokeTrainerFinal::getFinalPokemonPos(int index) {
    switch (m_moduleAccesser->getWorkManageModule().getInt(0x1000000C)) {
    case 0:
        if (index == 0) {
            return m_moduleAccesser->getModelModule().getNodeGlobalPosition(6, false);
        }
        return m_moduleAccesser->getModelModule().getNodeGlobalPosition(0x2D, false);
    case 1:
        if (index == 0) {
            return m_moduleAccesser->getModelModule().getNodeGlobalPosition(0x18, false);
        }
        return m_moduleAccesser->getModelModule().getNodeGlobalPosition(6, false);
    case 2:
        if (index == 0) {
            return m_moduleAccesser->getModelModule().getNodeGlobalPosition(0x18, false);
        }
        return m_moduleAccesser->getModelModule().getNodeGlobalPosition(0x2D, false);
    }
    return Vec3f(0.0f, 0.0f, 0.0f);
}

bool wnPokeTrainerFinal::notifyEventCollisionAttackCheck(u32 flags) {
    return false;
}

bool wnPokeTrainerFinal::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (isObserv(group) == false) {
        return false;
    }
    if (acmd->getType() <= 10 || acmd->getType() >= 16) {
        return Weapon::notifyEventAnimCmd(acmd, moduleAccesser, unk3);
    }
    switch (acmd->getType()) {
    case 11: {
        wnPokeTrainerFinalEndEvent event(0x458, Vec3f(0.0f, 0.0f, 0.0f));
        event.m_pos = moduleAccesser->getPostureModule().getPos();
        moduleAccesser->getLinkModule().sendEventParents(3, event);
        return true;
    }
    case 14: {
        u32 taskId = m_moduleAccesser->getWorkManageModule().getInt(0x1000000B);
        if (taskId != 0) {
            gfTask* task = gfTaskScheduler::getInstance()->getTaskById(gfTask::Category_Info, taskId);
            if (task != nullptr) {
                task->exit();
            }
            m_moduleAccesser->getWorkManageModule().setInt(0, 0x1000000B);
        }
        return true;
    }
    case 12:
        for (u32 i = 0; i < 3; i++) {
            if (m_pokemonEffects[i].m_effectHandle == 0) {
                float lr = moduleAccesser->getPostureModule().getLr();
                float z = moduleAccesser->getWorkManageModule().getFloat(0x11000003);
                float y = moduleAccesser->getWorkManageModule().getFloat(0x11000002);
                Vec3f offset(0.0f, y, z);
                Vec3f pos = moduleAccesser->getModelModule().getNodeGlobalPosition(0, &offset, false, false);
                float rot = lr > 0.0f ? moduleAccesser->getWorkManageModule().getFloat(0x11000001) :
                                         moduleAccesser->getWorkManageModule().getFloat(0x11000001) - 180.0f;
                m_pokemonEffects[i].m_effectHandle = moduleAccesser->getEffectModule().req(
                    static_cast<EfID>(0xFA0014), &pos, &Vec3f(0.0f, rot, 0.0f), 1.0f, 0, -1);
                m_pokemonEffects[i].m_offset = pos;
                m_pokemonEffects[i].m_frame = 0.0f;
                break;
            }
        }
        return true;
    case 13: {
        soCollisionAttackData data(1.0f);
        u32 index = -1, groupIndex = -1;
        soCollisionAttackModuleImpl::extractAnimCmd(soGeneralFlag<bool>(false), acmd, &data, &index, &groupIndex, moduleAccesser);
        for (u32 i = 0; i < 3; i++) {
            if (m_pokemonEffects[i].m_effectHandle != 0 && m_pokemonEffects[i].m_attackIndex == 0) {
                int k;
                for (k = 4; k < 7; k++) {
                    u32 j;
                    for (j = 0; j < 3; j++) {
                        if (k == int(m_pokemonEffects[j].m_attackIndex)) break;
                    }
                    if (j == 3) break;
                }
                m_pokemonEffects[i].m_attackIndex = k;
                m_pokemonEffects[i].m_nodeId = (data.m_nodeIndex = k - 3);
                moduleAccesser->getCollisionAttackModule().set(k, k, &data);
                break;
            }
        }
        return true;
    }
    case 15:
        if (!moduleAccesser->getModelModule().isRefFB()) {
            moduleAccesser->getEffectModule().reqFollow(static_cast<EfID>(0x1E0001), 42, &Vec3f(0.0f, 0.0f, 0.0f),
                &Vec3f(0.0f, 0.0f, 0.0f), 1.0f, true, 0, 0, -1);
        }
        return true;
    }
    return false;
}
