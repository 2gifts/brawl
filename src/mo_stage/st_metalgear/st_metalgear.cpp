#define MT_VEC3F_ADD_OPERAND_ORDER_REGS // BYTES: register order of the vector sums, see mt_vector.h
#define MT_VEC3F_SUB_FRESH_REGS // ... and of the differences

#include <cm/cm_camera_controller.h>
#include <ec/ec_mgr.h>
#include <ft/ft_manager.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_archive.h>
#include <gm/gm_global.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <snd/snd_system.h>
#include <st/st_class_info.h>
#include <st/st_melee.h>
#include <st/st_positions.h>
#include <string.h>
#include <types.h>

#include <st_metalgear/gr_metalgear.h>
#include <st_metalgear/nw4r_camera.h>
#include <st_metalgear/st_metalgear.h>


// MATCH-ONLY: the owner of a fighter as the stage calls it: its virtual part starts at +0xC, and the functions get the
// object pointer itself (the slots are those of ftOwner).
struct metalgearOwnerPrefix {
    u8 _pad[0xC];
};
class metalgearOwnerView : public metalgearOwnerPrefix {
public:
    virtual ~metalgearOwnerView();
    virtual bool isSubOwner();
    virtual void setDamage(float damage, bool unk);
    virtual float getDamage();
};

// MATCH-ONLY: two bytes of the result record of a player (HYPOTHESIS: the stage reads them at the offsets, the layout of
// gmPlayerResultInfo has no names for them)
struct stMetalgearResultView {
    u8 _pad0[0x2E];
    s8 unk2E;
    u8 _pad1[4];
    u8 unk33;
    u8 _pad2[0x2AC - 0x34];
};
static_assert(sizeof(stMetalgearResultView) == 0x2AC, "Class is wrong size!");

stClassInfoImpl<Stages::MetalGear, stMetalgear> stMetalgear::bss_loc_14;

stMetalgear* stMetalgear::create() {
    return new (Heaps::StageInstance) stMetalgear;
}

stMetalgear::stMetalgear() : stMelee("stMetalgear", Stages::MetalGear) {
    memset(m_posGimmick, 0, sizeof(m_posGimmick));
    m_posGimmick[2].m_x = 0.0f;
    m_posGimmick[2].m_y = 0.0f;
    m_posGimmick[2].m_z = 200.0f;
    m_posGimmick[3].m_x = 0.0f;
    m_posGimmick[3].m_y = 0.0f;
    m_posGimmick[3].m_z = 200.0f;
    memset(m_cameraRange, 0, sizeof(m_cameraRange));
    m_goFlag = 0;
    m_bgState = 6;
    m_snow = 9;
    m_metalgearPhase = 0;
    m_timerA = 0.0f;
    m_timerB = 0.0f;
    m_timerC = 0.0f;
    m_metalgearKind = 9;
    m_metalgearState = 6;
    m_wallPhase[0] = 0;
    m_wallPhase[1] = 0;
    m_wallTimer[0] = 0.0f;
    m_wallTimer[1] = 0.0f;
    m_wallState[0] = 6;
    m_wallState[1] = 6;
    m_wallState[2] = 6;
    m_wallState[3] = 6;
    m_wallRotZ[0] = 0.0f;
    m_wallRotZ[1] = 0.0f;
    m_collLeft.initialize();
    m_collLeft.m_vtxLen = 2;
    m_collRight.initialize();
    m_collRight.m_vtxLen = 2;
    m_searchState = 6;
    m_searchTarget = -1;
    m_exclamationState = 6;
    m_appearTask = NULL;
    m_appearStarted = 0;
    m_eventA = 0;
    m_eventB = 0;
}

stMetalgear::~stMetalgear() {
    m_collLeft.destroy();
    m_collRight.destroy();
    releaseArchive();
    if (m_appearTask != NULL) {
        m_appearTask->exit();
    }
}

bool stMetalgear::loading() {
    return true;
}

void stMetalgear::createObj() {
    testStageParamInit(m_fileData, 10);
    testStageDataInit(m_fileData, 0x14, 0xA0);
    selectSnow();
    createObjEtc(0);
    createObjEtc(1);
    createObjBg(2);
    createObjWall(3);
    createObjWall(4);
    createObjWall(5);
    createObjWall(6);
    createCollision(m_fileData, 2, NULL);
    createObjSearch(7);
    createObjExclamation(8);
    createObjAttack(9);
    createObjAttack(10);
    createObjSnow();
    createObjMetalgear();
    initCameraParam();
    void* posData = m_fileData->getData(Data_Type_Model, 100, 0xFFFE);
    if (posData != NULL) {
        nw4r::g3d::ResFile posFile(posData);
        createStagePositions(&posFile);
    } else {
        createStagePositions();
    }
    createWind2ndOnly();
    if (m_wind2ndTrigger != NULL) {
        switch (m_snow) {
        case 3:
            m_wind2ndTrigger->setAreaSleep(1);
            break;
        case 4:
            m_wind2ndData->m_speed = 0.22f;
            m_wind2ndData->m_vector = 290.0f;
            m_wind2ndData->m_60 = 80.0f;
            m_wind2ndData->m_64 = 0.6f;
            m_wind2ndData->m_72 = 0x19;
            m_wind2ndTrigger->setWindParam(m_wind2ndData, 0);
            m_wind2ndTrigger->setAreaSleep(0);
            break;
        case 5:
            m_wind2ndData->m_speed = 0.3f;
            m_wind2ndData->m_vector = 315.0f;
            m_wind2ndData->m_60 = 50.0f;
            m_wind2ndData->m_64 = 0.8f;
            m_wind2ndData->m_72 = 0x28;
            m_wind2ndTrigger->setWindParam(m_wind2ndData, 0);
            m_wind2ndTrigger->setAreaSleep(0);
            break;
        case 6:
            m_wind2ndData->m_speed = 0.6f;
            m_wind2ndData->m_vector = 340.0f;
            m_wind2ndData->m_60 = 16.0f;
            m_wind2ndData->m_64 = 1.1f;
            m_wind2ndData->m_72 = 0x5A;
            m_wind2ndTrigger->setWindParam(m_wind2ndData, 0);
            m_wind2ndTrigger->setAreaSleep(0);
            break;
        }
    }
    switch (m_snow) {
    case 3:
        registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 0, 0xFFFE)), 0);
        break;
    case 4:
        registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 0, 0xFFFE)), 1);
        break;
    case 5:
        registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 0, 0xFFFE)), 2);
        break;
    case 6:
        registScnAnim(static_cast<nw4r::g3d::ResFileData*>(m_fileData->getData(Data_Type_Scene, 0, 0xFFFE)), 3);
        break;
    }
    loadStageAttrParam(m_fileData, 0x1E);
    initPosPokeTrainer(1, 0);
    createObjPokeTrainer(m_fileData, 0x65, "PokeTrainer00", m_pokeTrainerPos, NULL);
    m_appearTask = IfSnakeSmashAppearTask::create(m_fileData);
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (melee != NULL && melee->m_meleeInitData.m_gameMode == 7) {
        if (melee->m_meleeInitData.m_event == 0x2D) {
            m_eventA = 1;
        }
        if (melee->m_meleeInitData.m_event == 0xAD) {
            m_eventB = 1;
        }
    }
}

void stMetalgear::createObjBg(int index) {
    grMetalgearMainBg* ground = grMetalgearMainBg::create(0, "StgMetalgear00_base", "grMetalgearMainBg");
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->setPosGimmickWork(m_posGimmick);
        ground->setStateWork(&m_bgState);
        ground->setStateWallWork(m_wallState);
    }
}

void stMetalgear::createObjEtc(int index) {
    grMetalgear* ground = NULL;
    switch (index) {
    case 0:
        switch (m_snow) {
        case 3:
            ground = grMetalgear::create(5, "StgMetalgear00_Aurora", "grMetalgearAurora");
            break;
        }
        break;
    case 1:
        switch (m_snow) {
        case 5:
            ground = grMetalgear::create(0x29, "StgMetalgear00_Snow2", "grMetalgearSnow02");
            break;
        case 6:
            ground = grMetalgear::create(0x2A, "StgMetalgear00_Snow3", "grMetalgearSnow03");
            break;
        }
        break;
    }
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
    }
}

void stMetalgear::createObjWall(int index) {
    grMetalgearWall* ground;
    u8* state;
    float* rotZ;
    u8 type;
    switch (index) {
    case 3:
        ground = grMetalgearWall::create(1, "StgMetalgear_L_TOP", "grMetalgearWallLeftUp");
        state = &m_wallState[0];
        rotZ = &m_wallRotZ[0];
        type = 0;
        break;
    case 5:
        ground = grMetalgearWall::create(3, "StgMetalgear_R_TOP", "grMetalgearWallRightUp");
        state = &m_wallState[2];
        rotZ = &m_wallRotZ[1];
        type = 2;
        break;
    case 4:
        ground = grMetalgearWall::create(2, "StgMetalgear_L_UNDER", "grMetalgearWallLeftDown");
        state = &m_wallState[1];
        rotZ = NULL;
        type = 1;
        break;
    case 6:
        ground = grMetalgearWall::create(4, "StgMetalgear_R_UNDER", "grMetalgearWallRightDown");
        state = &m_wallState[3];
        rotZ = NULL;
        type = 3;
        break;
    default:
        ground = NULL;
        break;
    }
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->setPosGimmickWork(m_posGimmick);
        ground->setRotZWork(rotZ);
        ground->setStateWork(state);
        ground->setType(type);
    }
}

void stMetalgear::createObjSearch(int index) {
    grMetalgearSearch* ground;
    switch (index) {
    case 7:
        ground = grMetalgearSearch::create(8, "StgMetalgearSLightTarget", "grMetalgearSearch");
        break;
    default:
        ground = NULL;
        break;
    }
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->setPosGimmickWork(m_posGimmick);
        ground->setStateWork(&m_searchState);
        ground->setStateExclamationWork(&m_exclamationState);
        ground->setTgtWork(&m_searchTarget);
    }
}

void stMetalgear::createObjExclamation(int index) {
    grMetalgearExclamation* ground;
    switch (index) {
    case 8:
        ground = grMetalgearExclamation::create(9, "StgMetalgearExclamation", "grMetalgearExclamation");
        break;
    default:
        ground = NULL;
        break;
    }
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->m_posWork = &m_posGimmick[10];
        ground->m_stateWork = &m_exclamationState;
    }
}

void stMetalgear::createObjAttack(int index) {
    grMetalgearAttack* ground;
    Vec3f* pos;
    float* rotZ;
    u8* state;
    u8 type;
    stCollisionWork* collision;
    switch (index) {
    case 9:
        ground = grMetalgearAttack::create(0x5A, "nodeIndex", "grMetalgearAttackLeft");
        pos = &m_posGimmick[11];
        rotZ = &m_wallRotZ[0];
        state = &m_wallState[0];
        collision = &m_collLeft;
        type = 7;
        break;
    case 10:
        ground = grMetalgearAttack::create(0x5A, "nodeIndex", "grMetalgearAttackRight");
        pos = &m_posGimmick[12];
        rotZ = &m_wallRotZ[1];
        state = &m_wallState[2];
        collision = &m_collRight;
        type = 8;
        break;
    default:
        ground = NULL;
        break;
    }
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->setPosWork(pos);
        ground->setPosLimitWork(m_cameraRange);
        ground->setRotWork(rotZ);
        ground->setStateWork(state);
        ground->setType(type);
        createCollisionSelf(collision, ground, "nodeIndex", "nodeIndex", 0x8400);
        ground->disableCalcCollision();
    }
}

// The metalgear (kind by the sub kind of the match settings) comes with a chance of the stage data.
void stMetalgear::createObjMetalgear() {
    gmGlobalModeMelee* melee;
    stMetalgearData* data = static_cast<stMetalgearData*>(m_stageData);
    if (data != NULL) {
        melee = g_GameGlobal->m_modeMelee;
        if (melee != NULL) {
            if (!(randf() > data->unk38)) {
                int index;
                switch (melee->m_meleeInitData.m_subStageKind) {
                case 0:
                    index = 0xD;
                    break;
                case 1:
                    index = 0xE;
                    break;
                case 2:
                    index = 0xF;
                    break;
                default:
                    return;
                }
                createObjMetalgear1(index);
            }
        }
    }
}

void stMetalgear::createObjMetalgear1(int index) {
    grMetalgearMetalgear* ground;
    grMetalgearMetalgear* ground2;
    switch (index) {
    case 0xD:
        ground = grMetalgearGekko::create(0x14, "StgMetalgearGekko_TopN", "grMetalgearGekko_0");
        ground2 = grMetalgearGekko::create(0x14, "StgMetalgearGekko_TopN", "grMetalgearGekko_1");
        m_metalgearKind = 0;
        break;
    case 0xE:
        ground = grMetalgearRay::create(0x14, "StgMetalgearRay_TopN", "grMetalgearRay");
        ground2 = NULL;
        m_metalgearKind = 1;
        break;
    case 0xF:
        ground = grMetalgearRex::create(0x14, "StgMetalgearRex_TopN", "grMetalgearRex");
        ground2 = NULL;
        m_metalgearKind = 2;
        break;
    default:
        ground = NULL;
        ground2 = NULL;
        break;
    }
    if (ground != NULL || ground2 != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
        ground->setPosWork(m_posGimmick);
        ground->setStateWork(&m_metalgearState);
        ground->setType(m_metalgearKind);
        ground->setNumber(0);
        if (ground2 != NULL) {
            addGround(ground2);
            ground2->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
            ground2->setStageData(m_stageData);
            ground2->setPosWork(m_posGimmick);
            ground2->setStateWork(&m_metalgearState);
            ground2->setType(m_metalgearKind);
            ground2->setNumber(1);
        }
    }
}

void stMetalgear::createObjSnow() {
    g_ecMgr->pushsetCurrentGroup(0x2000000);
    switch (m_snow) {
    case 4:
        g_ecMgr->setEffect(ef_ptc_stg_metalgear_snow_1);
        break;
    case 5:
        createObjSnow1(0xB);
        g_ecMgr->setEffect(ef_ptc_stg_metalgear_snow_2);
        g_sndSystem->playSE(snd_se_stage_Metalgear_blizzard_01, 0, 0, 0, -1);
        break;
    case 6:
        createObjSnow1(0xC);
        g_ecMgr->setEffect(ef_ptc_stg_metalgear_snow_3);
        g_sndSystem->playSE(snd_se_stage_Metalgear_blizzard_02, 0, 0, 0, -1);
        break;
    }
    g_ecMgr->popCurrentGroup();
}

void stMetalgear::createObjSnow1(int index) {
    grMetalgear* ground;
    switch (index) {
    case 0xB:
        ground = grMetalgear::create(0x1F, "gr2_EffSnow2", "grMetalgearEffSnow02");
        break;
    case 0xC:
        ground = grMetalgear::create(0x20, "gr2_EffSnow3", "grMetalgearEffSnow03");
        break;
    default:
        ground = NULL;
        break;
    }
    if (ground != NULL) {
        addGround(ground);
        ground->startup(m_fileData, 0, gfSceneRoot::Layer_Ground);
        ground->setStageData(m_stageData);
    }
}

void stMetalgear::update(float deltaFrame) {
    updateLimit();
    updateMetalgear(deltaFrame);
    updateWallLeft(deltaFrame);
    updateWallRight(deltaFrame);
    updateSearch(deltaFrame);
}

// HYPOTHESIS: an inline setter of a position (the original reads both values before it stores them).
static inline void metalgearSetPos(Vec3f& pos, float x, float y, float z) {
    pos.m_x = x;
    pos.m_y = y;
    pos.m_z = z;
}

void stMetalgear::updateLimit() {
    CameraController* camera = CameraController::getInstance();
    metalgearSetPos(m_cameraRange[0], camera->unk158, camera->unk160, 0.0f);
    metalgearSetPos(m_cameraRange[1], camera->unk15C, camera->unk164, 0.0f);
}

// The metalgear is chosen once: a time that it waits to come (and one that it stays), then it leaves when the fighters
// are far enough.
void stMetalgear::updateMetalgear(float deltaFrame) {
    if (m_metalgearKind != 9 && g_GameGlobal->m_modeMelee != NULL) {
        stMetalgearData* data = static_cast<stMetalgearData*>(m_stageData);
        if (data != NULL) {
            m_timerA = m_timerA - deltaFrame;
            if (m_timerA < 0.0f) {
                m_timerA = 0.0f;
            }
            switch (m_metalgearPhase) {
            case 0:
                m_timerC = data->unk3C + (data->unk40 - data->unk3C) * randf();
                m_timerB = data->unk44 + (data->unk48 - data->unk44) * randf();
                m_metalgearPhase = 1;
                break;
            case 1:
                if (m_goFlag != 0 && m_timerA == 0.0f) {
                    if (isMetalgear() == 1) {
                        m_metalgearState = 4;
                        m_bgState = 0;
                        m_metalgearPhase = 5;
                    }
                    m_timerA = 60.0f;
                }
                break;
            case 5:
                break;
            }
        }
    }
}

// The wall on the left breaks (phase 3 - 4) and rises again after a while (phase 1 - 2); the position data of the stage
// follow (the other wall decides which one).
void stMetalgear::updateWallLeft(float deltaFrame) {
    stMetalgearData* data = static_cast<stMetalgearData*>(m_stageData);
    if (data != NULL) {
        m_wallTimer[0] = m_wallTimer[0] - deltaFrame;
        if (m_wallTimer[0] < 0.0f) {
            m_wallTimer[0] = 0.0f;
        }
        switch (m_wallPhase[0]) {
        case 0:
            m_wallPhase[0] = 1;
        case 1:
            if (m_wallState[1] == 0) {
                if (m_wallState[0] != 0) {
                    m_wallState[0] = 1;
                    m_wallState[1] = 1;
                }
                m_wallTimer[0] = data->towerRespawnFrames - data->unk34;
                int id;
                switch (m_wallPhase[1]) {
                case 1:
                    id = 0x6E;
                    break;
                default:
                    id = 0x6F;
                    break;
                }
                void* posData = m_fileData->getData(Data_Type_Model, id, 0xFFFE);
                if (posData != NULL) {
                    nw4r::g3d::ResFile posFile(posData);
                    m_stagePositions->loadPositionData(&posFile);
                }
                updateStagePositions();
                m_wallPhase[0] = 2;
            }
            break;
        case 2:
            if (m_wallTimer[0] == 0.0f) {
                m_wallState[0] = 2;
                m_wallState[1] = 2;
                m_wallTimer[0] = data->unk34;
                m_wallPhase[0] = 3;
            }
            break;
        case 3:
            if (m_wallTimer[0] == 0.0f) {
                m_wallState[0] = 3;
                m_wallState[1] = 3;
                g_ecMgr->setEffect(ef_ptc_stg_metalgear_tower_revival_l);
                int id;
                switch (m_wallPhase[1]) {
                case 1:
                    id = 100;
                    break;
                default:
                    id = 0x70;
                    break;
                }
                void* posData = m_fileData->getData(Data_Type_Model, id, 0xFFFE);
                if (posData != NULL) {
                    nw4r::g3d::ResFile posFile(posData);
                    m_stagePositions->loadPositionData(&posFile);
                }
                updateStagePositions();
                m_wallPhase[0] = 4;
            }
            break;
        case 4:
            if (m_wallState[0] == 6 && m_wallState[1] == 6) {
                g_sndSystem->playSE(snd_se_stage_Metalgear_wall_build, 0, 0, 0, -1);
                m_wallPhase[0] = 0;
            }
            break;
        }
    }
}

void stMetalgear::updateWallRight(float deltaFrame) {
    stMetalgearData* data = static_cast<stMetalgearData*>(m_stageData);
    if (data != NULL) {
        m_wallTimer[1] = m_wallTimer[1] - deltaFrame;
        if (m_wallTimer[1] < 0.0f) {
            m_wallTimer[1] = 0.0f;
        }
        switch (m_wallPhase[1]) {
        case 0:
            m_wallPhase[1] = 1;
            break;
        case 1:
            if (m_wallState[3] == 0) {
                if (m_wallState[2] != 0) {
                    m_wallState[2] = 1;
                    m_wallState[3] = 1;
                }
                m_wallTimer[1] = data->towerRespawnFrames - data->unk34;
                int id;
                switch (m_wallPhase[0]) {
                case 1:
                    id = 0x70;
                    break;
                default:
                    id = 0x6F;
                    break;
                }
                void* posData = m_fileData->getData(Data_Type_Model, id, 0xFFFE);
                if (posData != NULL) {
                    nw4r::g3d::ResFile posFile(posData);
                    m_stagePositions->loadPositionData(&posFile);
                }
                updateStagePositions();
                m_wallPhase[1] = 2;
            }
            break;
        case 2:
            if (m_wallTimer[1] == 0.0f) {
                m_wallState[2] = 2;
                m_wallState[3] = 2;
                m_wallTimer[1] = data->unk34;
                m_wallPhase[1] = 3;
            }
            break;
        case 3:
            if (m_wallTimer[1] == 0.0f) {
                m_wallState[2] = 3;
                m_wallState[3] = 3;
                g_ecMgr->setEffect(ef_ptc_stg_metalgear_tower_revival_r);
                int id;
                switch (m_wallPhase[0]) {
                case 1:
                    id = 100;
                    break;
                default:
                    id = 0x6E;
                    break;
                }
                void* posData = m_fileData->getData(Data_Type_Model, id, 0xFFFE);
                if (posData != NULL) {
                    nw4r::g3d::ResFile posFile(posData);
                    m_stagePositions->loadPositionData(&posFile);
                }
                updateStagePositions();
                m_wallPhase[1] = 4;
            }
            break;
        case 4:
            if (m_wallState[2] == 6 && m_wallState[3] == 6) {
                g_sndSystem->playSE(snd_se_stage_Metalgear_wall_build, 0, 0, 0, -1);
                m_wallPhase[1] = 0;
            }
            break;
        }
    }
}

// The search light (the third place) moves toward its target place, not faster than the stage data allows.
void stMetalgear::updateSearch(float deltaFrame) {
    stMetalgearData* data = static_cast<stMetalgearData*>(m_stageData);
    if (data != NULL) {
        float speed;
        switch (m_searchState) {
        case 4:
            speed = data->unk88;
            break;
        default:
            speed = data->unk84;
            break;
        }
        Vec3f diff;
        bool near = false;
        diff = m_posGimmick[3] - m_posGimmick[2];
        if (metalgearIsNearZero(diff.m_x) && metalgearIsNearZero(diff.m_y) && metalgearIsNearZero(diff.m_z)) {
            near = true;
        }
        if (near != true) {
            float length = metalgearLength(diff);
            diff.normalize();
            if (length > speed) {
                diff.m_x = diff.m_x * speed;
                diff.m_y = diff.m_y * speed;
                diff.m_z = diff.m_z * speed;
            } else {
                diff.m_x = diff.m_x * length;
                diff.m_y = diff.m_y * length;
                diff.m_z = diff.m_z * length;
            }
            m_posGimmick[2] = m_posGimmick[2] + diff;
        }
    }
}

// The camera that lights the stage looks at the search light.
void stMetalgear::renderOpa() {
    gfTask::renderOpa();
    // TODO: clean up: the scene root's nw4r::g3d::ScnRoot (+0x40) is not named in gfSceneRoot yet.
    nw4r::g3d::ScnRoot* scnRoot;
    if (g_gfSceneRoot != NULL && (scnRoot = *reinterpret_cast<nw4r::g3d::ScnRoot**>(reinterpret_cast<u8*>(g_gfSceneRoot) + 0x40)) != NULL) {
        nw4r::g3d::Camera::PostureInfo info;
        info.tp = nw4r::g3d::Camera::POSTURE_AIM;
        Vec3f target(m_posGimmick[2].m_x, m_posGimmick[2].m_y, m_posGimmick[2].m_z);

        info.cameraTarget.x = target.m_x;
        info.cameraTarget.y = target.m_y;
        info.cameraTarget.z = target.m_z;
        info.cameraTwist = 0.0f;
        nw4r::g3d::Camera camera = scnRoot->GetCamera(1);
        camera.SetPosture(info);
    }

}

// The metalgear comes when it is time (in a match by time) or when the one that is behind the others has taken enough
// damage (in a stock match): the kind of player that is looked for depends on how many fighters are in the match.
// MATCH-ONLY: the owner is the virtual function at 0x2EC of the fighter
struct metalgearFighterView {
    u8 pad[0x3C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual metalgearOwnerView* getOwnerView();
};

bool stMetalgear::isMetalgear() {
    if (m_stageData == NULL) {
        return false;
    }
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (melee == NULL) {
        return false;
    }
    switch (melee->m_meleeInitData.m_gameRule) {
    case 1: {
        gmResultInfo* resultInfo = g_GameGlobal->m_resultInfo;
        if (resultInfo == NULL) {
            return false;
        }
        u8 playerNo[4];
        u8 unk33[4];
        u16 damage[4];
        memset(playerNo, 0, 4);
        memset(unk33, 0, 4);
        memset(damage, 0, 8);
        u8 i;
        u8 count = 0;
        u8 valid = 0;
        for (i = 0; i < 4; i++) {
            int entryId = g_ftManager->getEntryId(i);
            if (g_ftManager->isValidEntryId(entryId)) {
                stMetalgearResultView* info =
                    &reinterpret_cast<stMetalgearResultView*>(resultInfo)[melee->m_playersInitData[i].m_playerNo];
                Fighter* fighter = g_ftManager->getFighter(entryId, -1);
                if (fighter != NULL && info->unk2E == 1) {
                    playerNo[count] = i;
                    unk33[count] = info->unk33;
                    float dmg = reinterpret_cast<metalgearFighterView*>(fighter)->getOwnerView()->getDamage();
                    damage[count] = (int)dmg;
                    count++;
                }
                valid++;
            }
        }
        if (count == 0) {
            return false;
        }
        u8 j;
        u8 wanted;
        switch (valid) {
        case 1:
            wanted = 0;
            break;
        case 2:
            wanted = 1;
            break;
        case 3:
            wanted = 1;
            break;
        case 4:
            wanted = 2;
            break;
        default:
            return false;
        }
        for (j = 0; j != count; j++) {
            if (unk33[j] == wanted) {
                if ((float)damage[j] > m_timerC) {
                    return true;
                }
            }
        }
        return false;
    }
    // MATCH-ONLY: the empty case gives the original's compare tree.
    case 0:
        break;
    case 2:
        break;
    }
    if (getFrameRuleTime() == 0.0f) {
        return false;
    }
    return !(getFrameRuleTime() > m_timerB);
}

void stMetalgear::selectSnow() {
    stMetalgearData* data = static_cast<stMetalgearData*>(m_stageData);
    m_snow = 3;
    if (data != NULL) {
        float total = data->unk0C + (data->unk08 + (data->unk00 + data->unk04));
        float chance3 = data->unk0C / total;
        float chance2 = data->unk08 / total;
        float chance1 = data->unk04 / total;
        float r = randf();
        if (r < chance3) {
            m_snow = 3;
        } else if (r < chance3 + chance2) {
            m_snow = 4;
        } else if (r < chance1 + (chance3 + chance2)) {
            m_snow = 5;
        } else {
            m_snow = 6;
        }
    }
}

void stMetalgear::notifyEventInfoGo() {
    m_goFlag = 1;
}

static inline u32 randIndex(int count) {
    u32 last = count - 1;
    u32 a = randi(count);
    if (a >= last) {
        a = last;
    }
    return a;
}

bool stMetalgear::startAppear() {
    // The id of the title that is shown in the intro for the fighter of this kind (0x29 = none).
    static int appearIdTable[50] = { 0, 14, 15, 16, 33, 17, 18, 1, 27, 2, 19, 3, 4, 28, 5, 29, 30, 30, 30, 31, 20, 39, 21, 6, 32,
                                     22, 34, 35, 23, 7, 7, 7, 7, 7, 7, 8, 36, 9, 24, 10, 37, 12, 11, 25, 4, 6, 41, 41, 41, 41 };
    bool foundSnake = false;
    int count = 0;
    int ids[4];
    int entryCount = g_ftManager->getEntryCount();
    if (entryCount >= 4) {
        entryCount = 4;
    }
    ids[0] = 0x29;
    ids[1] = 0x29;
    ids[2] = 0x29;
    ids[3] = 0x29;
    for (int i = 0; i < entryCount; i++) {
        ftManager* manager = g_ftManager;
        int kind = manager->getResultFighterGmKind(manager->getEntryIdFromIndex(i));
        if (foundSnake == false && kind == 0x2A) {
            foundSnake = true;
        } else {
            count++;
            ids[count - 1] = appearIdTable[kind];
        }
    }
    if (!foundSnake) {
        return false;
    }
    if (count == 0) {
        return false;
    }
    for (int n = 0; n < 0x20; n++) {
        u32 a = randIndex(count);
        u32 b = randIndex(count);
        int tmp = ids[a];
        ids[a] = ids[b];
        ids[b] = tmp;
    }
    if (ids[0] == 0x29) {
        return false;
    }
    if (m_appearTask != NULL) {
        m_appearTask->start(ids[0]);
    }
    m_appearStarted = 1;
    return true;
}

void stMetalgear::endAppear() {
    if (isAppear() && m_appearTask != NULL) {
        m_appearTask->dead();
    }
}

bool stMetalgear::isStartAppearTimming() {
    return m_appearStarted == false;
}

bool stMetalgear::isEventEnd(int param1, int* eventState, int* eventDecision) {
    if (m_eventA == 0 && m_eventB == 0) {
        return false;
    }
    if (m_searchTarget == 0 || (m_eventB != 0 && m_searchTarget == 1)) {
        *eventState = 6;
        *eventDecision = 3;
        return true;
    }
    return false;
}

bool stMetalgear::isAppear() {
    return m_appearTask->isPlaying();
}

void stMetalgear::forceStopAppear() {
    if (m_appearTask != NULL) {
        m_appearTask->stop(1);
    }
}

GXColor stMetalgear::getFinalTechniqColor() {
    u32 packed = 0x1400047D;
    return *reinterpret_cast<GXColor*>(&packed);
}
