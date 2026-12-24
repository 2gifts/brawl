// The ykAreaData members are cleared inline by the constructor (as in gr_gimmick_area_common.cpp).
#define YK_DATA_INLINE_CTOR
#define SO_GIMMICK_BARREL_EVENT_DEFAULT_CTORS // the shoot and set speed events are filled in after the construction
#define GR_GIMMICK_PATH_DATA_MDL_INDEX_U8 // createMotionPath reads the model index as unsigned
#define GR_GIMMICK_SIMPLE_EFFECT_DATA_U16 // startup reads the simple effect data as unsigned
#define NW4R_G3D_RESFILE_GETRESANMCHR_INT // startup calls the int-indexed GetResAnmChr
#include <gf/gf_model.h>
#include <gr/gr_gimmick_motion_path.h>
#include <math.h>
#include <so/collision/so_collision_attack_data.h>
#include <so/so_set.h>
#include <sora_adv_stage/gr_adventure_barrel_cannon.h>
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/st_adventure2.h>
#include <st/stage.h>

extern stAdventure2* lbl_40_bss_15C;

// BYTES: the "effect_locator" node name of the inline effect set-up, shared between the stage units by the linker (see
// gr_adventure_break_floor.cpp).
extern "C" const char lbl_40_data_4BF0[];

grAdventureBarrelCannon::grAdventureBarrelCannon(const char* taskName)
    : grYakumono(taskName), m_barrelMotionPath(NULL), unk160(0), unk16C(0), unk16D(0), unk16E(0), unk170(0.0f), unk1A4(2),
      unk1A8(0.0f), unk1AC(60), unk1B0(60) {
    for (int i = 0; i < 4; i++) {
        m_riders[i].m_isActive = 0;
        m_riders[i].m_state = 0;
        m_riders[i].m_sendID = -1;
        m_riders[i].m_frame = 0.0f;
    }
}

grAdventureBarrelCannon::~grAdventureBarrelCannon() { }

grAdventureBarrelCannon* grAdventureBarrelCannon::create(s16 mdlIndex, u8 kind, const char* taskName) {
    grAdventureBarrelCannon* ground = new (Heaps::StageInstance) grAdventureBarrelCannon(taskName);
    ground->setMdlIndex(mdlIndex);
    ground->unk164 = kind;
    return ground;
}

// gfTask::addChild, inline in this unit (as in gr_adventure_ringlift.cpp).
static inline void addChild(gfTask* parent, gfTask* child) {
    child->m_connectedTask = parent;
    if (parent->m_attachedTask == NULL) {
        parent->m_attachedTask = child;
        return;
    }
    gfTask* task = parent->m_attachedTask;
    while (task->m_nextTask != NULL) {
        task = task->m_nextTask;
    }
    task->m_nextTask = child;
}

void grAdventureBarrelCannon::createMotionPath() {
    if (unk164 == 0 || unk164 == 2) {
        return;
    }
    m_barrelMotionPath = grGimmickMotionPath::create(m_pathParam->m_motionPathData.m_mdlIndex, "path_locator", "grGimmickMotionPath");
    m_barrelMotionPath->setGimmickData(&m_pathParam->m_motionPathData);
    addChild(this, m_barrelMotionPath);
}

// The sound and effect slot set-ups that the melee gimmicks share (as in gr_adventure_break_floor.cpp).
static inline void setDefaultSoundEffect(grGimmick* gimmick, u32 index, int id, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    gimmick->m_soundEffects[index].m_id = id;
    gimmick->m_soundEffects[index].m_repeatFrame = 0;
    gimmick->m_soundEffects[index].m_nodeIndex = 0;
    gimmick->m_soundEffects[index].m_endFrame = 0;
    gimmick->m_soundEffects[index].m_offsetPos = offset;
}

static inline void setEffectInfo(grGimmick* gimmick, u32 index, grGimmick::SimpleEffectData* data, Vec2f offset, float scale) {
    if (data->m_id > 0) {
        gimmick->m_effects[index].m_id = data->m_id;
        gimmick->m_effects[index].m_repeatFrame = data->m_repeatFrame;
        if (data->m_nodeIndex == 0) {
            gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, lbl_40_data_4BF0);
        } else {
            gimmick->m_effects[index].m_nodeIndex = data->m_nodeIndex;
        }
        gimmick->m_effects[index].m_endFrame = data->m_endFrame;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = scale;
    }
}

void grAdventureBarrelCannon::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    static u32 visibleProductionIndex = 4;
    grYakumono::startup(data, unk1, layerType);
    unk150Data = static_cast<grAdventureBarrelCannonData*>(getGimmickData());
    unk168 = unk150Data->unk40[advGetDifficultyLevel()];
    unk16C = unk150Data->unkCB;
    if (unk164 == 0) {
        m_shootParam = static_cast<grAdventureBarrelCannonShootParam*>(getGimmickData());
        if (unk150Data->unkC8) {
            unk164 = 2;
        }
    }
    if (unk164 == 1) {
        m_pathParam = static_cast<grAdventureBarrelCannonPathParam*>(getGimmickData());
        if (unk150Data->unkC8) {
            unk164 = 3;
        }
        createMotionPath();
        m_barrelMotionPath->startup(data, 0, static_cast<gfSceneRoot::LayerType>(0));
    }
    unk150Data->unkCE = 8;
    unk150Data->m_motionPathData.m_motionRatio = unk150Data->unk7C[advGetDifficultyLevel()];
    grGimmickMotionPathInfo motionPathInfo = { NULL, NULL, false, true, NULL, NULL, NULL, NULL, NULL, NULL };
    motionPathInfo.m_archive = data;
    motionPathInfo.m_motionPathData = &unk150Data->m_motionPathData;
    createAttachMotionPath(&motionPathInfo, &unk150Data->unkDC, "path_locator");
    if (m_resFile.GetResAnmChr(0).IsValid()) {
        unk1AC = m_resFile.GetResAnmChr(0).ptr()->m_animLength;
    }
    if (m_resFile.GetResAnmChr(1).IsValid()) {
        unk1B0 = m_resFile.GetResAnmChr(1).ptr()->m_animLength;
    }
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    m_areaData.m_shapeType = soAreaInstance::Shape_Rectangle;
    m_areaData.m_group = 0x15;
    m_areaData.m_0x4 = 0;
    m_areaData.m_0x8 = 0;
    m_areaData.m_shapeFlag.m_mask = 0;
    m_areaData.m_nodeIndex = 0;
    m_areaData.m_offsetPos.m_x = unk150Data->m_areaOffsetPos.m_x;
    m_areaData.m_offsetPos.m_y = unk150Data->m_areaOffsetPos.m_y;
    m_areaData.m_range.m_x = unk150Data->m_areaRange.m_x;
    m_areaData.m_range.m_y = unk150Data->m_areaRange.m_y;
    grYakumono::setAreaGimmick(&m_areaData, &m_areaDataSet, &m_ykData, false);
    stTrigger* trigger;
    switch (unk164) {
    case 0:
        trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x1F), -1);
        break;
    case 1:
        trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x20), -1);
        break;
    case 2:
        trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x21), -1);
        break;
    case 3:
        trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x22), -1);
        break;
    }
    trigger->setObserveYakumono(m_yakumono);
    createEffectWork(1);
    SimpleEffectData simpleEffectData;
    createSimpleEffectData(&simpleEffectData, 0x1030001, "FighterPos");
    setEffectInfo(this, 0, &simpleEffectData, Vec2f(0.0f, 0.0f), 1.0f);
    createSoundWork(2, 1);
    setDefaultSoundEffect(this, 0, 0x225D);
    setDefaultSoundEffect(this, 1, 0x225E);
    createSimpleEffectData(&simpleEffectData, 0x1030006, "effect_locator");
    createEffectVisibleProductionForExcel(&simpleEffectData, &visibleProductionIndex, m_visibleProductions);
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    Vec3f pos(unk150Data->m_pos.m_x, unk150Data->m_pos.m_y, 0.0f);
    setPos(&pos);
    pos = Vec3f(0.0f, 0.0f, unk150Data->unk38);
    setRot(&pos);
    createIsValidTrigger(&unk150Data->unkE0);
    unk1B4 = (float)fabs(unk168 / 2.0f);
    if (unk1B4 < 0.01f) {
        unk1B4 = 0.01f;
    }
}

void grAdventureBarrelCannon::setInitializeFlag() {
    if (!g_stTriggerMng->getTriggerFlag(&unk150Data->unkE0, true)) {
        if (unk150Data->unkE0.m_isValid) {
            setValid(0);
        }
    } else {
        if (!unk150Data->unkE0.m_isValid) {
            setValid(0);
        }
    }
    if (g_stTriggerMng->getTriggerFlag(&unk150Data->unkDC, false) == true) {
        m_gimmickMotionPath->setFrame(m_gimmickMotionPath->m_frameCount);
        m_gimmickMotionPath->setFrameModelAnim();
    }
}

void grAdventureBarrelCannon::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    switch ((s8)unk1A4) {
    case 0:
        m_modelAnims[0]->m_anmObjChrRes->SetFrame(unk1A8);
        unk1A8 += deltaFrame;
        if (unk1A8 >= unk1AC) {
            unk1A4 = 2;
            unk1A8 = 0.0f;
        }
        break;
    case 1:
        m_modelAnims[0]->m_anmObjChrRes->SetFrame(unk1A8);
        unk1A8 += deltaFrame;
        if (unk1A8 >= unk1B0) {
            unk1A4 = 2;
            unk1A8 = 0.0f;
            m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        }
        break;
    case 2:
        break;
    }
    updateMove(deltaFrame);
    if (unk16E) {
        unk170 -= deltaFrame;
        if (unk170 <= 0.0f) {
            enableArea();
            unk16E = 0;
            unk170 = 0.0f;
        }
    }
    grGimmick::updateCallback(0);
}

void grAdventureBarrelCannon::updateMove(float deltaFrame) {
    if (unk16C) {
        Vec3f rot;
        rot = getRot();
        rot.m_z += unk168;
        setRot(&rot);
        if (unk150Data->unkCA == 0) {
            if ((float)fabs(rot.m_z - unk150Data->unk3C) < unk1B4 ||
                (float)fabs(rot.m_z - unk150Data->unk38) < unk1B4) {
                unk168 = -unk168;
            }
        }
        if (rot.m_z > 360.0f) {
            rot.m_z -= 360.0f;
            setRot(&rot);
        }
        if (rot.m_z < 0.0f) {
            rot.m_z += 360.0f;
            setRot(&rot);
        }
    }
}

// HYPOTHESIS: the names and the split of the inline steps below; the stack slots of processFixPosition show that its events
// are filled in by inlined functions.
static inline void getGimmickPos(grGimmick* gimmick, Vec3f* pos) {
    *pos = gimmick->getPos();
}

inline void grAdventureBarrelCannon::presentPosEvent(grAdventureBarrelCannonRider& rider) {
    soGimmickBarrelEventArgs_Pos args;
    Vec3f pos;
    getGimmickPos(this, &pos);
    args.m_pos = pos;
    m_yakumono->presentEventGimmick(&args, rider.m_sendID);
}

inline void grAdventureBarrelCannon::presentSetSpeedEvent(grAdventureBarrelCannonRider& rider) {
    soGimmickBarrelEventArgs_SetSpeed args;
    args.m_shootSpeed = m_shootParam->m_shootSpeed;
    args.m_shootTimerSpeed = m_shootParam->m_shootTimerSpeed;
    args.m_rot = getRot().m_z;
    args.m_shootAngleOffset = m_shootParam->m_shootAngleOffset;
    args.m_shootFallSpeed = m_shootParam->m_shootFallSpeed;
    m_yakumono->presentEventGimmick(&args, rider.m_sendID);
}

inline void grAdventureBarrelCannon::updatePath(grAdventureBarrelCannonRider& rider) {
    if (rider.m_frame >= m_barrelMotionPath->m_frameCount) {
        soGimmickBarrelEventArgs_EndPath args;
        m_yakumono->presentEventGimmick(&args, rider.m_sendID);
        rider.m_isActive = 0;
    } else {
        soGimmickBarrelEventArgs_SetPath args;
        m_barrelMotionPath->setFrame(rider.m_frame);
        m_barrelMotionPath->setFrameModelAnim();
        Vec3f pos;
        getGimmickPos(m_barrelMotionPath, &pos);
        args.m_pos = pos;
        m_yakumono->presentEventGimmick(&args, rider.m_sendID);
    }
    rider.m_frame += m_pathParam->m_pathSpeed;
}

void grAdventureBarrelCannon::processFixPosition() {
    float deltaFrame = g_stGameFrame.m_frameDelta;
    for (int i = 0; i < 4; i++) {
        if (!m_riders[i].m_isActive) {
            continue;
        }
        switch (m_riders[i].m_state) {
        case 0:
            break;
        case 1:
            if ((int)unk1A4 == 2) {
                m_riders[i].m_state = 2;
            }
            break;
        case 2:
            if ((float)fabs(getRot().m_z - unk150Data->unkBC) < unk1B4) {
                if (unk164 == 2 || unk164 == 3) {
                    m_riders[i].m_state = 3;
                    if ((int)unk1A4 == 2) {
                        grGimmick::changeNodeAnim(1, 0);
                        unk1A4 = 1;
                    }
                }
            }
            if (unk16D) {
                float y = unk150Data->m_cameraOffset.m_y;
                float x = unk150Data->m_cameraOffset.m_x;
                Vec2f offset(x, y);
                lbl_40_bss_15C->setCameraAdvCameraOffset(&offset);
            }
            presentPosEvent(m_riders[i]);
            break;
        case 3:
            if (m_riders[i].m_frame > unk150Data->unkB8) {
                presentShootEvent(i);
                if (unk16D) {
                    unk16D = 0;
                    lbl_40_bss_15C->stopCameraAdvCameraOffset();
                }
                if (unk164 == 0 || unk164 == 2) {
                    presentSetSpeedEvent(m_riders[i]);
                    m_riders[i].m_isActive = 0;
                } else {
                    m_riders[i].m_state = 4;
                    m_riders[i].m_frame = 0.0f;
                    updatePath(m_riders[i]);
                }
                unk16C = unk150Data->unkCB;
                startGimmickEffect(0);
                startGimmickSE(1);
            } else {
                m_riders[i].m_frame += deltaFrame;
            }
            break;
        case 4:
            updatePath(m_riders[i]);
            break;
        }
    }
}

void grAdventureBarrelCannon::eraseSendID(int sendID, int player) {
    for (int i = 0; i < 4; i++) {
        if (sendID == m_riders[i].m_sendID) {
            m_riders[i].m_isActive = 0;
        }
    }
    if (unk16D) {
        lbl_40_bss_15C->stopCameraAdvCameraOffset();
        unk16D = 0;
    }
    int active = 0;
    for (int i = 0; i < 4; i++) {
        if (m_riders[i].m_isActive == 1) {
            active = 1;
        }
    }
    if (!active) {
        if (m_modelAnims[0]->m_anmObjChrRes) {
            unk1A4 = 2;
            unk1A8 = 0.0f;
            m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        }
    }
}

void grAdventureBarrelCannon::onGimmickEvent(soGimmickEventArgs* eventInfo, int* taskId) {
    int kind = eventInfo->m_kind;
    int sendID = eventInfo->m_sendID;
    s8 player = getPlayerNumber(taskId);
    if (!isSubFighter(taskId) && player == 0) {
        unk16D = 1;
    }
    if (kind == 0x33) {
        eraseSendID(sendID, player);
        return;
    }
    if (kind <= 1 || kind >= 10) {
        return;
    }
    switch (kind) {
    case Gimmick::Barrel_Event_In: {
        Vec3f pos = getPos();
        unk16C = 1;
        int i;
        for (i = 0; i < 4; i++) {
            if (!m_riders[i].m_isActive) {
                break;
            }
        }
        m_riders[i].m_isActive = 1;
        m_riders[i].m_state = 1;
        m_riders[i].m_sendID = sendID;
        m_riders[i].m_frame = 0.0f;
        m_riders[i].m_player = player;
        if (unk16D) {
            lbl_40_bss_15C->setFighterPos(1, &pos);
            g_stTriggerMng->setTriggerFlag(&unk150Data->unkD8);
        }
        if (i == 1 && m_riders[0].m_state != 4) {
            m_riders[1].m_state = m_riders[0].m_state;
            m_riders[1].m_frame = m_riders[0].m_state;
        }
        if ((int)unk1A4 == 2) {
            grGimmick::changeNodeAnim(0, 0);
            unk1A4 = 0;
        }
        startGimmickSE(0);
        static_cast<soGimmickBarrelEventArgs*>(eventInfo)->m_breakHitstopFrame = unk150Data->unkCE;
        static_cast<soGimmickBarrelEventArgs*>(eventInfo)->m_pos = pos;
        break;
    }
    case Gimmick::Barrel_Event_Shoot_Trigger:
        unk16C = unk150Data->unkCB;
        for (int i = 0; i < 4; i++) {
            if (m_riders[i].m_isActive && m_riders[i].m_state != 4) {
                m_riders[i].m_state = 3;
            }
        }
        grGimmick::changeNodeAnim(1, 0);
        unk1A4 = 1;
        break;
    }
}

void grAdventureBarrelCannon::presentShootEvent(int index) {
    soGimmickBarrelEventArgs_Shoot args;
    Vec3f pos;
    getNodePosition(&pos, 0, unk160);
    args.m_pos = pos;
    args.m_rot = getRot().m_z;
    soCollisionAttackData attackData;
    setSoCollisionAttackData(&attackData, &unk150Data->m_attackData, NULL);
    attackData.m_noHitStop = 1;
    attackData.m_targetSituation |= 4;
    args.m_attackData = &attackData;
    int sendID = m_riders[index].m_sendID;
    m_yakumono->presentEventGimmick(&args, sendID);
    unk16E = 1;
    unk170 = 30.0f;
    disableArea();
}
