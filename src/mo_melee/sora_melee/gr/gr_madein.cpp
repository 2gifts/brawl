#define NW4R_VEC3_ASSIGN // see math_types.h
#define GR_MADEIN_NAMED_FLAGS
#define GR_G3D_DYNAMIC_CAST
#define GR_GROUND_GET_MODEL // Ground::getModel is called from here
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_DATA_INLINE_CTOR
#define YK_DAMAGE_NULL_TRANSACTOR_MODULE // the damage modules share the null transactor of g_soDamageModuleNull
#define SO_COLLISION_GROUP_ALIGNED
#define MT_VEC3F_SUB_ASCENDING // onInflictEach's subtract takes f0-f3 in load order

#include <gr/gr_madein.h>
#include <gf/gf_task_scheduler.h>
#include <ft/ft_manager.h>
#include <gm/gm_global.h>
#include <gf/gf_model.h>
#include <ut/ut_nw.h>
#include <st/st_melee.h>
#include <string.h>
#include <types.h>
#include <yk/yk_normal.h>
#include <yk/yk_no_hit_normal.h>

// normalize/[Matrix]/(mt_matrix.o) (the map name); other files call it by this stand-in name.
extern "C" void fn_8003E5B4(Matrix* mtx);

grMadein* grMadein::create(int mdlIndex, const char* tgtNodeName, const char* taskName, HeapType heapType) {
    grMadein* ground = new (heapType) grMadein(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->m_heapType = heapType;
        ground->makeCalcuCallback(1, heapType);
        ground->setCalcuCallbackRoot(7);
        ground->setupMelee();
    }
    return ground;
}

grMadein::grMadein(const char* taskName) : grSeqYakumono(taskName) {
    m_loopCount = 0;
    setPos(0.0f, 0.0f, 0.0f);
    setRot(0.0f, 0.0f, 0.0f);
    setScale(1.0f, 1.0f, 1.0f);
    m_300_7 = false;
    m_hasAttack = false;
    m_hasHitPoint = false;
    m_isHit = false;
    m_hitEnemy = false;
    m_hitWall = false;
    m_isLandedOn = false;
    m_useLandCheck = false;
    m_stageHitData = NULL;
    m_304 = 0.0f;
    m_attackPower = 10;
    for (int i = 0; i < 8; i++) {
        m_anmVals[i] = 1;
    }
    m_anmVals[8] = 0;
    m_overwriteAttackData = NULL;
    m_attackInfo = NULL;
    m_hitPointInfo = NULL;
}

grMadein::~grMadein() {
    if (m_stageHitData != NULL) {
        delete m_stageHitData;
    }
    if (m_overwriteAttackData != NULL) {
        if (m_overwriteAttackData != NULL) {
            delete m_overwriteAttackData;
        }
    }
    if (m_attackInfo != NULL) {
        delete m_attackInfo;
    }
    if (m_hitPointInfo != NULL) {
        delete m_hitPointInfo;
    }
}

// HYPOTHESIS: the original resets attack data with this sequence (default values, then a zero fill and the defaults again).
static inline void grMadeinResetAttack(soCollisionAttackData* data) {
    memset(data, 0, sizeof(soCollisionAttackData));
    data->m_slipChance = 1.0f;
    data->m_hitStopFrame = 1.0f;
    data->m_hitStopDelay = 1.0f;
    data->m_region = soCollisionAttackData::Region_None;
    data->m_size = 0.0f;
    data->m_isCatch = 0;
    data->m_isDirect = 1;
}

soCollisionAttackData* grMadein::getOverwriteAttackData() {
    if (m_overwriteAttackData == NULL) {
        m_overwriteAttackData = new (m_heapType) soCollisionAttackData();
        grMadeinResetAttack(m_overwriteAttackData);
    }
    return m_overwriteAttackData;
}

void grMadein::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    grYakumono::startup(data, unk1, layerType);
    nw4r::g3d::ScnMdl* model = m_sceneModels[0];
    if (model != NULL) {
        model->GetScnObjOption(1, &m_anmVals[0]);
        model->GetScnObjOption(2, &m_anmVals[1]);
        model->GetScnObjOption(3, &m_anmVals[2]);
        model->GetScnObjOption(4, &m_anmVals[3]);
        model->GetScnObjOption(5, &m_anmVals[4]);
        model->GetScnObjOption(6, &m_anmVals[5]);
        model->GetScnObjOption(7, &m_anmVals[6]);
        model->GetScnObjOption(8, &m_anmVals[7]);
        model->GetScnObjOption(9, &m_anmVals[8]);
        model->m_calcWorldCallBack = calcWorldCallBack;
        model->EnableScnMdlCallbackTiming(1);
        model->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
    }
}

// HYPOTHESIS: the hit object with an attack module and a damage module but no hit module is the original's ykNormal.
struct soCollisionHitModuleBuildConfigNull { }; // HYPOTHESIS: source spelling of the null configuration.

template <class TAttackConfig>
class ykNormal<TAttackConfig, soCollisionHitModuleBuildConfigNull> : public Yakumono {
    struct DamageBuilder {
        u32 unk0; // HYPOTHESIS: unused word before the damage module
        ykDamageModuleImpl m_damageModule;

        DamageBuilder(soModuleAccesser* moduleAccesser, void* unk, soEventObserverRegistrationDesc* registrationDesc)
            : m_damageModule(moduleAccesser, soSingletonHolder<soArrayNull<soDamage> >::getInstance(), unk,
                             soSingletonHolder<soDamageTransactorNull>::getInstance(), registrationDesc) { }
    };

    TAttackConfig m_attackConfig;
    u32 unk51C; // HYPOTHESIS: unused word before the damage builder
    DamageBuilder m_damageBuilder;

public:
    ykNormal(ykInitInfo* info)
        : Yakumono(info, "ykNormal", &m_attackConfig.m_attackModule, g_soCollisionHitModuleNull, &m_damageBuilder.m_damageModule,
                   g_soAreaModuleNull, g_soSoundModuleNull),
          m_attackConfig(&moduleAccesser, ykGetTaskId(this), (gfTask::Category)(u8)m_taskCategory,
                         ykGetObserverRegistrationDesc()),
          m_damageBuilder(&moduleAccesser, g_ykDamageEffectorImpl, ykGetObserverRegistrationDesc()) {
        postInitialize();
        activate(info->m_pos, -1.0f, 0.0f);
    }
    virtual ~ykNormal() { }
};

// HYPOTHESIS: the hit object is a ykNormal with an attack module and/or a hit module, by what the gimmick has.
#define GR_MADEIN_NEW_YAKUMONO(CATEGORY, YAKUMONO)                                                                              {                                                                                                                               typedef soCollisionAttackModuleBuildConfig<CATEGORY, 1, 0, soCollisionAttackModuleImpl, 1, false, true> AttackConfig;         typedef soCollisionHitModuleBuildConfig<CATEGORY, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> HitConfig;                   if (m_hasAttack == true && m_hasHitPoint == true) {                                                                             YAKUMONO = new (m_heapType) ykNormal<AttackConfig, HitConfig>(&info);                                                   } else if (m_hasAttack == true) {                                                                                               YAKUMONO = new (m_heapType) ykNormal<AttackConfig, soCollisionHitModuleBuildConfigNull>(&info);                         } else {                                                                                                                        YAKUMONO = new (m_heapType) ykNormal<soCollisionAttackModuleBuildConfigNull, HitConfig>(&info);                         }                                                                                                                       }

void grMadein::setupYakumonoClass() {
    if (m_hasHitPoint == true || m_hasAttack == true) {
        ykData data;
        m_stageHitData = new (m_heapType) StageHitData;
        if (m_hitPointInfo != NULL) {
            m_stageHitData->m_startOffsetPos = m_hitPointInfo->m_startOffsetPos;
            m_stageHitData->m_endOffsetPos = m_hitPointInfo->m_endOffsetPos;
            m_stageHitData->m_size = m_hitPointInfo->m_size;
        } else {
            m_stageHitData->m_startOffsetPos.x = 0.0f;
            m_stageHitData->m_startOffsetPos.y = 0.0f;
            m_stageHitData->m_startOffsetPos.z = 0.0f;
            m_stageHitData->m_endOffsetPos.x = 0.0f;
            m_stageHitData->m_endOffsetPos.y = 0.0f;
            m_stageHitData->m_endOffsetPos.z = 0.0f;
            m_stageHitData->m_size = 0.0f;
        }
        m_stageHitData->m_300_7 = m_300_7;
        m_stageHitData->m_20 = 1;
        if (m_hitPointInfo != NULL) {
            m_stageHitData->m_nodeIndex = m_hitPointInfo->m_nodeIndex;
        } else {
            m_stageHitData->m_nodeIndex = 0;
        }
        m_stageHitData->m_hitDataArray = m_stageHitData;
        m_stageHitData->m_hitDataCount = 1;
        m_stageHitData->m_dataGroup.m_hitDataSimpleSet = reinterpret_cast<soSet<soCollisionHitData::Simple>*>(&m_stageHitData->m_hitDataArray);
        m_stageHitData->m_dataGroup.m_hitGroupIndex = 0;
        data.m_dataGroupNum = 1;
        data.m_dataGroups = &m_stageHitData->m_dataGroup;

        ykInitInfo info = { 0, 0, 0x10, 0, 0 };
        info.m_ground = this;
        info.m_node = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::ScnMdl*>(getModel(0));
        Vec3f pos = getPos();
        info.m_pos = &pos;
        info.m_work = &data;

        Yakumono* yakumono;
        if (m_hitEnemy == true) {
            GR_MADEIN_NEW_YAKUMONO(soCollision::Category_Enemy, yakumono)
        } else if (m_hitWall == true) {
            GR_MADEIN_NEW_YAKUMONO(soCollision::Category_Wall, yakumono)
        } else {
            GR_MADEIN_NEW_YAKUMONO(soCollision::Category_Gimmick, yakumono)
        }
        if (m_attackInfo != NULL) {
            if ((u32)m_attackInfo->m_preset == Attack_Left) {
                yakumono->setLr(-1.0f);
            }
            if ((u32)m_attackInfo->m_preset == Attack_Right) {
                yakumono->setLr(1.0f);
            }
        }
        setYakumono(yakumono);
    }
}

void grMadein::setHitPoint(float size, Vec3f* startOffsetPos, Vec3f* endOffsetPos, bool unk, int nodeIndex) {
    if (m_hitPointInfo == NULL) {
        m_hitPointInfo = new (m_heapType) HitPointInfo;
    }
    m_300_7 = unk;
    m_hasHitPoint = true;
    m_hitPointInfo->m_size = size;
    m_hitPointInfo->m_startOffsetPos = *reinterpret_cast<nw4r::math::VEC3*>(startOffsetPos);
    m_hitPointInfo->m_endOffsetPos = *reinterpret_cast<nw4r::math::VEC3*>(endOffsetPos);
    m_hitPointInfo->m_nodeIndex = nodeIndex;
}

void grMadein::deleteHitPoint() {
    if (m_hasHitPoint) {
        disableHit(0, 0);
    }
}

void grMadein::setAttack(float size, Vec3f* offsetPos) {
    if (m_attackInfo == NULL) {
        m_attackInfo = new (m_heapType) AttackInfo;
    }
    m_hasAttack = true;
    m_attackInfo->m_offsetPos = *offsetPos;
    m_attackInfo->m_size = size;
}

inline void grMadein::setAttackDetails(soCollisionAttackData* attackData) {
    typedef soCollisionAttackData Data;
    AttackInfo* info = m_attackInfo;
    int power = m_attackPower;
    setAttackGimmickDetails(attackData, power, &info->m_offsetPos, info->m_size,
                            361, 100, 0, 70, 1.0f, 1.0f, 1.0f, 0,
                            soCollision::CATEGORY_MASK_ALL, soCollision::SITUATION_MASK_ALL, false,
                            soCollision::PART_MASK_ALL, Data::Attribute_Normal, Data::Sound_Level_Small,
                            Data::Sound_Attribute_None, false, false, false, true, false, false, 0, 60, false, false,
                            false, Data::Lr_Check_Pos, false, false, false, false, false, Data::Region_None, true);
}

void grMadein::createAttackPointNormal(soCollisionAttackData* attackData) {
    setAttackDetails(attackData);
    attackData->m_reactionEffect = 50;
    attackData->m_reactionFix = 0;
    attackData->m_reactionAdd = 70;
}

void grMadein::createAttackPoint() {
    soCollisionAttackData attackData;
    if (m_hasAttack) {
        grMadeinResetAttack(&attackData);
        switch (m_attackInfo->m_preset) {
        case Attack_Default:
        default:
            createAttackPointNormal(&attackData);
            break;
        case Attack_Up:
            setAttackDetails(&attackData);
            attackData.m_vector = 90;
            attackData.m_reactionEffect = 50;
            attackData.m_reactionFix = 0;
            attackData.m_reactionAdd = 80;
            attackData.m_lrCheck = soCollisionAttackData::Lr_Check_Lr;
            break;
        case Attack_Left:
            setAttackDetails(&attackData);
            attackData.m_reactionEffect = 80;
            attackData.m_reactionFix = 100;
            attackData.m_reactionAdd = 50;
            attackData.m_lrCheck = soCollisionAttackData::Lr_Check_F;
            break;
        case Attack_Right:
            setAttackDetails(&attackData);
            attackData.m_reactionEffect = 80;
            attackData.m_reactionFix = 100;
            attackData.m_reactionAdd = 50;
            attackData.m_lrCheck = soCollisionAttackData::Lr_Check_F;
            break;
        case Attack_Overwrite:
            attackData = *m_overwriteAttackData;
            break;
        }
        m_yakumono->setAttack(0, 0, &attackData);
    }
}

void grMadein::deleteAttackPoint() {
    if (m_hasAttack) {
        disableAttack(0);
    }
}

void grMadein::update(float deltaFrame) {
    m_isHit = false;
    if (g_GameGlobal->isPrevJustGameFrame() == true) {
        if (m_attackInfo != NULL) {
            m_attackInfo->m_playerHit[0] = false;
            m_attackInfo->m_playerHit[1] = false;
            m_attackInfo->m_playerHit[2] = false;
            m_attackInfo->m_playerHit[3] = false;
        }
    }
    gfModelAnimation* anim = m_modelAnims[0];
    if (anim != NULL) {
        if (m_loopCount != 0) {
            float lastFrame = anim->getFrameCount();
            if (anim->getFrame() >= lastFrame) {
                if (m_loopCount != 0) {
                    anim->setFrame(0.0f);
                    m_loopCount--;
                }
            }
        }
    }
    if (g_GameGlobal->isJustGameFrame() == true) {
        if (m_isLandedOn == true) {
            m_304 += deltaFrame;
            m_isLandedOn = false;
        } else {
            m_304 = 0.0f;
        }
    }
    grGimmick::update(deltaFrame);
}

void grMadein::setTgtNode(const char* unk1) { }

char* grMadein::getTgtNode() {
    return NULL;
}

void grMadein::initializeEntity() {
    gfModelAnimation* anim = m_modelAnims[0];
    if (anim != NULL) {
        anim->setLoop(false);
    }
    setupYakumonoClass();
    endEntity();
    setMotion(0);
    m_motionRatio = 1.0f;
}

void grMadein::startEntity() {
    gfModelAnimation* anim = m_modelAnims[0];
    if (anim != NULL) {
        anim->setFrame(0.0f);
        anim->setLoop(false);
    }
    m_alive = true;
    setVisibility(1);
    m_loopCount = 0;
    createAttackPoint();
    if (m_hasHitPoint) {
        enableHit(0, 0);
    }
    link(this != NULL);
    if (m_yakumono != NULL) {
        m_yakumono->link(m_yakumono != NULL);
    }
    nw4r::g3d::ScnMdl* model = m_sceneModels[0];
    if (model != NULL) {
        model->SetScnObjOption(1, m_anmVals[0]);
        if (m_isUpdateG3dCalcWorld) {
            model->SetScnObjOption(2, m_anmVals[1]);
            model->SetScnObjOption(3, m_anmVals[2]);
            model->SetScnObjOption(4, m_anmVals[3]);
            model->SetScnObjOption(8, m_anmVals[7]);
        }
        model->SetScnObjOption(5, m_anmVals[4]);
        model->SetScnObjOption(6, m_anmVals[5]);
        model->SetScnObjOption(7, m_anmVals[6]);
        model->SetScnObjOption(9, m_anmVals[8]);
        nwSMSetVisibility(model, true);
    }
}

void grMadein::endEntity() {
    gfModelAnimation* anim = m_modelAnims[0];
    if (anim != NULL) {
        anim->setFrame(0.0f);
    }
    m_alive = false;
    setVisibility(0);
    if (m_hasAttack) {
        disableAttack(0);
    }
    if (m_hasHitPoint) {
        disableHit(0, 0);
    }
    unlink();
    if (m_yakumono != NULL) {
        m_yakumono->unlink();
    }
    nw4r::g3d::ScnMdl* model = m_sceneModels[0];
    if (model != NULL) {
        nwSMSetVisibility(model, false);
        model->SetScnObjOption(1, 1);
        model->SetScnObjOption(2, 1);
        model->SetScnObjOption(3, 1);
        model->SetScnObjOption(4, 1);
        model->SetScnObjOption(5, 1);
        model->SetScnObjOption(6, 1);
        model->SetScnObjOption(7, 1);
        model->SetScnObjOption(8, 1);
        model->SetScnObjOption(9, 0);
    }
}

void grMadein::pauseEntity(bool isPause) {
    if (isPause == true) {
        m_motionRatio = 0.0f;
    } else {
        m_motionRatio = 1.0f;
    }
}

void grMadein::startEntityLoop(int loopCount) {
    startEntity();
    m_loopCount = loopCount;
}

void grMadein::startEntityAutoLoop() {
    gfModelAnimation* anim = m_modelAnims[0];
    startEntity();
    anim->setLoop(true);
}

bool grMadein::isEndEntity() {
    gfModelAnimation* anim = m_modelAnims[0];
    if (anim == NULL) {
        return false;
    }
    if (m_loopCount == 0) {
        if (anim->getFrame() >= (float)anim->getFrameCount()) {
            return true;
        }
    } else if (anim->getFrame() >= (float)anim->getFrameCount() && m_loopCount == 0) {
        return true;
    }
    return false;
}

bool grMadein::isFrameEndOffset(float offset) {
    gfModelAnimation* anim = m_modelAnims[0];
    if (anim == NULL) {
        return false;
    }
    if (m_loopCount == 0) {
        if (offset + anim->getFrame() >= (float)anim->getFrameCount()) {
            return true;
        }
    } else if (offset + anim->getFrame() >= (float)anim->getFrameCount() && m_loopCount == 0) {
        return true;
    }
    return false;
}

float grMadein::getEntityFrame() {
    gfModelAnimation* anim = m_modelAnims[0];
    if (anim == NULL) {
        return 0.0f;
    } else {
        return anim->getFrame();
    }
}

bool grMadein::isFrameOffset(float offset) {
    gfModelAnimation* anim = m_modelAnims[0];
    if (anim == NULL) {
        return false;
    }
    if (m_loopCount == 0) {
        if (anim->getFrame() >= offset) {
            return true;
        }
    } else if (anim->getFrame() >= offset && m_loopCount == 0) {
        return true;
    }
    return false;
}

void grMadein::setMotion(u32 anmIndex) {
    nw4r::g3d::ScnMdl* sceneMdl = m_sceneModels[0];
    if (sceneMdl == NULL) {
        return;
    }
    gfModelAnimation* modelAnim = m_modelAnims[0];
    if (modelAnim == NULL) {
        return;
    }
    nw4r::g3d::ResMdl model = sceneMdl->m_resMdl;
    if (!model.IsValid()) {
        return;
    }
    modelAnim->unbindNodeAnim(sceneMdl);
    modelAnim->unbindVisibleAnim(sceneMdl);
    modelAnim->unbindTexAnim(sceneMdl);
    modelAnim->unbindTexSrtAnim(sceneMdl);
    modelAnim->unbindMatColAnim(sceneMdl);
    bool result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > anmIndex);
    if (result) {
        setChrAnim2U32(anmIndex, model, modelAnim, m_heapType);
    }
    result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > anmIndex);
    if (result) {
        setVisibilityAnim2U32(anmIndex, model, modelAnim, m_heapType);
    }
    result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > anmIndex);
    if (result) {
        setTexPatAnim2U32(anmIndex, model, modelAnim, m_heapType);
    }
    result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > anmIndex);
    if (result) {
        setTexSortAnim2U32(anmIndex, model, modelAnim, m_heapType);
    }
    result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > anmIndex);
    if (result) {
        setColorAnim2U32(anmIndex, model, modelAnim, m_heapType);
    }
    gfModelAnimation::bind(sceneMdl, modelAnim);
}

void grMadein::setMotionDetails(u32 anmChrIndex, u32 anmVisIndex, u32 anmTexPatIndex, u32 anmTexSrtIndex, u32 anmClrIndex) {
    nw4r::g3d::ScnMdl* sceneMdl = m_sceneModels[0];
    if (sceneMdl == NULL) {
        return;
    }
    gfModelAnimation* modelAnim = m_modelAnims[0];
    if (modelAnim == NULL) {
        return;
    }
    nw4r::g3d::ResMdl model = sceneMdl->m_resMdl;
    if (!model.IsValid()) {
        return;
    }
    modelAnim->unbindNodeAnim(sceneMdl);
    modelAnim->unbindVisibleAnim(sceneMdl);
    modelAnim->unbindTexAnim(sceneMdl);
    modelAnim->unbindTexSrtAnim(sceneMdl);
    modelAnim->unbindMatColAnim(sceneMdl);
    bool result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > anmChrIndex);
    if (result) {
        setChrAnim2U32(anmChrIndex, model, modelAnim, m_heapType);
    }
    result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > anmVisIndex);
    if (result) {
        setVisibilityAnim2U32(anmVisIndex, model, modelAnim, m_heapType);
    }
    result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > anmTexPatIndex);
    if (result) {
        setTexPatAnim2U32(anmTexPatIndex, model, modelAnim, m_heapType);
    }
    result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > anmTexSrtIndex);
    if (result) {
        setTexSortAnim2U32(anmTexSrtIndex, model, modelAnim, m_heapType);
    }
    result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > anmClrIndex);
    if (result) {
        setColorAnim2U32(anmClrIndex, model, modelAnim, m_heapType);
    }
    gfModelAnimation::bind(sceneMdl, modelAnim);
}

// BYTES: both parameters are __restrict (the loads of the two objects move above the register saves and the member stores).
void grMadein::onDamage(int index, soDamage* __restrict damage, soDamageAttackerInfo* __restrict attackerInfo) {
    if (attackerInfo->m_indirectSoKind == 0) {
        int playerNo = g_ftManager->getPlayerNo(attackerInfo->m_indirectEntryId);
        if (playerNo != -1) {
            m_hitPointInfo->m_lastPlayerHit = playerNo;
            m_hitPointInfo->m_lastDamageTaken = damage->unk4; // damageAdd
            m_hitPointInfo->m_lastSide = damage->unk7c; // lr
            m_hitPointInfo->m_hitPos = reinterpret_cast<Vec3f&>(damage->unk80); // pos
            m_hitPointInfo->m_lastSpeed = reinterpret_cast<Vec2f&>(damage->unk8c); // speed
            m_isHit = true;
        }
    }
}

void grMadein::onInflictEach(soCollisionLog* collisionLog, float power) {
    Vec3f pos = getPos();
    Vec3f playerPos;
    ftManager* manager = g_ftManager;
    int entryId = manager->getEntryIdFromTaskId(collisionLog->m_taskId, NULL);
    if (entryId != -1) {
        m_attackInfo->m_playerNo = manager->getPlayerNo(entryId);
        if (stMelee::getPlayerPosition(m_attackInfo->m_playerNo, &playerPos) == true) {
            Vec3f groundPos = pos;
            m_attackInfo->m_power = power;
            m_attackInfo->m_playerHit[m_attackInfo->m_playerNo] = true;
            m_attackInfo->m_hitRelPos = groundPos - playerPos;
        }
    }
}

// HYPOTHESIS: the original tests the lander with an inline helper like this one.
static inline bool grMadeinIsLandingTask(int taskId) {
    gfTask* task = gfTaskScheduler::getInstance()->getTask(taskId);
    if (task != NULL && task->m_taskCategory != gfTask::Category_Item) {
        return true;
    }
    return false;
}

void grMadein::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    int taskId = collStatus->m_taskId;
    if (m_useLandCheck != true || grMadeinIsLandingTask(taskId)) {
        m_landerTaskId = taskId;
        m_isLandedOn = true;
    }
}

void grMadein::switchToMatrix() {
    m_calcWorldCallBack.m_nodeCallbackDatas->m_flags &= ~7;
    m_calcWorldCallBack.m_nodeCallbackDatas->m_flags |= 8;
}

void grMadein::setMatrix(Matrix* matrix, bool followAttack) {
    m_calcWorldCallBack.m_nodeCallbackDatas->m_matrix = *matrix;
    if (!followAttack) {
        fn_8003E5B4(&m_calcWorldCallBack.m_nodeCallbackDatas->m_matrix);
    }
    setPos(matrix);
}
