#include <ai/ai_mgr.h>
#include <cm/cm_controller_ai.h>
#include <ec/ec_mgr.h>
#include <ef/ef_screen.h>
#include <gf/gf_3d_scene.h>
#include <gm/gm_global.h>
#include <gr/collision/gr_collision.h>
#include <gr/gr_poke_trainer.h>
#include <memory.h>
#include <mt/mt_trig.h>
#include <nw4r/g3d/g3d_anmscn.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_triangular.h>
#include <nw4r/snd/snd_SoundSystem.h>
#include <revolution/MTX.h>
#include <st/st_area_manager.h>
#include <st/stage.h>
#include <types.h>
#include <snd/snd_system.h>
#include <st/se_util.h>

// ecMgr::killEffectGroup (main.dol 0x80060E20, map name; parameters from the call).
extern "C" void fn_80060E20(ecMgr* mgr, int group, int unk2, int unk3, int unk4, int unk5);
// gfSceneRoot::setResAnmScn (main.dol 0x8000D2E0), still called by this name from mu_title_sunset.
extern "C" void fn_8000D2E0(gfSceneRoot* root, nw4r::g3d::ResAnmScn* anmScn, int unk);
extern "C" void fn_8009D158(CameraController* camera, cmStageParamPaused* param);
extern "C" void fn_8009D21C(CameraController* camera, cmStageParamFixed* param);

// BYTES: g_grCollisionList is declared as a list of grCollisionHandle, but its nodes are the grCollision links at
// +0x30 (same view as gr_collision.cpp).
typedef nw4r::ut::LinkList<grCollision, 0x30> grCollisionNodeList;
static inline grCollisionNodeList& collisionList() {
    return reinterpret_cast<grCollisionNodeList&>(g_grCollisionList);
}

// The stage area manager singleton (stAreaManager's instance pointer, created on first use).
extern stAreaManager* lbl_27_bss_5780;

static inline stAreaManager* getAreaManager() {
    if (lbl_27_bss_5780 == NULL) {
        lbl_27_bss_5780 = new (Heaps::System) stAreaManager();
    }
    return lbl_27_bss_5780;
}

static inline void updateGameFrame() {
    g_stGameFrame.m_frameDelta = g_GameGlobal->getGameFrameDelta();
    g_stIsJustGameFrame = g_GameGlobal->isJustGameFrame();
}

// HYPOTHESIS: the magic words of the stage parameter (STPM) and stage data (STDT) blocks are string literals
// compared as words; the original keeps them in .data like the other literals of this unit.
static inline bool isBlock(stDataContainer* container, const char* magic) {
    return container->m_filedata->m_MAGIC == *reinterpret_cast<const u32*>(magic);
}

Stage::Stage(const char* name, srStageKind stageKind)
    : gfTask(name, Category_Stage, 1, 2, true),
      m_stageKind(stageKind),
      unk4E(0),
      unk4F(0),
      unk50(0),
      unk54(0),
      m_collConv(NULL),
      m_shadowTex(NULL),
      m_stageParamContainer(NULL),
      m_stageDataContainer(NULL),
      unkAC(false),
      m_fighterDeadEffectSizeRate(1.0f),
      m_enemyDeadEffectSizeRate(0.5f),
      unkB8(0),
      unkE9(true),
      unkEA(true),
      m_isDevil(false),
      unk194(0),
      unk199(false),
      unk19A(false),
      unk19B(false),
      unk19C(false),
      unk19D(false),
      unk19E(false),
      unk19F(false) {
    g_Stage = this;
    initializeStage();
}

void Stage::initializeStage() {
    unk40 = 0;
    m_cameraParam1 = NULL;
    unk7C = false;
    unk7D = 0;
    unk4D = 0;
    unk49 = 0;
    unk4A = 0;
    unk4B = 0;
    unk4C = 0;
    unk4E = 0;
    unk4F = 0;
    unk50 = 0;
    unk54 = 0;
    m_cameraParam2 = NULL;
    unk84 = 0;
    m_headGround = NULL;
    m_stagePositions = NULL;
    m_shadow = NULL;
    m_stageParam = NULL;
    m_stageData = NULL;
    m_unk2 = false;
    m_unk3 = 0;
    m_unk4 = 0.0f;
    m_frameRuleTime = 0.0f;
    m_deadRange.m_left = -4096.0f;
    m_deadRange.m_right = 4096.0f;
    m_deadRange.m_up = 4096.0f;
    m_deadRange.m_down = -4096.0f;
    m_aiRange.m_left = -4096.0f;
    m_aiRange.m_right = 4096.0f;
    m_aiRange.m_up = 4096.0f;
    m_aiRange.m_down = -4096.0f;
    updateGameFrame();
    stShadow* shadow = stShadow::create(0x10, 0x18);
    m_shadow = shadow;
    shadow->m_connectedTask = this;
    if (m_attachedTask == NULL) {
        m_attachedTask = shadow;
    } else {
        gfTask* last = m_attachedTask;
        while (last->m_nextTask != NULL) {
            last = last->m_nextTask;
        }
        last->m_nextTask = shadow;
    }
    m_triggerMng = new (Heaps::StageInstance) stTriggerMng("stTriggerManager");
    getAreaManager()->initMng(0x10);
    m_pokeTrainerPos = NULL;
    m_pokeTrainerPosIndex = 0;
    m_pokeTrainerPosCount = 0;
    m_pokeTrainerPosType = 0;
    m_motionRatioBlend.m_start = 0.0f;
    m_motionRatioBlend.m_target = 0.0f;
    m_motionRatioBlend.m_frame = 0.0f;
    m_motionRatioBlend.m_endFrame = 0.0f;
    m_motionSubRatioBlend.m_start = 0.0f;
    m_motionSubRatioBlend.m_target = 0.0f;
    m_motionSubRatioBlend.m_frame = 0.0f;
    m_motionSubRatioBlend.m_endFrame = 0.0f;
    unkE8 = 0;
    m_devilOffset.m_x = 0.0f;
    m_devilOffset.m_y = 0.0f;
    unkF4 = 0.0f;
}

static inline void clearSndEffect(sndSystem* snd) {
    for (int i = 0; i < 1; i++) {
        nw4r::snd::SoundSystem::ClearEffect(static_cast<nw4r::snd::AuxBus>(i), 0);
        snd->m_effectFlags = 0;
    }
}

static inline void set3DListenerDefault() {
    nw4r::math::VEC3 pos(0.0f, 0.0f, 0.0f);
    nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
    float z = -nw4r::math::CosFIdx(0.0f);
    float x = nw4r::math::SinFIdx(0.0f);
    nw4r::math::VEC3 dir(x, 0.0f, z);
    nw4r::math::VEC3 target = pos + dir;
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34LookAt(&mtx, &pos, &up, &target);
    g_sndSystem->m_3DListener.SetMatrix(mtx);
}

static inline void initSoundParametersBody() {
    set3DListenerDefault();
    g_sndSystem->m_3DListener.SetInteriorSize(50.0f);
    g_sndSystem->m_3DListener.SetMaxVolumeDistance(60.0f);
    g_sndSystem->m_3DListener.SetUnitDistance(150.0f);
    clearSndEffect(g_sndSystem);
}

void Stage::initSoundParameters() {
    set3DListenerDefault();
    g_sndSystem->m_3DListener.SetInteriorSize(50.0f);
    g_sndSystem->m_3DListener.SetMaxVolumeDistance(60.0f);
    g_sndSystem->m_3DListener.SetUnitDistance(150.0f);
    clearSndEffect(g_sndSystem);
}

void Stage::testStageParamInit(gfArchive* archive, int fileIndex) {
    stDataContainerData* data = static_cast<stDataContainerData*>(archive->getData(Data_Type_Misc, fileIndex, 0xFFFE));
    initSoundParametersBody();
    if (data != NULL) {
        m_stageParamContainer = stDataMultiContainer::create(data, Heaps::StageInstance);
        if (isBlock(m_stageParamContainer, "STPM")) {
            m_stageParam = static_cast<stParam*>(static_cast<void*>(m_stageParamContainer->getData(0)));
        }
        setSoundParameters(m_stageParam);
    }
}

void Stage::testStageInfoInit(float* param) {
    float left = -100.0f;
    float bottom = -30.0f;
    float right = 100.0f;
    param[0] = -20.0f;
    param[1] = 0.1f;
    param[2] = 0.0f;
    param[3] = 0.0f;
    param[4] = 10.1f;
    param[5] = 0.0f;
    param[6] = 20.0f;
    param[7] = 10.1f;
    param[8] = 0.0f;
    param[9] = -20.0f;
    param[10] = 24.1f;
    param[11] = 0.0f;
    param[12] = -1200.0f;
    param[13] = 3000.0f;
    param[14] = 200.0f;
    param[15] = left;
    param[16] = left - right;
    param[17] = right + right;
    param[18] = right + right;
    param[19] = bottom - 200.0f;
    param[20] = 0.15f;
    param[21] = 0.2f;
    param[22] = 200.0f;
    param[23] = 1000.0f;
    param[24] = 0.0f;
    param[25] = 0.0f;
    param[26] = 0.0f;
    param[27] = 1.0f;
    param[28] = 1.0f;
    param[30] = 0.0f;
    param[31] = 0.52359879f;
    param[29] = 1.0f;
    if (m_stageParam != NULL) {
        param[27] = m_stageParam->m_fighterBubbleBufferMultiplier;
        param[28] = m_stageParam->_72;
        param[29] = m_stageParam->m_cameraSpeed;
        param[22] = m_stageParam->m_camMinZ;
        param[23] = m_stageParam->m_camMaxZ;
        if (((u32)((u8)g_GameGlobal->m_modeMelee->m_meleeInitData._0x5[0] >> 3) & 3U) == 2U) {
            param[30] = mtConvDegToRad(m_stageParam->m_camMaxTilt);
        } else {
            param[30] = mtConvDegToRad(m_stageParam->m_camMinTilt);
        }
        param[31] = mtConvDegToRad(m_stageParam->m_camFOV);
        param[20] = m_stageParam->m_camVerticalRotationFactor;
        param[21] = m_stageParam->m_camHorizontalRotationFactor;
        if (CameraController::getInstance() != NULL) {
            cmStageParamPaused paused;
            paused.m_angle = m_stageParam->m_pauseCamAngle;
            paused.m_zoomIn = m_stageParam->m_pauseCamZoomIn;
            paused.m_zoomDefault = m_stageParam->m_pauseCamZoomDefault;
            paused.m_zoomOUt = m_stageParam->m_pauseCamZoomOut;
            paused.m_rotYMin = m_stageParam->m_pauseCamRotYMin;
            paused.m_rotYMax = m_stageParam->m_pauseCamRotYMax;
            paused.m_rotXMin = m_stageParam->m_pauseCamRotXMin;
            paused.m_rotXMax = m_stageParam->m_pauseCamRotXMax;
            paused.m_centerPos.m_x = m_stageParam->m_pauseCamCenterPos.m_x;
            paused.m_centerPos.m_y = m_stageParam->m_pauseCamCenterPos.m_y;
            paused.m_centerPos.m_z = m_stageParam->m_pauseCamCenterPos.m_z;
            paused.m_offsetRange.m_0 = 0.0f;
            paused.m_offsetRange.m_4 = 0.0f;
            paused.m_offsetRange.m_8 = 0.0f;
            paused.m_offsetRange.m_12 = 0.0f;
            fn_8009D158(CameraController::getInstance(), &paused);

            cmStageParamFixed fixed;
            fixed.m_centerPos.m_x = m_stageParam->m_fixedCamCenterPos.m_x;
            fixed.m_centerPos.m_y = m_stageParam->m_fixedCamCenterPos.m_y;
            fixed.m_centerPos.m_z = m_stageParam->m_fixedCamCenterPos.m_z;
            fixed.m_fov = m_stageParam->m_fixedCamFOV;
            fixed.m_verticalAngle = m_stageParam->m_fixedVerticalAngle;
            fixed.m_horizontalAngle = m_stageParam->m_fixedHorizontalAngle;
            fn_8009D21C(CameraController::getInstance(), &fixed);
        }
    }
}

void Stage::closeStage() {
    g_gfSceneRoot->removeResAnmScn();
    g_ecMgr->killEffectGroup(0, 0, 1, 1, 0);
    if (m_pokeTrainerPos != NULL) {
        delete[] m_pokeTrainerPos;
        m_pokeTrainerPos = NULL;
    }
    u32 numCollisions = collisionList().GetSize();
    for (u32 i = 0; i < numCollisions; i++) {
        delete &collisionList().GetFront();
    }
    if (m_collConv != NULL) {
        delete m_collConv;
        m_collConv = NULL;
    }
    for (int i = 0;; i++) {
        Ground* ground = getGround(i);
        if (ground == NULL) {
            break;
        }
        ground->preExit();
        ground->exit();
    }
    m_headGround = NULL;
    if (m_cameraParam2 != NULL) {
        delete m_cameraParam2;
        m_cameraParam2 = NULL;
    }
    if (m_stagePositions != NULL) {
        delete m_stagePositions;
        m_stagePositions = NULL;
    }
    if (m_stageParamContainer != NULL) {
        m_stageParam = NULL;
        delete m_stageParamContainer;
        m_stageParamContainer = NULL;
    }
    if (m_stageDataContainer != NULL) {
        m_stageData = NULL;
        delete m_stageDataContainer;
        m_stageDataContainer = NULL;
    }
    g_cmAIController->unk94_20 = false;
    g_aiMgr->clearDangerZone(0);
    g_efScreen->m_notify = NULL;
}

void Stage::processBegin() {
    updateGameFrame();
    if (m_shadow) {
        m_shadow->clearShadowObject();
    }
    switch (unk40) {
        case 0:
            unk40 = 1;
        case 1:
            if (loading()) {
                createObj();
                unk40 = 2;
            }
            break;
        case 3:
            unk40 = 4;
            break;
        case 4:
            process();
            break;
    }
}

static inline float clampRatio(float x, float low, float high) {
    x = nw4r::math::FSelect(x - low, x, low);
    return nw4r::math::FSelect(x - high, high, x);
}

// HYPOTHESIS: cleared at the start of every stage animation pass (main.dol .sbss, no other users known).
extern u32 lbl_805A0368;

void Stage::processAnim() {
    lbl_805A0368 = 0;
    // HYPOTHESIS: the stage's motion ratios blend towards their targets, see MotionRatioBlend; the clamp is
    // an FSelect clamp.
    if (m_motionRatioBlend.m_endFrame != 0.0f) {
        m_motionRatioBlend.m_frame += g_GameGlobal->getGameFrameDelta();
        float t = m_motionRatioBlend.m_frame / m_motionRatioBlend.m_endFrame;
        t = clampRatio(t, 0.0f, 1.0f);
        g_GameGlobal->m_stageData->m_motionRatio = m_motionRatioBlend.m_start + t * (m_motionRatioBlend.m_target - m_motionRatioBlend.m_start);
        if (1.0f == t) {
            m_motionRatioBlend.m_start = 0.0f;
            m_motionRatioBlend.m_target = 0.0f;
            m_motionRatioBlend.m_frame = 0.0f;
            m_motionRatioBlend.m_endFrame = 0.0f;
        }
    }
    if (m_motionSubRatioBlend.m_endFrame != 0.0f) {
        m_motionSubRatioBlend.m_frame += g_GameGlobal->getGameFrameDelta();
        float t = m_motionSubRatioBlend.m_frame / m_motionSubRatioBlend.m_endFrame;
        t = clampRatio(t, 0.0f, 1.0f);
        g_GameGlobal->m_stageData->m_motionSubRatio = m_motionSubRatioBlend.m_start + t * (m_motionSubRatioBlend.m_target - m_motionSubRatioBlend.m_start);
        if (1.0f == t) {
            m_motionSubRatioBlend.m_start = 0.0f;
            m_motionSubRatioBlend.m_target = 0.0f;
            m_motionSubRatioBlend.m_frame = 0.0f;
            m_motionSubRatioBlend.m_endFrame = 0.0f;
        }
    }
    if (unkE8 == 1) {
        updateStagePositions();
    }
    if (m_stagePositions != NULL) {
        // HYPOTHESIS: the copy swaps the two depth limits (+0x18/+0x1C) on the way into the camera.
        cmStageParam param;
        param.m_range = m_cameraParam1->m_range;
        param.m_verticalRotationFactor = m_cameraParam1->m_verticalRotationFactor;
        param.m_horizontalRotationFactor = m_cameraParam1->m_horizontalRotationFactor;
        param.m_maxZ = m_cameraParam1->m_minZ;
        param.m_minZ = m_cameraParam1->m_maxZ;
        param.m_centerPos = m_cameraParam1->m_centerPos;
        param.m_fighterBubbleBufferMultiplier = m_cameraParam1->m_fighterBubbleBufferMultiplier;
        param.m_48 = m_cameraParam1->m_48;
        param.m_speed = m_cameraParam1->m_speed;
        param.m_tiltThreshold = m_cameraParam1->m_tiltThreshold;
        param.m_fov = m_cameraParam1->m_fov;
        CameraController::getInstance()->setCameraRange(&m_cameraParam1->m_range);
        CameraController::getInstance()->setStageParam(&param);
    }
}

void Stage::processUpdate() { }

void Stage::processMapCorrection() { }

void Stage::processFixCamera() {
    if (m_stagePositions != NULL) {
        m_stagePositions->getDeadRange(&m_deadRange);
        CameraController::getInstance()->setDeadRange(&m_deadRange);
    }
}

void Stage::processEnd() {
    if (unk40 == 4) {
        updateGameFrame();
    }
}

void Stage::renderPre() {
    if (m_shadow) {
        m_shadow->clearShadowObject();
    }
}

bool Stage::loading() {
    return true;
}

void Stage::startLoadLocalData() { }

bool Stage::isLoadLocalData() {
    return true;
}

int Stage::entryLocalData() {
    return 1;
}

void Stage::removeLocalData() { }

void Stage::createObj() { }

void Stage::initPosPokeTrainer(int count, int type) {
    if (count != 0) {
        switch (type) {
            case 0:
                m_pokeTrainerPos = new (Heaps::StageInstance) Vec3f[(u8)count * 2];
                memset(m_pokeTrainerPos, 0, count * sizeof(Vec3f) * 2);
                break;
            case 1:
                m_pokeTrainerPos = new (Heaps::StageInstance) Vec3f[count];
                memset(m_pokeTrainerPos, 0, count * sizeof(Vec3f));
                break;
            default:
                return;
        }
        m_pokeTrainerPosCount = count;
        m_pokeTrainerPosType = type;
    }
}

void Stage::createObjPokeTrainer(gfArchive* filedata, int fileIndex, const char* name, Vec3f* pokeTrainerPos, Vec3f* unk2) {
    if (pokeTrainerPos != NULL) {
        grPokeTrainer* ground = grPokeTrainer::create(fileIndex, name, "grPokeTrainer");
        if (ground != NULL) {
            addGround(ground);
            ground->startup(filedata, 0, gfSceneRoot::Layer_Ground);
            ground->setStageData(m_stageData);
            ground->setPosWork(unk2);
            ground->setPosDstWork(pokeTrainerPos);
        }
    }
}

void Stage::process() { }

void Stage::addGround(Ground* ground) {
    if (m_headGround == NULL) {
        m_headGround = ground;
    } else {
        Ground* last = m_headGround;
        while (last->m_nextGround != NULL) {
            last = last->m_nextGround;
        }
        last->m_nextGround = ground;
    }
}

int Stage::getZoneLightSetIndex() {
    return 0x14;
}

void Stage::removeGround(Ground* ground) {
    Ground* cur = m_headGround;
    Ground* prev = NULL;
    while (cur != NULL) {
        if (cur == ground) {
            break;
        }
        prev = cur;
        cur = cur->m_nextGround;
    }
    if (cur != NULL) {
        Ground* next = cur->m_nextGround;
        if (prev == NULL) {
            m_headGround = next;
        } else {
            prev->m_nextGround = next;
        }
    }
}

u32 Stage::getGroundNum() {
    u32 num = 0;
    for (Ground* ground = m_headGround; ground; ground = ground->m_nextGround) {
        num++;
    }
    return num;
}

Ground* Stage::getGround(int index) {
    Ground* ground = m_headGround;
    while (index != 0 && ground) {
        ground = ground->m_nextGround;
        index--;
    }
    return ground;
}

void Stage::setCollision(grCollision* coll) { }

grCollision* Stage::getCollision(int index) {
    grCollisionNodeList::Iterator it = collisionList().GetBeginIter();
    for (u32 i = 0; i < (u32)index; i++) {
        it++;
    }
    return &*it;
}

u32 Stage::getCollisionNum() {
    return collisionList().GetSize();
}

bool Stage::registScnAnim(nw4r::g3d::ResFileData* data, u32 index) {
    bool result = false;
    nw4r::g3d::ResFile file(data);
    if (data != NULL && file.HasResAnmScn()) {
        nw4r::g3d::ResAnmScn scn = file.GetResAnmScn(index);
        scn.Bind(scn);
        g_gfSceneRoot->setResAnmScn(&scn, 0xF);
        result = true;
    }
    return result;
}

bool Stage::registShadowTexture(void* data, u32 index) {
    bool result = false;
    nw4r::g3d::ResFile file(data);
    nw4r::g3d::ResFile::Init(&file);
    if (file.ptr() != NULL && file.HasResTex()) {
        m_shadowTex = file.GetResTex(index);
        result = true;
    }
    return result;
}

void Stage::clearShadow() {
    if (m_shadow) {
        m_shadow->clearShadowObject();
    }
}

void Stage::renderDebug() { }

void Stage::renderDebugPositions() { }

grCollision* Stage::createCollision(gfArchive* archive, int index, Ground* ground) {
    grCollision* collision;
    if (archive == NULL) {
        return NULL;
    }
    grCollData* collData = new (Heaps::StageInstance) grCollData;
    if (collData == NULL) {
        return NULL;
    }
    testCollDataInit(archive, collData, index);
    collision = grCollision::create(this, collData, ground, 1);
    delete collData;
    return collision;
}

void Stage::clearCameraParam() {
    if (m_cameraParam2 != NULL) {
        delete m_cameraParam2;
        m_cameraParam2 = NULL;
    }
}

// The stage's debug report (compiled out in this build: it only spills its arguments; name from the map).
static void srReportLessMastar(const char* format, ...) { }

void Stage::testCollDataInit(gfArchive* archive, grCollData* collData, u32 index) {
    grCollData* data = static_cast<grCollData*>(archive->getData(Data_Type_Misc, index, 0xFFFE));
    memset(collData, 0, sizeof(grCollData));
    if (data != NULL) {
        collData->m_vtxLen = data->m_vtxLen;
        collData->m_lineLen = data->m_lineLen;
        collData->m_jointLen = data->m_jointLen;
        collData->m_unk1 = data->m_unk1;
        // The file stores the three tables as offsets from its start.
        collData->m_vtxDatas = reinterpret_cast<grCollData::VtxData*>(reinterpret_cast<u32>(data->m_vtxDatas) + reinterpret_cast<u32>(data));
        collData->m_lineDatas = reinterpret_cast<grCollData::LineData*>(reinterpret_cast<u32>(data->m_lineDatas) + reinterpret_cast<u32>(data));
        collData->m_jointDatas = reinterpret_cast<grCollData::JointData*>(reinterpret_cast<u32>(data->m_jointDatas) + reinterpret_cast<u32>(data));
    } else {
        srReportLessMastar("\x1B[31m Collision binary is not found! \x1B[0m \n");
        if (m_collConv == NULL) {
            m_collConv = grCollConv::create();
            m_collConv->process(NULL);
        }
        collData->m_vtxLen = m_collConv->getVtxLen();
        collData->m_lineLen = m_collConv->getLineLen();
        collData->m_jointLen = m_collConv->getJointLen();
        collData->m_unk1 = m_collConv->m_unk6;
        collData->m_vtxDatas = reinterpret_cast<grCollData::VtxData*>(m_collConv->getVtxData());
        collData->m_lineDatas = reinterpret_cast<grCollData::LineData*>(m_collConv->getLineData());
        collData->m_jointDatas = reinterpret_cast<grCollData::JointData*>(m_collConv->getJointData());
    }
}

bool Stage::stageParamChange(u32 index) {
    stDataMultiContainer* container = m_stageParamContainer;
    if (container != NULL && isBlock(container, "STPM")) {
        stParam* param = reinterpret_cast<stParam*>(container->getData(index));
        if (param != NULL) {
            m_stageParam = param;
            return true;
        }
    }
    return false;
}

void Stage::testStageDataInit(gfArchive* archive, int fileIndex, int unk2) {
    stDataContainerData* data = static_cast<stDataContainerData*>(archive->getData(Data_Type_Misc, fileIndex, 0xFFFE));
    if (data != NULL) {
        m_stageDataContainer = stDataMultiContainer::create(data, Heaps::StageInstance);
        if (isBlock(m_stageDataContainer, "STDT")) {
            m_stageData = m_stageDataContainer->getData(0);
        }
    }
}

void Stage::getFighterStartPos(Vec3f* startPos, int fighterIndex) {
    startPos->m_z = 0.0f;
    startPos->m_y = 0.0f;
    startPos->m_x = 0.0f;
    if ((u32)fighterIndex < 4 && m_stagePositions != NULL) {
        m_stagePositions->getPlayerStartPos(fighterIndex, startPos);
    }
}

void Stage::getFighterReStartPos(Vec3f* startPos, int fighterIndex) {
    startPos->m_z = 0.0f;
    startPos->m_y = 0.0f;
    startPos->m_x = 0.0f;
    if ((u32)fighterIndex < 4 && m_stagePositions != NULL) {
        m_stagePositions->getPlayerReStartPos(fighterIndex, startPos);
    }
}

bool Stage::isReStartSamePoint() {
    return false;
}

void Stage::getPokeTrainerStartPos(Vec3f* pos, u32 index) {
    pos->m_z = 0.0f;
    pos->m_y = 0.0f;
    pos->m_x = 0.0f;
    if (index < 4 && m_stagePositions != NULL) {
        m_stagePositions->getTrainerStartPos(index, pos);
    }
}

u8 Stage::getItemPosCount() {
    if (m_stagePositions == NULL) {
        return 0;
    }
    return m_stagePositions->m_itemPosCount;
}

void Stage::getItemPos(Vec3f* pos, Vec3f* safePos, u32 index) {
    pos->m_z = 0.0f;
    pos->m_y = 0.0f;
    pos->m_x = 0.0f;
    safePos->m_z = 0.0f;
    safePos->m_y = 0.0f;
    safePos->m_x = 0.0f;
    if (m_stagePositions != NULL) {
        m_stagePositions->getItemPos(index, pos, safePos);
    }
}

void Stage::getRandItemPos(Vec3f* pos) {
    pos->m_z = 0.0f;
    pos->m_y = 0.0f;
    pos->m_x = 0.0f;
    if (m_stagePositions != NULL) {
        m_stagePositions->getRandItemPos(pos);
    }
}

void Stage::getKirifudaPos(Vec3f* pos, u32 index) {
    pos->m_z = 0.0f;
    pos->m_y = 0.0f;
    pos->m_x = 0.0f;
    switch (index) {
        case 5:
            if (m_stageParam != NULL) {
                pos->m_x = m_stageParam->m_iceClimbersFinalPos.m_x;
                pos->m_y = m_stageParam->m_iceClimbersFinalPos.m_y;
                pos->m_z = m_stageParam->m_iceClimbersFinalPos.m_z;
            }
            break;
        default:
            if (m_stagePositions != NULL) {
                m_stagePositions->getKirifudaPos(index, pos);
            }
            break;
    }
}

float Stage::getKirifudaAngle(u32 index) {
    if (m_stageParam == NULL) {
        return 30.0f;
    }
    if (index >= 7) {
        return 30.0f;
    }
    switch (index) {
        case 2:
            return m_stageParam->m_olimarFinalCamAngle;
        default:
            return 30.0f;
    }
}

void Stage::getKirifudaScale(Vec3f* scale, u32 index) {
    scale->m_x = 1.0f;
    scale->m_y = 1.0f;
    scale->m_z = 1.0f;
    if (m_stageParam != NULL && index < 7) {
        switch (index) {
            case 5:
                scale->m_x = m_stageParam->m_iceClimbersFinalScale.m_x;
                scale->m_y = m_stageParam->m_iceClimbersFinalScale.m_y;
                break;
            case 6:
                scale->m_x = m_stageParam->m_pitFinalPalutenaScale.m_x;
                scale->m_y = m_stageParam->m_pitFinalPalutenaScale.m_y;
                break;
        }
    }
}

u8 Stage::getKirifudaModelType(u32 index) {
    if (m_stageParam == NULL) {
        return 0;
    }
    if (index >= 7) {
        return 0;
    }
    switch (index) {
        case 6:
            return m_stageParam->m_kirifudaModelType;
        default:
            return 0;
    }
}

u8 Stage::getPokeTrainerPosCount() {
    return m_pokeTrainerPosCount;
}

void Stage::getPokeTrainerPos(Vec3f* pos, Vec3f* dstPos, u32 index) {
    pos->m_z = 0.0f;
    pos->m_y = 0.0f;
    pos->m_x = 0.0f;
    dstPos->m_z = 0.0f;
    dstPos->m_y = 0.0f;
    dstPos->m_x = 0.0f;
    switch (m_pokeTrainerPosType) {
        case 0: {
            u8 i = index;
            *pos = m_pokeTrainerPos[i * 2];
            *dstPos = m_pokeTrainerPos[i * 2 + 1];
            break;
        }
        case 1:
            *pos = m_pokeTrainerPos[index];
            *dstPos = m_pokeTrainerPos[index];
            break;
    }
}

float Stage::getFighterDeadEffectSizeRate() {
    return m_fighterDeadEffectSizeRate;
}

float Stage::getEnemyDeadEffectSizeRate() {
    return m_enemyDeadEffectSizeRate;
}

float Stage::getEnableZ() {
    if (m_stageParam == NULL) {
        return 0.0f;
    }
    return m_stageParam->m_enableZ;
}

void Stage::loadStageAttrParam(gfArchive* filedata, int fileIndex) {
    stDataContainerData* data = static_cast<stDataContainerData*>(filedata->getData(Data_Type_Misc, fileIndex, 0xFFFE));
    if (data != NULL) {
        m_collisionAttrParam.setCollisionAttrParamSet(data);
    }
}

void Stage::setStageAttackData(grGimmickDamageFloor* attackData, u32 index) {
    m_collisionAttrParam.setCollisionAttackData(attackData);
}

void Stage::debugCollision() {
    u32 i = 0;
    u32 num = getCollisionNum();
    for (; i != num; i++) {
        grCollision* coll = getCollision(i);
        if (coll != NULL) {
            u32 j = 0;
            u16 jointCount = coll->m_jointLen;
            for (; j != jointCount; j++) {
                coll->getJoint(j);
            }
        }
    }
}

void Stage::CameraParam::setParam(float* param) {
    m_range.m_left = param[16];
    m_range.m_right = param[17];
    m_range.m_up = param[18];
    m_range.m_down = param[19];
    m_verticalRotationFactor = param[22];
    m_horizontalRotationFactor = param[23];
    m_minZ = param[20];
    m_maxZ = param[21];
    m_centerPos.m_x = param[24];
    m_centerPos.m_y = param[25];
    m_centerPos.m_z = param[26];
    m_tiltThreshold = param[27];
    m_fov = param[28];
    m_speed = param[29];
    m_fighterBubbleBufferMultiplier = param[30];
    m_48 = param[31];
}

void Stage::loadStageAttackData(gfArchive* archive, int fileIndex, u8 attackRate) {
    stDataContainerData* data = static_cast<stDataContainerData*>(archive->getData(Data_Type_Misc, fileIndex, 0xFFFE));
    if (data != NULL) {
        const char* magic;
        stDataMultiContainer* container = stDataMultiContainer::create(data, Heaps::StageInstance);
        if (g_BlocMagic.data == container->m_filedata->m_MAGIC) {
            magic = "GDMD";
            stDataContainer* damageContainer;
            u32 containerIndex = 0;
            while ((damageContainer = container->searchContainer(*reinterpret_cast<const u32*>(magic), containerIndex++)) != NULL) {
                for (u32 dataIndex = 0; dataIndex < damageContainer->m_filedata->m_numFiles; dataIndex++) {
                    grGimmickDamageFloor* damageFloor = static_cast<grGimmickDamageFloor*>(static_cast<void*>(damageContainer->getData(dataIndex)));
                    m_collisionAttrParam.setCollisionAttackData(damageFloor);
                }
            }
        }
        delete container;
    }
    m_collisionAttrParam.m_attackRate = attackRate;
}

void Stage::createStagePositions(nw4r::g3d::ResFile* resFile) {
    m_stagePositions = stPositions::create(*resFile);
    updateStagePositions();
}

void Stage::createStagePositions() {
    m_stagePositions = stPositions::create();
    updateStagePositions();
}

void Stage::updateStagePositions() {
    if (m_stagePositions != NULL) {
        m_stagePositions->update();
        m_stagePositions->getCameraRange(&m_cameraParam1->m_range);
        m_stagePositions->getCameraCenter(&m_cameraParam1->m_centerPos);
        if (m_stageParam != NULL) {
            m_cameraParam1->m_range.m_right *= m_stageParam->m_camRight;
            m_cameraParam1->m_range.m_left *= m_stageParam->m_camLeft;
            m_cameraParam1->m_range.m_up *= m_stageParam->m_starKOCamTilt;
            m_cameraParam1->m_range.m_down *= m_stageParam->m_finalSmashCamTilt;
            g_gfSceneRoot->m_shadowPitch = m_stageParam->m_shadowPitch;
            g_gfSceneRoot->m_shadowYaw = m_stageParam->m_shadowYaw;
            g_gfSceneRoot->m_shadowRoll = m_stageParam->m_shadowRoll;
        }
    }
}

void Stage::enableDevil() {
    m_isDevil = true;
    g_cmAIController->unk94_80 = true;
}

void Stage::disableDevil() {
    m_isDevil = false;
    g_cmAIController->unk94_80 = false;
}

bool Stage::isDevil() {
    return m_isDevil;
}

void Stage::setDevilScrool(float x, float y) {
    if (x == 0.0f && y == 0.0f) {
        m_devilOffset.m_x = 0.0f;
        m_devilOffset.m_y = 0.0f;
        g_cmAIController->resetDevilOffset();
    } else {
        m_devilOffset.m_x += x;
        m_devilOffset.m_y += y;
        Vec2f offset(x, y);
        g_cmAIController->accDevilOffset(&offset);
    }
}

void Stage::getLucarioFinalTechniquePosition(Vec3f* pos) {
    pos->m_x = 0.0f;
    pos->m_y = 100.0f;
    pos->m_z = 0.0f;
}

bool Stage::isEnd() {
    return false;
}

bool Stage::isEventEnd(int param1, int* eventState, int* eventDecision) {
    return false;
}

GXColor Stage::getFinalTechniqColor() {
    GXColor color = { 0x14, 0x00, 0x04, 0xB8 };
    return color;
}

void Stage::setMotionRatio(float ratio, float frames) {
    if (frames == 0.0f) {
        g_GameGlobal->m_stageData->m_motionRatio = ratio;
        m_motionRatioBlend.m_start = 0.0f;
        m_motionRatioBlend.m_target = 0.0f;
        m_motionRatioBlend.m_frame = 0.0f;
        m_motionRatioBlend.m_endFrame = 0.0f;
    } else {
        m_motionRatioBlend.m_start = g_GameGlobal->m_stageData->m_motionRatio;
        m_motionRatioBlend.m_target = ratio;
        m_motionRatioBlend.m_frame = 0.0f;
        m_motionRatioBlend.m_endFrame = frames;
    }
}

void Stage::saveMotionRatio(MotionRatioBlend* save) {
    *save = m_motionRatioBlend;
}

void Stage::restoreMotionRatio(MotionRatioBlend* save) {
    m_motionRatioBlend = *save;
}

void Stage::setMotionSubRatio(float ratio, float frames) {
    if (frames == 0.0f) {
        g_GameGlobal->m_stageData->m_motionSubRatio = ratio;
        m_motionSubRatioBlend.m_start = 0.0f;
        m_motionSubRatioBlend.m_target = 0.0f;
        m_motionSubRatioBlend.m_frame = 0.0f;
        m_motionSubRatioBlend.m_endFrame = 0.0f;
    } else {
        m_motionSubRatioBlend.m_start = g_GameGlobal->m_stageData->m_motionSubRatio;
        m_motionSubRatioBlend.m_target = ratio;
        m_motionSubRatioBlend.m_frame = 0.0f;
        m_motionSubRatioBlend.m_endFrame = frames;
    }
}

void Stage::saveMotionSubRatio(MotionRatioBlend* save) {
    *save = m_motionSubRatioBlend;
}

void Stage::restoreMotionSubRatio(MotionRatioBlend* save) {
    m_motionSubRatioBlend = *save;
}

void Stage::notifyEventInfoReady() { }

void Stage::notifyEventInfoGo() { }

// HYPOTHESIS: state 3 is an empty player slot.
static inline bool isPokemonTrainerSlot(gmPlayerInitData& player) {
    if (player.m_state != 3) {
        if (player.m_characterKind == Character_PokeLizardon_Trainer) {
            return true;
        }
        if (player.m_characterKind == Character_PokeZenigame_Trainer) {
            return true;
        }
        if (player.m_characterKind == Character_PokeFushigisou_Trainer) {
            return true;
        }
    }
    return false;
}

bool Stage::isPokemonTrainer() {
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    for (int i = 0; i < 4; i++) {
        if (isPokemonTrainerSlot(melee->m_playersInitData[i])) {
            return true;
        }
    }
    return false;
}

void Stage::getItemPac(gfArchive** brres, gfArchive** param, itKind itemID, int variantID) { }

void Stage::getItemGenPac(gfArchive** archive) { }

void Stage::getItemPacEnemyFigure(gfArchive** archive) { }

void Stage::getEnemyPac(gfArchive** brres, gfArchive** param, gfArchive** enmCommon, gfArchive** primFaceBrres, EnemyKind enemyKind) { }

void Stage::getAdvRadarData(gfArchive**, gfArchive**) { }

stDestroyBossParamCommon Stage::getDestroyBossParamCommon(u32) {
    stDestroyBossParamCommon param = { 60, 60, 5.0f, 180, 240, 120 };
    return param;
}

void Stage::stAdventureEventGetItem(int entryId, itKind kind, int itVariation, int genParamId, int instanceId) { }

bool Stage::startAppear() {
    return false;
}

bool Stage::isAppear() {
    return false;
}

bool Stage::isStartAppearTimming() {
    return true;
}

void Stage::endAppear() { }

void Stage::setAppearKind(u8 kind) { }

void* Stage::getMadeinAiData() {
    return NULL;
}

bool Stage::isBamperVector() {
    return false;
}

void Stage::getBamperVector(Vec3f* vec) {
    if (vec) {
        vec->m_x = 0.0f;
        vec->m_y = 0.0f;
        vec->m_z = 0.0f;
    }
}

void Stage::setBlendColorEnable() {
    u32 i = 0;
    u32 num = getGroundNum();
    for (; i != num; i++) {
        Ground* ground = getGround(i);
        if (ground != NULL) {
            ground->setBlendColorEnable();
        }
    }
}

void Stage::setBlendColorDisable() {
    u32 i = 0;
    u32 num = getGroundNum();
    for (; i != num; i++) {
        Ground* ground = getGround(i);
        if (ground != NULL) {
            ground->setBlendColorDisable();
        }
    }
}

void Stage::setBlendColor(GXColor color) {
    u32 i = 0;
    u32 num = getGroundNum();
    for (; i != num; i++) {
        Ground* ground = getGround(i);
        if (ground != NULL) {
            ground->setBlendColor(color);
        }
    }
}

int Stage::getZoneState() {
    return 0;
}

void Stage::getZonePos(Vec3f* pos) { }

float Stage::getMagmaHeight() {
    return 0.0f;
}

float Stage::getAcidHeight() {
    return 0.0f;
}

u8 Stage::getIteamDropStatus() {
    return 1;
}

void Stage::setStageOutEffectInit() {
    unkE9 = false;
    unkEA = false;
}

void Stage::setStageInEffectInit() {
    unkE9 = true;
    unkEA = true;
}

void Stage::setVision(u8) { }

IfSmashAppearTask* Stage::getAppearTask() {
    return NULL;
}

void Stage::forceStopAppear() { }

void Stage::updateWind2ndOnly() { }

grGimmickWindData2nd* Stage::getWind2ndOnlyData() {
    return NULL;
}

bool Stage::createWind2ndOnly() {
    return false;
}

int StSeUtil::playSe(int sndId, float pan) {
    s32 handle = g_sndSystem->prepareSE(static_cast<SndID>(sndId), -1, -1);
    if (handle == -1) {
        return -1;
    }
    g_sndSystem->setPan(handle, pan);
    g_sndSystem->startSE(handle, 0, 0);
    return handle;
}

// HYPOTHESIS: grPokeTrainer's trivial setters are emitted in this object
void grPokeTrainer::setPosWork(Vec3f* posWork) { m_posWork = posWork; }
void grPokeTrainer::setPosDstWork(Vec3f* posDstWork) { m_posDstWork = posDstWork; }

// HYPOTHESIS: the three-argument playFrame stores unk1C and tail-calls the two-argument one
void StSeUtil::SeSeq::playFrame(s32 unk2, float frame, float unk1) {
    unk1C = unk1;
    playFrame(unk2, frame);
}

static inline void playSeLoopHelper(SndID id, float pan, s32* handle) {
    if (*handle == -1) {
        *handle = g_sndSystem->prepareSE(id, -1, -1);
        if (*handle != -1) {
            g_sndSystem->setPan(*handle, pan);
            g_sndSystem->startSE(*handle, 0, 0);
        }
    } else {
        g_sndSystem->setPan(*handle, pan);
    }
}

static inline s32 checkSeSeqEvent(float prev, float frame, float start, float end) {
    if (0.0f == end) {
        if (prev <= frame) {
            int hit = (prev < start && start <= frame);
            return (hit != 0) ? 1 : 0;
        } else {
            int hit = (prev < start || start <= frame);
            return (hit != 0) ? 1 : 0;
        }
    } else {
        if (prev <= frame) {
            bool hit = (prev < start && start <= frame) ||
                       (prev < end && end <= frame) ||
                       (start < prev && prev < end) ||
                       (start <= frame && frame <= end);
            s32 flag = 0;
            if (hit) {
                flag = 2;
            }
            return flag;
        } else {
            bool hit = (start < prev && prev < end) ||
                       (start <= frame && frame <= end);
            s32 flag = 0;
            if (hit) {
                flag = 2;
            }
            return flag;
        }
    }
}

void StSeUtil::SeSeq::playFrame(s32 seqIndex, float frame) {
    for (size_t i = 0; i < unk10; i++) {
        unkC[i].unk8 = 0;
    }
    if (unk1C != frame && seqIndex >= 0 && (size_t)seqIndex < unk8) {
        UnkStruct2* seq = &unk4[seqIndex];
        if (seq->unk8 != NULL) {
            size_t count = seq->unk4;
            UnkStruct* ev = seq->unk0;
            for (size_t i = 0; i < count; ev++, i++) {
                size_t mapped = seq->unk8[i];
                if (mapped != (size_t)-1) {
                    s32 flag = checkSeSeqEvent(unk1C, frame, ev->unk8, ev->unkC);
                    if (flag != 0) {
                        unkC[mapped].unk8 |= flag;
                        unkC[mapped].unkC = ev;
                    }
                }
            }
        }
    }
    UnkStruct3* slot = unkC;
    for (size_t i = 0; i < unk10; slot++, i++) {
        if (slot->unk4 != -1) {
            if (slot->unk8 == 0) {
                if (m_sndGenerator != NULL) {
                    m_sndGenerator->stopSE(slot->unk4, 20);
                    slot->unk4 = -1;
                } else {
                    if (slot->unk4 != -1) {
                        g_sndSystem->stopSE(slot->unk4, 20);
                        slot->unk4 = -1;
                    }
                }
            }
        } else if (slot->unk8 & 2) {
            if (m_sndGenerator != NULL) {
                slot->unk4 = m_sndGenerator->playSE(slot->id, -1, 0, -1);
            } else {
                playSeLoopHelper(slot->id, slot->unkC->unk4, &slot->unk4);
            }
        } else if (slot->unk8 & 1) {
            if (m_sndGenerator != NULL) {
                m_sndGenerator->playSE(slot->id, -1, 0, -1);
            } else {
                StSeUtil::playSe(slot->id, slot->unkC->unk4);
            }
        }
    }
    unk1C = frame;
}

// HYPOTHESIS: clears every UnkStruct3 slot, filling ids from the given array while it lasts
void StSeUtil::SeSeq::registId(SndID* ids, size_t n) {
    for (size_t i = 0; i < unk10; ids++, i++) {
        if (i < n) {
            unkC[i].id = *ids;
        } else {
            unkC[i].id = snd_se_invalid;
        }
        unkC[i].unk4 = -1;
        unkC[i].unk8 = 0;
        unkC[i].unkC = 0;
    }
    mapping();
}

// HYPOTHESIS: maps each registered UnkStruct id to the index of the matching UnkStruct3 slot (-1 if none)
void StSeUtil::SeSeq::mapping() {
    for (size_t i = 0; i < unk8; i++) {
        UnkStruct2* entry = &unk4[i];
        if (entry->unk8 != 0) {
            for (size_t j = 0; j < entry->unk4; j++) {
                u32 id = entry->unk0[j].id;
                entry->unk8[j] = -1;
                for (size_t k = 0; k < unk10; k++) {
                    if (id == (u32)unkC[k].id) {
                        entry->unk8[j] = k;
                        break;
                    }
                }
            }
        }
    }
}

// HYPOTHESIS: allocates the index map for slot unk1 and records the UnkStruct array
void StSeUtil::SeSeq::registSeq(int unk1, UnkStruct* ID, size_t unk2, Heaps::HeapType heapType) {
    if (unk1 >= 0 && unk1 < unk8) {
        UnkStruct2* entry = &unk4[unk1];
        entry->unk8 = new (heapType) size_t[unk2];
        if (entry->unk8 != 0) {
            entry->unk0 = ID;
            entry->unk4 = unk2;
        }
    }
    mapping();
}

// HYPOTHESIS: constructor clears both tables
StSeUtil::SeSeq::SeSeq(UnkStruct2* a2, size_t n2, UnkStruct3* a3, size_t n3) {
    unk4 = a2;
    unk8 = n2;
    unkC = a3;
    unk10 = n3;
    m_sndGenerator = 0;
    unk18 = -1;
    unk1C = -1.0f;
    for (size_t i = 0; i < n2; i++) {
        unk4[i].unk0 = 0;
        unk4[i].unk4 = 0;
        unk4[i].unk8 = 0;
    }
    for (size_t i = 0; i < unk10; i++) {
        unkC[i].id = snd_se_invalid;
        unkC[i].unk4 = -1;
        unkC[i].unk8 = 0;
        unkC[i].unkC = 0;
    }
}

// HYPOTHESIS: destructor frees the per-slot index maps
StSeUtil::SeSeq::~SeSeq() {
    for (size_t i = 0; i < unk8; i++) {
        UnkStruct2* entry = &unk4[i];
        if (entry->unk8 != 0) {
            delete[] entry->unk8;
            entry->unk8 = 0;
        }
    }
}

#include <nw4r/math/math_types.h>
// TODO: clean up, give variables real names
namespace jj_221A24 {
class soBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

extern "C" soBase* getClassInfo__11stClassInfoFQ26Stages11srStageKind(int);

extern "C" void fn_27_221A24(int arg) {
    soBase* p = getClassInfo__11stClassInfoFQ26Stages11srStageKind(arg);
    if (p == 0) {
        p = getClassInfo__11stClassInfoFQ26Stages11srStageKind(0x40);
    }
    p->v1();
}
}

// TODO: clean up, give variables real names
namespace jj_221D48 {

using namespace nw4r::math;

struct M {
    float m[12];
};

struct StageVTable {
    void* unused[0x98 / 4];
    void (*closeStageEntry)(void*);
};

struct Stage_base {
    char pad0[0x3c];
};

class Stage : public Stage_base {
public:
    virtual void processDefault();
    virtual void processBegin();
    virtual void processAnim();
    virtual void processUpdate();
    virtual void processPreMapCorrection();
    virtual void processMapCorrection();
    virtual void processFixPosition();
    virtual void processPreCollision();
    virtual void processCollision();
    virtual void processCatch();
    virtual void processHit();
    virtual void processCamera();
    virtual void processFixCamera();
    virtual void processEffect();
    virtual void processGameProc();
    virtual void processEnd();
    virtual void renderPre();
    virtual void renderOpa();
    virtual void renderXlu();
    virtual void processDebug();
    virtual void renderDebug();
    virtual void init();
    virtual ~Stage();
    virtual void createObj();
    virtual void createObjPokeTrainer();
    virtual void getPokeTrainerPointNum();
    virtual void getPokeTrainerPointData();
    virtual float getPokeTrainerPositionZ();
    virtual int getPokeTrainerDrawLayer();
    virtual bool isAdventureStage();
    virtual void getItemPac();
    virtual void getItemGenPac();
    virtual void getItemPacEnemyFigure();
    virtual void getEnemyPac();
    virtual void getAdvRadarData();
    virtual void initializeStage();
    virtual void closeStage();
    virtual void renderDebugPositions();
    virtual void loading();
    virtual void process();
    virtual void updateStagePositions();

    s32 m40;
    char pad44[0x5c];
    void* ma0;
    char padA4[0x54];
    char mf8[0xc];
    char m104[0x10];
};

struct RoData33D0 {
    float f0, f4, f8, fc, f10, f14, f18, f1c;
};

struct SndSystemView {
    char p0[0x294];
    M mtx;
    float fa, fb, fc;
    char p1[0xb90 - 0x2d0];
    u8 b90;
};

extern "C" {
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__13stAreaManagerFv(void*);
void clearAll__13stAreaManagerFv(void*);
void Clear__Q44nw4r2ut6detail12LinkListImplFv(void*);
void allStopSE__9sndSystemFib(void*, int, int);
float CosFIdx__Q24nw4r4mathFf(float);
float SinFIdx__Q24nw4r4mathFf(float);
void C_MTXLookAt(M*, VEC3*, VEC3*, VEC3*);
void* GetInstance__Q44nw4r3snd6detail9AxManagerFv(void);
void ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(void*, int, int);
void __dt__20stCollisionAttrParamFv(void*, int);
void exit__6gfTaskFv(void*);
void __dt__9gfArchiveFv(void*, int);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);
extern StageVTable lbl_27_data_4A1E8;
extern const RoData33D0 lbl_27_rodata_33D0;
extern void* lbl_27_bss_5780;
extern void* g_Stage;
extern char g_grCollisionList;
extern void* g_sndSystem;
}

extern "C" Stage* __dt__5StageFv(Stage* self, int destroyFlag) {
    const RoData33D0* rd = &lbl_27_rodata_33D0;
    if (self != 0) {
        *(StageVTable**)((char*)self + 0x3c) = &lbl_27_data_4A1E8;
        self->closeStage();
        if (self->ma0 != 0) {
            exit__6gfTaskFv(self->ma0);
            self->ma0 = 0;
        }
        if (lbl_27_bss_5780 == 0) {
            void* m = __nw__FUlQ25Heaps8HeapType(0x54, 2);
            if (m != 0) {
                m = __ct__13stAreaManagerFv(m);
            }
            lbl_27_bss_5780 = m;
        }
        clearAll__13stAreaManagerFv(lbl_27_bss_5780);
        g_Stage = 0;
        Clear__Q44nw4r2ut6detail12LinkListImplFv(&g_grCollisionList);
        self->m40 = 0;
        allStopSE__9sndSystemFib(g_sndSystem, 0, 0);
        VEC3 pos(rd->f8, rd->f8, rd->f8);
        VEC3 up(rd->f8, rd->f0, rd->f8);
        float s = -CosFIdx__Q24nw4r4mathFf(rd->f8);
        float x = SinFIdx__Q24nw4r4mathFf(rd->f8);
        VEC3 d(x, rd->f8, s);
        VEC3 t = pos + d;
        M mtx;
        C_MTXLookAt(&mtx, &pos, &up, &t);
        ((SndSystemView*)g_sndSystem)->mtx = mtx;
        ((SndSystemView*)g_sndSystem)->fa = rd->f14;
        ((SndSystemView*)g_sndSystem)->fb = rd->f18;
        ((SndSystemView*)g_sndSystem)->fc = rd->f1c;
        SndSystemView* snd = (SndSystemView*)g_sndSystem;
        ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(GetInstance__Q44nw4r3snd6detail9AxManagerFv(), 0, 0);
        snd->b90 = 0;
        __dt__9gfArchiveFv(self->m104, -1);
        __dt__20stCollisionAttrParamFv(self->mf8, -1);
        __dt__6gfTaskFv(self, 0);
        if (destroyFlag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_222B98 {
struct CameraParam {
    float value[16];
};

struct Stage {
    unsigned char pad[0x78];
    CameraParam* current;
    unsigned char initialized;
    unsigned char pad7d[3];
    CameraParam* allocated;
};

struct Controller {
    unsigned char pad[0x94];
    unsigned char unused : 2;
    unsigned char mode : 1;
    unsigned char rest : 5;
};

struct Mode {
    unsigned char pad[0xD];
    unsigned char flags;
};

struct Global {
    unsigned char pad[8];
    Mode* mode;
};

extern Global* g_GameGlobal;
extern Controller* g_cmAIController;

extern "C" void testStageInfoInit__5StageFPf(Stage*, float*);
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);

extern "C" void initCameraParam__5StageFv(Stage* self) {
    float params[32];
    testStageInfoInit__5StageFPf(self, params);

    CameraParam* camera =
        (CameraParam*)__nw__FUlQ25Heaps8HeapType(0x40, 15);

    if (camera) {
        camera->value[0] = params[16];
        camera->value[1] = params[17];
        camera->value[2] = params[18];
        camera->value[3] = params[19];
        camera->value[4] = params[22];
        camera->value[5] = params[23];
        camera->value[6] = params[20];
        camera->value[7] = params[21];
        camera->value[8] = params[24];
        camera->value[9] = params[25];
        camera->value[10] = params[26];
        camera->value[14] = params[27];
        camera->value[15] = params[28];
        camera->value[13] = params[29];
        camera->value[11] = params[30];
        camera->value[12] = params[31];

        self->initialized = 1;
        self->allocated = camera;
        self->current = camera;

        g_cmAIController->mode =
            ((g_GameGlobal->mode->flags >> 3) & 3) == 2;
    }
}
}

