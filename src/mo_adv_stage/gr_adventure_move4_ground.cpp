#define ST_TRIGGER_IMPL // the stTriggerCB vtable carries the three update slots (sizes the unit .data)
#include <sora_adv_stage/gr_adventure_common.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_move4_ground.h>
#include <sora_adv_stage/st_act_trigger_motion_path_move4.h>
#include <gf/gf_model.h>
#include <gr/gr_visible_production_material_motion.h>

// HYPOTHESIS: the "effect_locator" node name the effect set-up shares (an unnamed sora_adv_stage .data string).
extern "C" const char lbl_40_data_4BF0[];

// HYPOTHESIS: the start indices into the two visible-production arrays for the sound and effect productions (the
// first objects of the unit's .data, as in grAdventureMotionGround).
// MATCH-ONLY: the zero-initialized ones live in .data in the original, which pools all four.
#pragma section ".data" ".data"
__declspec(section ".data") static u32 sSEProductionIndex0 = 0;
__declspec(section ".data") static u32 sSEProductionIndex1 = 0;
static u32 sEffectProductionIndex0 = 4;
static u32 sEffectProductionIndex1 = 4;

grAdventureMove4Ground* grAdventureMove4Ground::create(s16 mdlIndex, const char* taskName) {
    grAdventureMove4Ground* ground = new (Heaps::StageInstance) grAdventureMove4Ground(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureMove4Ground::~grAdventureMove4Ground() { }

// The same record copies as grAdventureMotionGround's (sora_melee), for the effect works of a motion path.
static inline void move4SetSoundEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data, Vec2f offset) {
    if (data->m_id > 0) {
        gimmick->m_soundEffects[index].m_id = data->m_id;
        gimmick->m_soundEffects[index].m_repeatFrame = data->m_repeatFrame;
        gimmick->m_soundEffects[index].m_nodeIndex = (u32)data->m_nodeIndex;
        gimmick->m_soundEffects[index].m_endFrame = data->m_endFrame;
        gimmick->m_soundEffects[index].m_generatorIndex = 0;
        gimmick->m_soundEffects[index].m_offsetPos = offset;
    }
}

static inline void move4SetEffectInfo(grGimmick* gimmick, u32 index, grAdventureMotionGroundSEData* data, Vec2f offset, float scale) {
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

// gfTask::addChild (sora_melee; our gfTask header lacks it).
static inline void move4AddChild(gfTask* parent, gfTask* child) {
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

void grAdventureMove4Ground::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grYakumono::startup(data, unk1, layerType);
    m_data = static_cast<grGimmickMove4GroundData*>(getGimmickData());
    m_data->m_motionSpeed = m_data->m_motionRatios[advGetDifficultyLevel()];
    if (m_modelAnims != NULL) {
        m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
    }
    makeCalcuCallback(1, Heaps::StageInstance);
    setCalcuCallbackRoot(3);
    m_motionPathFlags = 1;
    for (u8 i = 0; i < 4; i++) {
        if (m_data->m_pathMdlIndices[i] == 0xFF) {
            continue;
        }
        m_motionPaths[i] = grGimmickMotionPath::create(m_data->m_pathMdlIndices[i], "path_locator", "grGimmickMotionPath");
        if (m_motionPaths[i] != NULL) {
            m_motionPaths[i]->setGimmickData(m_data);
            move4AddChild(this, m_motionPaths[i]);
            m_motionPaths[i]->startup(data, 0, static_cast<gfSceneRoot::LayerType>(0));
            if (m_data->m_pathTriggers[i].m_triggerId != 0) {
                stTrigger* trigger = g_stTriggerMng->createTrigger(static_cast<Gimmick::AreaKind>(0x34), &m_data->m_pathTriggers[i]);
                // HYPOTHESIS: both edges get a start callback (the original builds two with the start vtable).
                stActTriggerMotionPathMove4Start* start = new (Heaps::StageInstance) stActTriggerMotionPathMove4Start(this, i);
                stActTriggerMotionPathMove4Start* stop = new (Heaps::StageInstance) stActTriggerMotionPathMove4Start(this, i);
                trigger->setValidEdgeCallback(start);
                trigger->setUnValidEdgeCallback(stop);
            } else {
                m_gimmickMotionPath->startMove();
            }
        }
        m_motionPaths[i]->createMotionPathSoundWork();
        move4SetSoundEffectInfo(m_motionPaths[i], 3, &m_data->m_moveSE[i * 2], Vec2f(0.0f, 0.0f));
        move4SetSoundEffectInfo(m_motionPaths[i], 4, &m_data->m_moveSE[i * 2 + 1], Vec2f(0.0f, 0.0f));
        move4SetSoundEffectInfo(m_motionPaths[i], 8, &m_data->m_endSE[i], Vec2f(0.0f, 0.0f));
        m_motionPaths[i]->createMotionPathEffectWork();
        move4SetEffectInfo(m_motionPaths[i], 3, &m_data->m_moveEffect[i], Vec2f(0.0f, 0.0f), 1.0f);
        move4SetEffectInfo(m_motionPaths[i], 8, &m_data->m_endEffect[i], Vec2f(0.0f, 0.0f), 1.0f);
        for (int j = 0; j < 3; j++) {
            move4SetSoundEffectInfo(m_motionPaths[i], j, &m_data->m_defaultSE[j], Vec2f(0.0f, 0.0f));
        }
        for (u32 j = 0; j < 3; j++) {
            move4SetEffectInfo(m_motionPaths[i], j, &m_data->m_defaultEffect[j], Vec2f(0.0f, 0.0f), 1.0f);
        }
    }
    m_gimmickMotionPath = m_motionPaths[0];
    createIsValidTrigger(&m_data->m_validTrigger);
    createSoundEffectVisibleProductionForExcel((u32)m_data->m_seProduction0, (u32)&sSEProductionIndex0, (u32)&m_visibleProductions[0]);
    createSoundEffectVisibleProductionForExcel((u32)m_data->m_seProduction1, (u32)&sSEProductionIndex1, (u32)&m_visibleProductions[10]);
    createEffectVisibleProductionForExcel(m_data->m_effectProduction0, &sEffectProductionIndex0, &m_visibleProductions[0]);
    createEffectVisibleProductionForExcel(m_data->m_effectProduction1, &sEffectProductionIndex1, &m_visibleProductions[10]);
    if (m_data->m_productionFlags & 1) {
        u32 animIndex = m_data->m_matAnimIndex;
        m_visibleProductions[9] = grVisibleProductionMaterialMotion::create(m_sceneModels[0], m_modelAnims[0], &animIndex);
        u32 animIndex2 = m_data->m_matAnimIndex;
        m_visibleProductions[19] = grVisibleProductionMaterialMotion::create(m_sceneModels[0], m_modelAnims[0], &animIndex2);
    }
    if (m_data->m_productionFlags & 2) {
        createFadeVisibleProduction(m_data->m_matAnimIndex);
    }
}

void grAdventureMove4Ground::setInitializeFlag() {
    if (g_stTriggerMng->getTriggerFlag(&m_data->m_validTrigger, true) == false) {
        if (m_data->m_validTrigger.m_isValid) {
            setValid(0);
        }
    } else if (!m_data->m_validTrigger.m_isValid) {
        setValid(0);
    }
    for (u8 i = 0; i < 4; i++) {
        if (g_stTriggerMng->getTriggerFlag(&m_data->m_pathTriggers[i], false) == true) {
            m_gimmickMotionPath = m_motionPaths[i];
            m_gimmickMotionPath->setFrame(m_gimmickMotionPath->m_frameCount);
            m_gimmickMotionPath->setFrameModelAnim();
        }
    }
}

void grAdventureMove4Ground::changePath(u8 index) {
    m_gimmickMotionPath = m_motionPaths[index];
    if (m_gimmickMotionPath->getFrame() == 0.0f) {
        m_gimmickMotionPath->startMove();
    } else {
        m_gimmickMotionPath->setFrameUpdate(m_data->m_motionSpeed);
    }
}

void grAdventureMove4Ground::stopPath(u8 index) {
    m_gimmickMotionPath = m_motionPaths[index];
    m_gimmickMotionPath->setFrameUpdate(0.0f);
}

void grAdventureMove4Ground::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    grGimmick::updateCallback(0);
}

void grAdventureMove4Ground::setVisibility(u32 unk1) {
    Ground::setVisibility(unk1);
}

void grAdventureMove4Ground::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    static u32 sOwnerFlags = 1;
    if (isCollisionStatusOwnerTask__6GroundFP12grCollStatusPi(this, collStatus, reinterpret_cast<int*>(&sOwnerFlags))) {
        s8 playerNo = getPlayerNumber(collStatus);
        if (playerNo == 0 && isFirstContact) {
            g_stTriggerMng->setTriggerFlag(&m_data->m_landTrigger);
        }
    }
}
