#define FT_KIRBY_COPY_SHIELD_ARGS
#define FT_KIRBY_COPY_EJECT_ARGS
#define FT_KIRBY_COPY_ATTACK_POWER
#define FT_EVENT_UNIT_INSTANCE_ASSIGN
// BYTES: emit the vector accessors and contractible destructors with the pending template members.
#define SO_ARRAY_VECTOR_NATIVE
#define SO_ARRAY_VECTOR_FORWARD_DECLARED
#define SO_ARRAY_VECTOR_DEFAULT_SIZE
#define SO_ARRAY_CONTRACTIBLE_TABLE_OUT_OF_CLASS
#define SO_ARRAY_FIXED_EXTERNAL_IS_EMPTY
#define WN_CREATE_ARRAY_SO_ARRAY
#define FT_KIRBY_FULL_COPY_ABILITY_MODULE
#define SO_PHYSICS_MODULE_IMPL_FULL
#define SO_MODEL_LOUPE_NO_UNSIGNED
#define SO_MODEL_LOUPE_NO_UNSIGNED_SET
#include <ft/kirby/ft_kirby_copy_ability_module.h>
#include <so/physics/so_physics_module_impl.h>
#include <ft/builder/ft_builder_animcmd.h>
#include <so/so_module_accesser.h>
#include <so/article/so_generate_article_manage_module.h>
#include <so/so_instance_manager.h>

#include <ft/kirby/ft_kirby.h>
#include <wn/wn_article_build_info.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <ft/ft_util.h>
#include <so/so_value_accesser.h>
#include <so/shadow/so_shadow_module_impl.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/visibility/so_visibility_module_simple.h>
#include <so/resource/so_resource_module_impl.h>
#include <ft/ft_resource_id_accesser_impl.h>
#include <so/so_heap_module.h>
#include <so/motion/so_motion_change_param.h>
#include <wn/wn_class_info.h>
#include <ogws/revolution/OS/OSError.h>
#include <ft/mario/ft_mario_transactor.h>
#include <ft/donkey/ft_donkey_transactor.h>
#include <ft/link/ft_link_transactor.h>
#include <ft/samus/ft_samus_transactor.h>
#include <ft/yoshi/ft_yoshi_transactor.h>
#include <ft/fox/ft_fox_transactor.h>
#include <ft/pikachu/ft_pikachu_transactor.h>
#include <ft/luigi/ft_luigi_transactor.h>
#include <ft/ness/ft_ness_transactor.h>
#include <ft/koopa/ft_koopa_transactor.h>
#include <ft/peach/ft_peach_transactor.h>
#include <ft/zelda/ft_sheik_transactor.h>
#include <ft/iceclimber/ft_iceclimber_transactor.h>
#include <ft/marth/ft_marth_transactor.h>
#include <ft/gamewatch/ft_gamewatch_transactor.h>
#include <ft/falco/ft_falco_transactor.h>
#include <ft/wario/ft_wario_transactor.h>
#include <ft/metaknight/ft_metaknight_transactor.h>
#include <ft/pit/ft_pit_transactor.h>
#include <ft/szerosuit/ft_szerosuit_transactor.h>
#include <ft/pikmin/ft_pikmin_transactor.h>
#include <ft/lucas/ft_lucas_transactor.h>
#include <ft/diddy/ft_diddy_transactor.h>
#include <ft/poke/ft_poke_lizardon_transactor.h>
#include <ft/poke/ft_poke_zenigame_transactor.h>
#include <ft/poke/ft_poke_fushigisou_transactor.h>
#include <ft/dedede/ft_dedede_transactor.h>
#include <ft/lucario/ft_lucario_transactor.h>
#include <ft/ike/ft_ike_transactor.h>
#include <ft/robot/ft_robot_transactor.h>
#include <ft/purin/ft_purin_transactor.h>
#include <ft/toonlink/ft_toonlink_transactor.h>
#include <ft/wolf/ft_wolf_transactor.h>
#include <ft/snake/ft_snake_transactor.h>
#include <ft/sonic/ft_sonic_transactor.h>

#include <types.h>

// The kind record of the owner and the heap the articles are built from (as in ft_kirby.cpp).
// HYPOTHESIS: the descriptor keeps the address of its by-value kind argument.
struct ftKirbyArticleKind : wnArticleKindInfo {
    ftKirbyArticleKind(s32 kindArg, s32 subKindArg) {
        kind = kindArg;
        subKind = subKindArg;
    }
};
struct ftKirbyArticleBuildInfo : wnArticleBuildInfo {
    ftKirbyArticleBuildInfo(const wnArticleKindInfo& kindArg, soHeapModule* heap) {
        kindInfo = &kindArg;
        heapModule = heap;
    }
};

namespace {
// The process of every copy ability, indexed by copy kind (a null entry has none).
// BYTES: the transactors derive from ftTransactor or from ftKirbyCopyAbilityProcess, which share the vtable layout.
#define FT_KIRBY_PROCESS_OF(T) reinterpret_cast<ftTransactor*>(soSingletonHolder<T>::getInstance())
// BYTES: the native singleton getters of the fighters' transactors stay out of line.
#pragma dont_inline on

ftTransactor* s_copyAbilityProcesses[55] = {
    FT_KIRBY_PROCESS_OF(ftMarioTransactor),
    FT_KIRBY_PROCESS_OF(ftDonkeyTransactor),
    FT_KIRBY_PROCESS_OF(ftLinkTransactor),
    FT_KIRBY_PROCESS_OF(ftSamusTransactor),
    FT_KIRBY_PROCESS_OF(ftYoshiTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftFoxTransactor),
    FT_KIRBY_PROCESS_OF(ftPikachuTransactor),
    FT_KIRBY_PROCESS_OF(ftLuigiTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftNessTransactor),
    FT_KIRBY_PROCESS_OF(ftKoopaTransactor),
    FT_KIRBY_PROCESS_OF(ftPeachTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftSheikTransactor),
    FT_KIRBY_PROCESS_OF(ftPopoTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftMarthTransactor),
    FT_KIRBY_PROCESS_OF(ftGameWatchTransactor),
    FT_KIRBY_PROCESS_OF(ftFalcoTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftWarioTransactor),
    FT_KIRBY_PROCESS_OF(ftMetaknightTransactor),
    FT_KIRBY_PROCESS_OF(ftPitTransactor),
    FT_KIRBY_PROCESS_OF(ftSZerosuitTransactor),
    FT_KIRBY_PROCESS_OF(ftPikminTransactor),
    FT_KIRBY_PROCESS_OF(ftLucasTransactor),
    FT_KIRBY_PROCESS_OF(ftDiddyTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftPokeLizardonTransactor),
    FT_KIRBY_PROCESS_OF(ftPokeZenigameTransactor),
    FT_KIRBY_PROCESS_OF(ftPokeFushigisouTransactor),
    FT_KIRBY_PROCESS_OF(ftDededeTransactor),
    FT_KIRBY_PROCESS_OF(ftLucarioTransactor),
    FT_KIRBY_PROCESS_OF(ftIkeTransactor),
    FT_KIRBY_PROCESS_OF(ftRobotTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftPurinTransactor),
    0, 0, 0,
    FT_KIRBY_PROCESS_OF(ftToonLinkTransactor),
    0, 0,
    FT_KIRBY_PROCESS_OF(ftWolfTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftSnakeTransactor),
    FT_KIRBY_PROCESS_OF(ftSonicTransactor),
    0,
    FT_KIRBY_PROCESS_OF(ftWarioTransactor),
};

#pragma dont_inline off

// Each copy kind selects a range of weapon records and the resource file for its model.
ftKirbyCopyAbilityWeaponInfo s_copyWeapons[] = {
    { 0, 5, 13 },
    { 133, 1, 13 },
    { 93, 1, 13 },
    { 30, 1, 13 },
    { 31, 5, 14 },
    { 109, 5, 13 },
    { 133, 1, 14 },
    { 150, 5, 13 },
    { 35, 1, 13 },
    { 36, 5, 14 },
    { 38, 1, 13 },
    { 39, 5, 14 },
    { 60, 4, 13 },
    { 13, 5, 13 },
    { 74, 3, 13 },
    { 95, 10, 13 },
    { 68, 8, 13 },
    { 69, 1, 14 },
    { 77, 1, 13 },
    { 102, 1, 13 },
    { 149, 2, 13 },
    { 54, 2, 13 },
    { 46, 2, 13 },
    { 53, 1, 13 },
    { 9, 3, 13 },
    { 10, 3, 14 },
    { 4, 1, 13 },
    { 5, 4, 14 },
    { 139, 1, 13 },
    { 140, 4, 14 },
    { 99, 3, 13 },
    { 83, 4, 13 },
    { 115, 6, 13 },
    { 90, 1, 13 },
    { 91, 4, 14 },
    { 117, 5, 13 },
    { 133, 1, 14 },
    { 133, 1, 13 },
    { 64, 2, 14 },
    { 133, 2, 13 },
    { 133, 1, 13 },
    { 133, 1, 13 },
    { 133, 1, 13 },
};

const ftKirbyCopyAbilityInfo s_copyAbilities[55] = {
    { &s_copyWeapons[0], 1, 571, false },
    { NULL, 0, 646, true },
    { &s_copyWeapons[26], 2, 740, false },
    { &s_copyWeapons[31], 1, 760, false },
    { &s_copyWeapons[12], 1, 601, false },
    { NULL, 0, 797, false },
    { &s_copyWeapons[3], 2, 537, false },
    { &s_copyWeapons[24], 2, 522, false },
    { &s_copyWeapons[20], 1, 656, false },
    { NULL, 0, 518, false },
    { &s_copyWeapons[19], 1, 638, false },
    { &s_copyWeapons[32], 1, 766, false },
    { &s_copyWeapons[2], 1, 595, false },
    { NULL, 0, 620, false },
    { &s_copyWeapons[16], 2, 622, false },
    { &s_copyWeapons[5], 2, 599, false },
    { &s_copyWeapons[5], 2, 599, false },
    { &s_copyWeapons[42], 1, 666, false },
    { &s_copyWeapons[35], 2, 788, true },
    { &s_copyWeapons[8], 2, 543, true },
    { NULL, 0, 736, false },
    { NULL, 0, 573, false },
    { &s_copyWeapons[40], 1, 524, false },
    { &s_copyWeapons[33], 2, 772, false },
    { &s_copyWeapons[37], 2, 790, false },
    { &s_copyWeapons[7], 1, 734, true },
    { &s_copyWeapons[18], 1, 630, false },
    { &s_copyWeapons[21], 1, 693, false },
    { NULL, 0, 797, false },
    { &s_copyWeapons[13], 1, 551, false },
    { &s_copyWeapons[15], 1, 563, false },
    { &s_copyWeapons[14], 1, 557, false },
    { &s_copyWeapons[23], 1, 705, false },
    { &s_copyWeapons[30], 1, 752, false },
    { &s_copyWeapons[41], 1, 658, false },
    { &s_copyWeapons[22], 1, 703, false },
    { NULL, 0, 797, false },
    { NULL, 0, 674, true },
    { NULL, 0, 797, false },
    { NULL, 0, 797, false },
    { NULL, 0, 797, false },
    { &s_copyWeapons[28], 2, 746, false },
    { NULL, 0, 797, false },
    { NULL, 0, 797, false },
    { &s_copyWeapons[10], 2, 549, false },
    { NULL, 0, 797, false },
    { &s_copyWeapons[39], 1, 607, true },
    { &s_copyWeapons[1], 1, 529, false },
    { &s_copyWeapons[32], 1, 766, false },
    { NULL, 0, 573, false },
    { NULL, 0, 797, false },
    { NULL, 0, 797, false },
    { NULL, 0, 797, false },
    { NULL, 0, 797, false },
    { &s_copyWeapons[0], 1, 571, false },
};

const int s_copyTopStatusKinds[55] = {
    320, 375, 424, 430, 345, -1, 321, 309, 379, 307,
    371, 437, 342, 362, 363, 344, -1, 384, 443, 322,
    422, 331, 310, 438, 444, 421, 367, 396, -1, 324,
    328, 325, 402, 426, 380, 401, -1, 388, -1, -1,
    -1, 425, -1, -1, 323, -1, 348, 313, -1, 331,
    -1, -1, -1, -1, -1,
};

} // namespace

inline void soModelInfo::init() {
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
}

ftKirbyCopyAbilityModule::ftKirbyCopyAbilityModule(soModuleAccesser* moduleAccesser) :
    m_moduleAccesser(moduleAccesser),
    m_mediator(&m_groups),
    m_groups(7),
    m_scnMdl(0),
    m_anmObjChrBlend(0),
    m_animObjCacheModule(0),
    m_copyKind(-1) {
    for (s32 i = 0; i < 7; i++) {
        m_groups.at(i).setUnitList(&m_units[i]);
    }
    m_moduleAccesser->getGenerateArticleManageModule().setDynamicArticleMediator(reinterpret_cast<soArticleMediator*>(&m_mediator));
    m_mediator.setAutoRecycle(true);
    // The mediator invokes slot zero of each callback through the common soArticleTransactor interface.
    m_mediator.setActivateTransactor(reinterpret_cast<soArticleTransactor*>(&static_cast<soArticleActivateTransactor&>(*this)));
    m_mediator.setOperateTransactor(reinterpret_cast<soArticleTransactor*>(&static_cast<soArticleOperateTransactor&>(*this)));
}

ftKirbyCopyAbilityModule::~ftKirbyCopyAbilityModule() {
    disposeCopyAbilityAll();
}

void ftKirbyCopyAbilityModule::prepareCopyAbility(int copyKind) {
    if (m_mediator.hasGroup(copyKind) != true) {
        OSReport("prepareCopyAbility %d \n", copyKind);
        s32 num;
        s32 weaponKind;
        s32 articleId;
        const ftKirbyCopyAbilityInfo* info = getCopyAbilityInfo(copyKind);
        for (s32 i = 0; i < info->count; i++) {
            num = info->getWeaponInfo(i).unk4;
            weaponKind = info->getWeaponInfo(i).unk0;
            articleId = info->getWeaponInfo(i).articleId;
            ArticleArray articles;
            HeapType instanceHeap = m_moduleAccesser->getHeapModule().getInstanceHeap();
            HeapType nwModelHeap = dynamic_cast<ftKirby&>(*m_moduleAccesser->m_stageObject).m_nwModelHeap;
            m_moduleAccesser->getHeapModule().setInstanceHeap(nwModelHeap);
            // BYTES: the direct pointer load after setInstanceHeap keeps the model heap in its original register.
            soHeapModule* ownerHeap = static_cast<soHeapModule*>(m_moduleAccesser->m_enumerationStart->m_heapModule);
            wnClassInfo::getClassInfo(weaponKind)->createArray(num, nwModelHeap, articleId,
                ftKirbyArticleBuildInfo(ftKirbyArticleKind(m_moduleAccesser->m_stageObject->soGetKind(),
                                                           m_moduleAccesser->m_stageObject->soGetSubKind()),
                                        ownerHeap),
                &articles);
            m_moduleAccesser->getHeapModule().setInstanceHeap(instanceHeap);
            m_mediator.entryRange(copyKind, articleId, &articles);
        }
        if (getCopyTopStatusKind(copyKind) > -1) {
            ftKirby* kirby = dynamic_cast<ftKirby*>(m_moduleAccesser->m_stageObject);
            if (kirby != NULL) {
                const ftKirbyBinData* data = static_cast<const ftKirbyBinData*>(g_ftCommonDataAccesser.getKirbyBinData(static_cast<ftKind>(copyKind)));
                if (data != NULL) {
                    kirby->setAnimCmdDataDisguise(0, 0, data->commands0, data->count0, getCopyTopStatusKind(copyKind));
                    kirby->setAnimCmdDataDisguise(0, 1, data->commands1, data->count1, getCopyTopStatusKind(copyKind));
                }
            }
        }
    }
}

// BYTES: the native module calls the weapon lookup out of line.
#pragma dont_inline on
inline const ftKirbyCopyAbilityWeaponInfo& ftKirbyCopyAbilityInfo::getWeaponInfo(int index) const {
    return weapons[index];
}
#pragma dont_inline off

template <>
void ftFighterBuilder<ftKirbyBuildConfig>::setAnimCmdDataDisguise(s32 unit, s32 list, const acAnimCmdConv* const* commands, s32 count, s32 offset) {
    if (commands != NULL && count > 0) {
        soArrayContractible<const acAnimCmdConv*>* entries;
        switch (unit) {
        case 0:
            entries = m_moduleBuilder.unkAnimCmdModuleSubBuilder.m_unit0.getEntryList(list);
            break;
        default:
            entries = soAnimCmdNullArrayHolder::getInstance();
            break;
        }
        soArray<const acAnimCmdConv*>* array = dynamic_cast<soArray<const acAnimCmdConv*>*>(entries);
        if (array != NULL) {
            for (s32 i = 0; i < count; i++) {
                const acAnimCmdConv*& element = array->at(i + offset);
                element = commands[i];
            }
        }
    }
}

// Kirby's fighter data goes on with the tables of the abilities that replace his body, one entry per body.
struct ftKirbyData : ftData {
    u8 unk94[0xAC];
    u32*** copyNodeConvertData;            // 0x140
    soVisibilityData** copyVisibilityData; // 0x144
    void** copyModelData;                  // 0x148
};
extern char g_soMotionAnimObjCacheModuleNull[]; // the null animation object cache module (soMotionAnimObjCacheModuleNull)

// Starts the motion again on the new body where the old body's motion stood.
static inline void restartMotion(soMotionModule& motion, const soMotionChangeParam& param) {
    motion.changeMotionRequest(const_cast<soMotionChangeParam*>(&param));
}

void ftKirbyCopyAbilityModule::changeCopyAbility(int copyKind, int playerNo, bool spycloak, int resetMotion) {
    for (int flag = 0x1200003e; flag < 0x12000042; flag++) {
        m_moduleAccesser->getWorkManageModule().offFlag(flag);
    }
    ftOwner* owner = g_ftManager->getOwner(m_moduleAccesser->getWorkManageModule().getInt(0x10000000));
    if (copyKind == -1) {
        if (getCopyKind() != -1) {
            const ftKirbyCopyAbilityInfo* info = getCopyAbilityInfo(m_copyKind);
            m_mediator.setCurrentGroup(copyKind);
            if (info->changesModel == true) {
                gfSceneRoot::LayerType layer = m_moduleAccesser->getModelModule().getLayerType();
                bool envMap = m_moduleAccesser->getModelModule().isEnvMap();
                soMotionModule& motion = m_moduleAccesser->getMotionModule();
                int motionKind = motion.getKind();
                float frame = motion.getFrame();
                float rate = motion.getRate();
                bool loop = motion.isLoopFlag();
                static_cast<soPhysicsModule*>(m_moduleAccesser->m_enumerationStart->m_physicsModule)->destructController();
                u8 loupeNo = m_moduleAccesser->getModelModule().getLoupeNo();
                m_moduleAccesser->getModelModule().destructInstance();
                m_moduleAccesser->getModelModule().setLoupeNo(loupeNo);
                m_moduleAccesser->getModelModule().setScnMdl(m_scnMdl, &m_modelInfo, layer);
                m_moduleAccesser->getModelModule().switchEnvMap(envMap);
                m_moduleAccesser->getMotionModule().setAnmObjChrBlend(m_anmObjChrBlend);
                m_moduleAccesser->getMotionModule().setAnimObjCacheModule(m_animObjCacheModule);
                m_moduleAccesser->getModelModule().setNodeConvertData(NULL);
                m_moduleAccesser->getVisibilityModule().setData(reinterpret_cast<soVisibilityData*>(g_ftCommonDataAccesser.getData(Fighter_Kirby)->visibilityData));
                soModelModule& model = m_moduleAccesser->getModelModule();
                model.setTransNNodeId(model.getCorrectNodeId(0x130));
                m_scnMdl = NULL;
                m_anmObjChrBlend = NULL;
                m_modelInfo.init();
            if (owner->getSpycloak() == true) {
                m_moduleAccesser->getShadowModule().setActive(false);
                m_moduleAccesser->getMotionModule().addOtherAnim(0, 0x1cd, true, 0.0f, 1.0f);
            }
                if (resetMotion != 0) {
                    restartMotion(motion, soMotionChangeParam(-1, frame, rate, false, false, true, false));
                } else {
                    restartMotion(motion, soMotionChangeParam(motionKind, frame, rate, false, loop, true, false));
                }
                if (m_moduleAccesser->getSituationModule().getKind() != 5) {
                    m_moduleAccesser->getEffectModule().killAll(8, true, true);
                    m_moduleAccesser->getEffectModule().killAll(4, true, true);
                    if (m_moduleAccesser->getStatusModule().getStatusKind() == 0xca) {
                        ftUtil::setIceEffect(m_moduleAccesser, 0x20000001);
                    }
                    if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000008) == true
                        && (m_moduleAccesser->getWorkManageModule().isFlag(0x1200000a) == false || owner->getCurry() == true)) {
                        m_moduleAccesser->getEffectModule().reqEmit(static_cast<EfID>(0x48), 8);
                    } else if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200000a) == true && owner->getCurry() == false) {
                        m_moduleAccesser->getEffectModule().reqEmit(static_cast<EfID>(0x53), 8);
                    }
                    if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200000e) == true) {
                        m_moduleAccesser->getEffectModule().removeTime(0x55);
                        m_moduleAccesser->getEffectModule().reqTimeFollow(static_cast<EfID>(0x55), 0, soValueAccesser::getConstantInt(m_moduleAccesser, 0x5a77, 0),
                            &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), soValueAccesser::getConstantFloat(m_moduleAccesser, 0xbe9, 0), 0);
                    }
                }
            } else {
                m_moduleAccesser->getGenerateArticleManageModule().removeExist(0xa, 0);
            }
            m_moduleAccesser->getMotionModule().clearResourceId();
            if (s_copyAbilityProcesses[m_copyKind] != NULL) {
                s_copyAbilityProcesses[m_copyKind]->exit(m_moduleAccesser);
            }
            m_mediator.deactivate();
        }
    } else {
        const ftKirbyCopyAbilityInfo* info = getCopyAbilityInfo(copyKind);
        u32 resId = dynamic_cast<ftResourceIdAccesserImpl&>(*m_moduleAccesser->getResourceModule().getResourceIdAccesser()).getKirbyResId(copyKind);
        if (info->count > 0) {
            m_mediator.setCurrentGroup(copyKind);
        }
        if (info->changesModel == true) {
            int bodyIndex;
            switch (copyKind) {
            case Fighter_Donkey:
                bodyIndex = 0;
                break;
            case Fighter_GameWatch:
                bodyIndex = 1;
                break;
            case Fighter_Falco:
                bodyIndex = 2;
                break;
            case Fighter_Pikmin:
                bodyIndex = 3;
                break;
            case Fighter_Purin:
                bodyIndex = 4;
                break;
            case Fighter_Snake:
                bodyIndex = 5;
                break;
            }
            const ftKirbyData* data = static_cast<const ftKirbyData*>(g_ftCommonDataAccesser.getData(Fighter_Kirby));
            m_moduleAccesser->getModelModule().setNodeConvertData(data->copyNodeConvertData[bodyIndex]);
            soModelModule& model = m_moduleAccesser->getModelModule();
            model.setTransNNodeId(model.getCorrectNodeId(0x130));
            soMotionModule& motion = m_moduleAccesser->getMotionModule();
            int motionKind = motion.getKind();
            float frame = motion.getFrame();
            float rate = motion.getRate();
            bool envMap = m_moduleAccesser->getModelModule().isEnvMap();
            m_animObjCacheModule = m_moduleAccesser->getMotionModule().setAnimObjCacheModule(g_soMotionAnimObjCacheModuleNull);
            m_anmObjChrBlend = m_moduleAccesser->getMotionModule().detachAnmObjChrBlend();
            m_scnMdl = m_moduleAccesser->getModelModule().detachScnMdl(&m_modelInfo);
            static_cast<soPhysicsModule*>(m_moduleAccesser->m_enumerationStart->m_physicsModule)->destructController();
            dynamic_cast<Fighter&>(*m_moduleAccesser->m_stageObject).createModel(resId, data->copyModelData[bodyIndex]);
            m_moduleAccesser->getModelModule().switchEnvMap(envMap);
            m_moduleAccesser->getVisibilityModule().setData(data->copyVisibilityData[bodyIndex]);
            restartMotion(motion, soMotionChangeParam(motionKind, frame, rate, false, false, true, false));
            if (owner->getSpycloak() == true) {
                m_moduleAccesser->getShadowModule().setActive(false);
                m_moduleAccesser->getMotionModule().addOtherAnim(0, 0x1cd, true, 0.0f, 1.0f);
            }
            if (m_moduleAccesser->getSituationModule().getKind() != 5) {
                m_moduleAccesser->getEffectModule().killAll(8, true, true);
                m_moduleAccesser->getEffectModule().killAll(4, true, true);
                if (m_moduleAccesser->getWorkManageModule().isFlag(0x12000008) == true
                    && (m_moduleAccesser->getWorkManageModule().isFlag(0x1200000a) == false || owner->getCurry() == true)) {
                    m_moduleAccesser->getEffectModule().reqEmit(static_cast<EfID>(0x48), 8);
                } else if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200000a) == true && owner->getCurry() == false) {
                    m_moduleAccesser->getEffectModule().reqEmit(static_cast<EfID>(0x53), 8);
                }
                if (m_moduleAccesser->getWorkManageModule().isFlag(0x1200000e) == true) {
                    m_moduleAccesser->getEffectModule().removeTime(0x55);
                    m_moduleAccesser->getEffectModule().reqTimeFollow(static_cast<EfID>(0x55), 0, soValueAccesser::getConstantInt(m_moduleAccesser, 0x5a77, 0),
                        &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 0.0f, 0.0f), soValueAccesser::getConstantFloat(m_moduleAccesser, 0xbe9, 0), 0);
                }
            }
        } else {
            soGenerateArticleManageModule& generator = m_moduleAccesser->getGenerateArticleManageModule();
            soArticle* article = generator.generate(0xa, NULL, false);
            if (article->isNull() == false) {
                m_moduleAccesser->getGenerateArticleManageModule().entry(article);
            }
        }
        m_moduleAccesser->getMotionModule().setResourceId(resId, info->fileIndex);
        if (s_copyAbilityProcesses[copyKind] != NULL) {
            s_copyAbilityProcesses[copyKind]->init(m_moduleAccesser);
        }
    }
    m_copyKind = copyKind;
}

// The native copy ability code calls this constructor separately.
#pragma dont_inline on
soMotionChangeParam::soMotionChangeParam(int kind, float frame, float rate, bool a, bool b, bool c, bool d) :
    m_kind(kind), m_frame(frame), m_rate(rate), _12(a), _13(b), _14(c), _15(d) { }
#pragma dont_inline reset

void ftKirbyCopyAbilityModule::disposeCopyAbility(int copyKind) {
    if (m_mediator.hasGroup(copyKind)) {
        OSReport("disposeCopyAbility %d \n", copyKind);
        const ftKirbyCopyAbilityInfo* info = getCopyAbilityInfo(copyKind);
        for (s32 i = 0; i < info->count; i++) {
            s32 articleId = info->getWeaponInfo(i).articleId;
            wnClassInfo::disposeArray(m_mediator.getArticleArray(copyKind, articleId));
        }
        m_mediator.disposeGroup(copyKind);
    }
}

void ftKirbyCopyAbilityModule::disposeCopyAbilityAll() {
    m_mediator.deactivate();
    s32 count = m_mediator.getArrayNum();
    for (s32 i = 0; i < count; i++) {
        s32 groupId = m_mediator.getGroupId(i);
        if (groupId > -1) {
            disposeCopyAbility(groupId);
        }
    }
}

const ftKirbyCopyAbilityInfo* ftKirbyCopyAbilityModule::getCopyAbilityInfo(int copyKind) {
    if (copyKind <= -1 || copyKind >= 55) {
        return &s_copyAbilities[0];
    }
    return &s_copyAbilities[copyKind];
}

ftTransactor* ftKirbyCopyAbilityModule::getCopyAbilityProcess() {
    if (m_copyKind <= -1) {
        return 0;
    }
    return s_copyAbilityProcesses[m_copyKind];
}

bool ftKirbyCopyAbilityModule::activeArticle(soArticle* article, soModuleAccesser* moduleAccesser) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        return process->activeArticle(article, moduleAccesser);
    }
    return false;
}

bool ftKirbyCopyAbilityModule::shootArticle(soArticle* article, soModuleAccesser* moduleAccesser) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        return process->shootArticle(article, moduleAccesser);
    }
    return false;
}

void ftKirbyCopyAbilityModule::notifyEventChangeSituation(SituationKind kind, SituationKind prevKind) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->notifyEventChangeSituation(kind, prevKind, m_moduleAccesser);
    }
}

void ftKirbyCopyAbilityModule::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->notifyEventChangeStatus(statusKind, prevStatusKind, statusData, moduleAccesser);
    }
}

void ftKirbyCopyAbilityModule::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->unk8(attackModule, power, collisionLog, groupIndex, posX, posY, m_moduleAccesser);
    }
}

bool ftKirbyCopyAbilityModule::notifyEventCollisionShieldCheck() {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        return process->unk9(m_moduleAccesser);
    }
    return false;
}

void ftKirbyCopyAbilityModule::notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->notifyEventCollisionSearch(collisionLog, moduleAccesser);
    }
}

bool ftKirbyCopyAbilityModule::notifyEventCollisionSearchCheck() {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        return process->notifyEventCollisionSearchCheck(m_moduleAccesser);
    }
    return false;
}

void ftKirbyCopyAbilityModule::notifyEventCollisionAttackFighter(float power, soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->notifyEventCollisionAttackFighter(power, collisionLog, moduleAccesser);
    }
}

bool ftKirbyCopyAbilityModule::notifyEventCollisionAttackCheck(u32 flags) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        return process->notifyEventCollisionAttackCheck(flags, m_moduleAccesser);
    }
    return false;
}

void ftKirbyCopyAbilityModule::notifyEventOnDamage(soDamage* damage, bool reaction, soModuleAccesser* moduleAccesser) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->notifyEventOnDamage(damage, reaction, moduleAccesser);
    }
}

void ftKirbyCopyAbilityModule::processUpdate() {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->processUpdate(m_moduleAccesser);
    }
}

void ftKirbyCopyAbilityModule::processCollision() {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->processCollision(m_moduleAccesser);
    }
}

void ftKirbyCopyAbilityModule::processFixPosition() {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->processFixPosition(m_moduleAccesser);
    }
}

void ftKirbyCopyAbilityModule::notifyArticleEventEject(int articleId, int event, int* article) {
    ftTransactor* process = getCopyAbilityProcess();
    if (process != 0) {
        process->unk14(articleId, event, article, m_moduleAccesser);
    }
}

int ftKirbyCopyAbilityModule::getCopyTopStatusKind(int copyKind) {
    if (copyKind <= -1 || copyKind >= 55) {
        return -1;
    }
    return s_copyTopStatusKinds[copyKind];
}

// This unit defines the destructor of the empty command table array (the fighters' other units only call it).
soArrayNull<const acAnimCmdConv*>::~soArrayNull() { }

// BYTES: the destructors come before the three groups of array accessors.
template soArrayVector<soArticle*, 24>::~soArrayVector();
template soArrayVector<soArticleDynamicUnit, 4>::~soArrayVector();
template soArrayVector<soArticleDynamicGroup, 7>::~soArrayVector();
template soArrayVectorAbstract<soArticleDynamicUnit>::~soArrayVectorAbstract();
template soArrayVectorAbstract<soArticleDynamicGroup>::~soArrayVectorAbstract();
template soArrayVectorAbstract<soArticle*>::~soArrayVectorAbstract();
template soArrayContractible<const acAnimCmdConv*>::~soArrayContractible();
template soArrayContractible<soArticleDynamicUnit>::~soArrayContractible();
template soArrayContractible<soArticleDynamicGroup>::~soArrayContractible();
template soArrayContractible<soArticle*>::~soArrayContractible();

template s32 soArrayVector<soArticle*, 24>::getTopIndex() const;
template void soArrayVector<soArticle*, 24>::setTopIndex(s32 topIndex);
template s32 soArrayVector<soArticle*, 24>::getLastIndex() const;
template void soArrayVector<soArticle*, 24>::setLastIndex(s32 lastIndex);
template soArticle*& soArrayVector<soArticle*, 24>::getArrayValueConst(s32 index);
template void soArrayVector<soArticle*, 24>::onFull();
template void soArrayVector<soArticle*, 24>::offFull();
template bool soArrayVector<soArticle*, 24>::isFull() const;
template s32 soArrayVector<soArticle*, 24>::capacity() const;
template s32 soArrayVector<soArticle*, 24>::size() const;
template soArticle*& soArrayVector<soArticle*, 24>::atFastAbstractSub(s32 index) const;
template void soArrayVector<soArticle*, 24>::setSize(s32 size);
template s32 soArrayVector<soArticleDynamicUnit, 4>::getTopIndex() const;
template void soArrayVector<soArticleDynamicUnit, 4>::setTopIndex(s32 topIndex);
template s32 soArrayVector<soArticleDynamicUnit, 4>::getLastIndex() const;
template void soArrayVector<soArticleDynamicUnit, 4>::setLastIndex(s32 lastIndex);
template soArticleDynamicUnit& soArrayVector<soArticleDynamicUnit, 4>::getArrayValueConst(s32 index);
template void soArrayVector<soArticleDynamicUnit, 4>::onFull();
template void soArrayVector<soArticleDynamicUnit, 4>::offFull();
template bool soArrayVector<soArticleDynamicUnit, 4>::isFull() const;
template s32 soArrayVector<soArticleDynamicUnit, 4>::capacity() const;
template s32 soArrayVector<soArticleDynamicUnit, 4>::size() const;
template soArticleDynamicUnit& soArrayVector<soArticleDynamicUnit, 4>::atFastAbstractSub(s32 index) const;
template void soArrayVector<soArticleDynamicUnit, 4>::setSize(s32 size);
template s32 soArrayVector<soArticleDynamicGroup, 7>::getTopIndex() const;
template void soArrayVector<soArticleDynamicGroup, 7>::setTopIndex(s32 topIndex);
template s32 soArrayVector<soArticleDynamicGroup, 7>::getLastIndex() const;
template void soArrayVector<soArticleDynamicGroup, 7>::setLastIndex(s32 lastIndex);
template soArticleDynamicGroup& soArrayVector<soArticleDynamicGroup, 7>::getArrayValueConst(s32 index);
template void soArrayVector<soArticleDynamicGroup, 7>::onFull();
template void soArrayVector<soArticleDynamicGroup, 7>::offFull();
template bool soArrayVector<soArticleDynamicGroup, 7>::isFull() const;
template s32 soArrayVector<soArticleDynamicGroup, 7>::capacity() const;
template s32 soArrayVector<soArticleDynamicGroup, 7>::size() const;
template soArticleDynamicGroup& soArrayVector<soArticleDynamicGroup, 7>::atFastAbstractSub(s32 index) const;
template void soArrayVector<soArticleDynamicGroup, 7>::setSize(s32 size);
template class soArrayVectorAbstract<soArticleDynamicUnit>;
template class soArrayVectorAbstract<soArticleDynamicGroup>;
template class soArrayVectorAbstract<soArticle*>;
template class soArrayFixed<soArticleDynamicUnit>;
template class soArrayFixed<soArticleDynamicGroup>;
template class soArrayFixed<soArticle*>;

soInstanceUnit<soEventUnit*>& soInstanceUnit<soEventUnit*>::operator=(const soInstanceUnit<soEventUnit*>& other) {
    m_element = other.m_element;
    m_id = other.m_id;
    return *this;
}

soArticleDynamicUnit& soArticleDynamicUnit::operator=(const soArticleDynamicUnit& other) {
    m_id = other.m_id;
    m_word3 = other.m_word3;
    m_rest = other.m_rest;
    return *this;
}
