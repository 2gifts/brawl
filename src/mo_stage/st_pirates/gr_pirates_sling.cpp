#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#include <ai/ai_mgr.h>
#include <ec/ec_mgr.h>
#include <gr/collision/gr_collision.h>
#include <gr/gr_calc_world_callback.h>
#include <gr/gr_pirates_sling.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <snd/snd_id.h>
#include <st_pirates/gr_pirates_util.h>
#include <yk/yk_no_hit_normal.h>

// The original is ONE translation unit (the whole of the sling, .text 0xA27C..0xB960): the functions share one rodata
// constant pool and one jump table, so the sling files are merged here.

grPiratesSling* grPiratesSling::create(int mdlIndex, const char* nodeName, const char* taskName) {
    grPiratesSling* ground = new (Heaps::StageInstance) grPiratesSling(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(nodeName);
    }
    return ground;
}

grPiratesSling::grPiratesSling(const char* taskName) : grPirates(taskName), m_sndGenerator() {
    m_state = 0;
    m_timer = 0.0f;
    m_mtxWork = NULL;
    m_stateWork = NULL;
    m_firstActivation = 1;
    m_motionId = 2;
    m_motionEndFrame = 0.0f;
    m_collisionJoint = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 8;
    m_yakumonoInitialized = 0;
    m_attackEnabled = 0;
    m_work = NULL;
    m_soundHandle = -1;
    unk188 = 0;
    m_dangerZoneId = -1;
}

grPiratesSling::~grPiratesSling() {
    if (m_work != NULL) {
        delete m_work;
    }
    m_work = NULL;
}

void grPiratesSling::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateJoint(deltaFrame);
        updateCollision(deltaFrame);
        updateActive(deltaFrame);
        updateSE(deltaFrame);
        updateAI(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// Makes the hit object once, as soon as the ground exists.
void grPiratesSling::updateYakumono(float deltaFrame) {
    if (m_yakumonoInitialized != 1) {
        setHit();
        if (m_yakumono != NULL) {
            m_yakumonoInitialized = 1;
        }
    }
}

// Finds the collision joint this object owns the first time it exists.
void grPiratesSling::updateJoint(float deltaFrame) {
    if (m_collisionJoint == NULL) {
        grCollision* collision = m_collision;
        if (collision != NULL) {
            u32 node;
            if (getNodeIndex(&node, 0, "A_SHIP_CATAPULT_COVER")) {
                u16 jointNum = collision->m_jointLen;
                for (u32 i = 0; i != jointNum; i++) {
                    grCollisionJoint* joint = collision->getJoint(i);
                    if (joint != NULL && joint->m_ground == this && joint->_0x4E == 0 && node == joint->m_nodeIndex) {
                        m_collisionJoint = joint;
                        joint->m_0x56_7 = true;
                        break;
                    }
                }
            }
        }
    }
}

void grPiratesSling::updateCollision(float deltaFrame) {
    grCollisionJoint* joint = m_collisionJoint;
    if (joint == NULL) {
        return;
    }

    switch (m_state) {
    case State_Active:
    case State_Lowering:
        joint->m_0x54_6 = joint->m_0x54_4 = joint->m_0x54_7 = false;
        break;
    default:
        joint->m_0x54_6 = joint->m_0x54_4 = true;
        break;
    }
}

struct PiratesSlingParams {
    float unk0;
    float firstWait;
    float waitMin;
    float waitMax;
    float activationProbability;
    float activeMin;
    float activeMax;
};


void grPiratesSling::updateActive(float deltaFrame) {
        PiratesSlingParams* params = static_cast<PiratesSlingParams*>(getStageData());
    if (params == NULL) {
        return;
    }
    m_timer -= deltaFrame;
    if (m_timer < 0.0f) {
        m_timer = 0.0f;
    }

    switch (m_state) {
    case State_Reset:
        setMotion(1, 0, true, &m_motionEndFrame);
        setMotionFrame(m_motionEndFrame, 0);
        setEnableCollisionStatus(false);
        if (m_collision != NULL) {
            m_collision->setEnable();
        }
        if (m_firstActivation == 1) {
            m_timer = params->firstWait;
            m_firstActivation = 0;
        } else {
            float random = randf();
            float span = params->waitMax - params->waitMin;
            m_timer = params->waitMin + span * random;
        }
        m_state = State_Wait;
        break;
    case State_Wait:
        if (0.0f != m_timer) {
            return;
        }
        switch (*m_stateWork) {
        case 5:
        case 6:
        case 8:
        case 9:
            m_state = State_Reset;
            return;
        }
        if (randf() < params->activationProbability) {
            setMotion(0, 0, true, &m_motionEndFrame);
            setEnableCollisionStatus(true);
            float random = randf();
            float span = params->activeMax - params->activeMin;
            m_timer = params->activeMin + span * random;
            unk188 = 0;
            m_state = State_Raising;
        } else {
            m_state = State_Reset;
        }
        break;
    case State_Raising:
        if (getMotionFrame(0) > 60.0f) {
            u32 handle = g_ecMgr->setEffect(ef_ptc_stg_pirates_syutugen);
            g_ecMgr->setParent(handle, m_sceneModels[0], "StgPirates00S", false);
            m_state = State_Active;
        }
        break;
    case State_Active:
        if (0.0f == m_timer) {
            setMotion(1, 0, true, &m_motionEndFrame);
            unk188 = 0;
            m_state = State_Lowering;
        }
        break;
    case State_Lowering:
        if (getMotionFrame(0) >= m_motionEndFrame) {
            if (m_attackEnabled == 1) {
                disableAttack(0);
                m_attackEnabled = 0;
            }
            m_state = State_Reset;
        } else if (getMotionFrame(0) <= 5.0f) {
            setAttack();
        } else if (m_attackEnabled == 1) {
            disableAttack(0);
            m_attackEnabled = 0;
        }
        break;
    }
}

// The sounds of the sling: they follow the matrix of the sling and start when the motion reaches a frame.
void grPiratesSling::updateSE(float deltaFrame) {
        switch (m_state) {
    case State_Reset:
    case State_Wait:
        break;
    default: {
        if (m_mtxWork == NULL) {
            return;
        }
        // MATCH-ONLY: coordinate temporaries preserve the order of the loads.
        float z = m_mtxWork->m[2][3];
        float y = m_mtxWork->m[1][3];
        float x = m_mtxWork->m[0][3];
        Vec3f pos(x, y, z);
        m_sndGenerator.setPos(&pos);
        switch (m_motionId) {
        case 0:
            switch (unk188) {
            case 0:
                m_sndGenerator.playSE(snd_se_stage_Pirates_16, 0, 0, -1);
                unk188++;
                break;
            case 1:
                if (getMotionFrame(0) < 38.0f) {
                    break;
                }
                m_soundHandle = m_sndGenerator.playSE(snd_se_stage_Pirates_17, 0, 0, -1);
                unk188++;
                break;
            case 2:
                if (getMotionFrame(0) < 70.0f) {
                    break;
                }
                if (m_soundHandle != -1) {
                    m_sndGenerator.stopSE(m_soundHandle, 0);
                }
                m_soundHandle = -1;
                unk188++;
                break;
            case 3:
                if (getMotionFrame(0) < 72.0f) {
                    break;
                }
                m_soundHandle = m_sndGenerator.playSE(snd_se_stage_Pirates_18, 0, 0, -1);
                unk188++;
                break;
            }
            break;
        case 1:
            switch (unk188) {
            case 0:
                m_sndGenerator.playSE(snd_se_stage_Pirates_20, 0, 0, -1);
                unk188++;
                break;
            case 1:
                if (getMotionFrame(0) < 100.0f) {
                    break;
                }
                m_soundHandle = m_sndGenerator.playSE(snd_se_stage_Pirates_17, 0, 0, -1);
                unk188++;
                break;
            case 2:
                if (getMotionFrame(0) < 266.0f) {
                    break;
                }
                if (m_soundHandle != -1) {
                    m_sndGenerator.stopSE(m_soundHandle, 0);
                }
                m_soundHandle = -1;
                m_sndGenerator.playSE(snd_se_stage_Pirates_19, 0, 0, -1);
                unk188++;
                break;
            case 3:
                if (getMotionFrame(0) < 280.0f) {
                    break;
                }
                m_soundHandle = m_sndGenerator.playSE(snd_se_stage_Pirates_16, 0, 0, -1);
                unk188++;
                break;
            }
            break;
        }
    }
    }
}

void grPiratesSling::updateAI(float deltaFrame) {
    switch (m_state) {
    case State_Active:
    case State_Raising:
        if (m_mtxWork != NULL) {
            // MATCH-ONLY: coordinate temporaries preserve MWCC register allocation.
            float z = m_mtxWork->m[2][3];
            float y = m_mtxWork->m[1][3];
            float x = m_mtxWork->m[0][3];
            Vec3f position(x, y, z);
            Vec2f corners[2];
            float left = position.m_x - 20.0f;
            float top = 20.0f + position.m_y;
            float bottom = position.m_y - 20.0f;
            float right = 20.0f + position.m_x;
            corners[0].m_x = left;
            corners[0].m_y = top;
            corners[1].m_x = right;
            corners[1].m_y = bottom;
            m_dangerZoneId = g_aiMgr->setDangerZone(&corners[0], &corners[1],
                                                 m_dangerZoneId, false, false);
        }
        break;
    default:
        if (m_dangerZoneId != -1) {
            g_aiMgr->delDangerZone(m_dangerZoneId);
            m_dangerZoneId = -1;
        }
        break;
    }
}

// The model follows the matrix the stage hands to the sling.
void grPiratesSling::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            if (m_mtxWork != NULL) {
                calcWorldCallBack->m_nodeCallbackDatas[0].m_matrix = *m_mtxWork;
            }
        }
    }
}

void grPiratesSling::setMotion(u32 motion, bool loop, bool force, float* endFrame) {
    PIRATES_SET_MOTION(m_motionId, 2, motion, loop, force, endFrame)
}

// The hit object of the sling: an attack module with one attack part and no hit module.
void grPiratesSling::setHit() {
    m_work = new (Heaps::StageInstance) grPiratesAttackWork;
    m_work->unk0 = 0;
    m_work->unk4 = 0;

    ykInitInfo info = {NULL, NULL, 0x10, NULL, NULL};
    info.m_ground = this;
    nw4r::g3d::ScnMdl* model = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_node = model;
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_work;

    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true> Config;
    ykNoHitNormal<Config>* yakumono = new (Heaps::StageInstance) ykNoHitNormal<Config>(&info);
    setYakumono(yakumono);
}

void grPiratesSling::setAttack() {
        if (m_attackEnabled == 1) {
        return;
    }

    soCollisionAttackData attack(1.0f);
    Vec3f offset(0.0f, 15.0f, 0.0f);

    setAttackGimmickDetails(&attack, 10.0f, 1.0f, 1.0f, 1.0f,
        0, &offset, 20, 15, 0, 150, m_nodeIndex,
        soCollision::CATEGORY_MASK_ALL, 7, false, 15,
        soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Medium,
        soCollisionAttackData::Sound_Attribute_None,
        false, false, false, true, false, false, 0, 60,
        false, false, false, soCollisionAttackData::Lr_Check_Forward,
        false, false, true, false, false, soCollisionAttackData::Region_None, false);
    m_yakumono->setAttack(0, 0, &attack);
    m_yakumono->setLr(-1.0f);
    m_attackEnabled = 1;
}

struct PiratesSlingLandingParams {
    u8 unk0[0x1C];
    float landingMin;
    float landingMax;
};

// A fighter landing on the raised sling shortens the time it stays up (to a random time that is not longer).
void grPiratesSling::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    PiratesSlingLandingParams* params = static_cast<PiratesSlingLandingParams*>(getStageData());
    if (params != NULL) {
        switch (m_state) {
        case State_Active:
            if (m_timer > params->landingMin) {
                float random = randf();
                float span = params->landingMax - params->landingMin;
                m_timer = params->landingMin + span * random;
            }
            break;
        }
    }
}
