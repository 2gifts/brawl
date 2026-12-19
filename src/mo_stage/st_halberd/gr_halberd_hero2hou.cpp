#define MT_VEC3F_SUB_FRESH_REGS // BYTES: updateRot subtracts its angles with the fresh-register form
#define MT_VEC3F_ADD_FRESH_REGS // BYTES: ... and adds the clamped step back with fresh registers,
#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST // ... both left halves declared first
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <nw4r/math/math_triangular.h>

#include <st_halberd/gr_halberd.h>
#include <st_halberd/gr_halberd_anim.h>

static inline void grHalberdGetShotTarget(Vec3f& shotPos, Vec3f& targetPos, const Vec3f* tgt, const Matrix* shot) {
    shotPos.set(shot->m[0][3], shot->m[1][3], shot->m[2][3]);
    targetPos.m_x = tgt->m_x;
    targetPos.m_y = tgt->m_y;
    targetPos.m_z = tgt->m_z;
}

grHalberdHero2Hou* grHalberdHero2Hou::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grHalberdHero2Hou* ground = new (Heaps::StageInstance) grHalberdHero2Hou(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grHalberdHero2Hou::grHalberdHero2Hou(const char* taskName) : grHalberd(taskName) {
    m_mtxWork = NULL;
    m_mtxGimmickWork = NULL;
    m_posTgtWork = NULL;
    m_unk16c.m_x = 0.0f;
    m_unk16c.m_y = 0.0f;
    m_unk16c.m_z = 0.0f;
    m_rotStart.m_x = 0.0f;
    m_rotStart.m_y = 0.0f;
    m_rotStart.m_z = 0.0f;
    m_rotGoal.m_x = 0.0f;
    m_rotGoal.m_y = 0.0f;
    m_rotGoal.m_z = 0.0f;
    m_rot.m_x = 0.0f;
    m_rot.m_y = 0.0f;
    m_rot.m_z = 0.0f;
    m_motion = 4;
    m_lastFrame = 0.0f;
    m_motionTimer = 0.0f;
    m_soundPhase = 0;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 8;
}

grHalberdHero2Hou::~grHalberdHero2Hou() {
}

void grHalberdHero2Hou::processAnim() {
    Ground::processAnim();
    if (m_mtxGimmickWork != NULL) {
        getNodeMatrix(&m_mtxGimmickWork[9], 0, "hero2ShotPosition");
    }
}

void grHalberdHero2Hou::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateMotion(deltaFrame);
        updateRot(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

static inline double grHalberdFabsDouble(double x) {
    return __fabs(x);
}
static inline float grHalberdFabs(float x) {
    return grHalberdFabsDouble(x);
}
static inline bool grHalberdIsZero(float x) {
    bool zero = false;
    if (grHalberdFabs(x) < 1e-5f) {
        zero = true;
    }
    return zero;
}
static inline bool grHalberdIsZero(const Vec3f& v) {
    bool zero = false;
    if (grHalberdIsZero(v.m_x) && grHalberdIsZero(v.m_y) && grHalberdIsZero(v.m_z)) {
        zero = true;
    }
    return zero;
}

static inline float grHalberdLength(const Vec3f& v) {
    float lengthSq = v.m_x * v.m_x + v.m_y * v.m_y + v.m_z * v.m_z;
    if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSq * rsqrtf(lengthSq);
}

// The rear gun: it opens (2), pops up (5), turns towards the target (6), fires (8) and closes again.
void grHalberdHero2Hou::updateMotion(float deltaFrame) {
    if (m_stateWork != NULL) {
        stHalberdData* data = static_cast<stHalberdData*>(getStageData());
        if (data != NULL) {
            m_timer -= deltaFrame;
            if (m_timer < 0.0f) {
                m_timer = 0.0f;
            }
            switch (m_state) {
            case 0:
                setMotion(2, 0, 1, NULL);
                m_state = 2;
                m_timer = 90.0f;
                // fall through
            case 2:
                if (*m_stateWork == 7) {
                    setMotion(0, 1, 1, &m_motionTimer);
                    m_lastFrame = 0.0f;
                    m_snd.playSE(snd_se_stage_Halberd_Hero_Up_01, 0, 0, -1);
                    m_soundPhase = 1;
                    *m_stateWork = 0xC;
                    m_state = 5;
                    m_timer = m_motionTimer * 2.0f;
                } else {
                    float rate = 1.0f - m_timer / 90.0f;
                    if (rate < 0.0f) {
                        rate = 0.0f;
                    }
                    if (rate > 1.0f) {
                        rate = 1.0f;
                    }
                    float sine = nw4r::math::SinIdx((u16)(int)(rate * 16384.0f));
                    Vec3f diff(0.0f, 0.0f, 0.0f);
                    diff = diff - m_rotStart;
                    m_rotGoal.m_z = 0.0f;
                    m_rotGoal.m_x = m_rotStart.m_x + diff.m_x * sine;
                    m_rotGoal.m_y = m_rotStart.m_y + diff.m_y * sine;
                }
                break;
            case 5: {
                switch (m_soundPhase) {
                case 0:
                    if (getMotionFrame(0) < m_lastFrame) {
                        m_snd.playSE(snd_se_stage_Halberd_Hero_Up_01, 0, 0, -1);
                        m_soundPhase = 1;
                    }
                    break;
                case 1:
                    if (getMotionFrame(0) >= 40.0f) {
                        m_snd.playSE(snd_se_stage_Halberd_Hero_Up_02, 0, 0, -1);
                        m_soundPhase = 2;
                    }
                    break;
                case 2:
                    if (getMotionFrame(0) >= 80.0f) {
                        m_snd.playSE(snd_se_stage_Halberd_Hero_Down, 0, 0, -1);
                        m_soundPhase = 0;
                    }
                    break;
                }
                m_lastFrame = getMotionFrame(0);
                if (m_timer == 0.0f && *m_stateWork == 0xD) {
                    setMotion(3, 1, 1, NULL);
                    m_snd.playSE(snd_se_stage_Halberd_Hero_set, 0, 0, -1);
                    m_rotStart.m_x = m_rot.m_x;
                    m_rotStart.m_y = m_rot.m_y;
                    m_rotStart.m_z = m_rot.m_z;
                    Vec3f shotPos;
                    Vec3f targetPos;
                    grHalberdGetShotTarget(shotPos, targetPos, m_posTgtWork, &m_mtxGimmickWork[8]);
                    Vec3f diff;
                    diff = targetPos - shotPos;
                    float length = grHalberdIsZero(diff) == true ? 0.0f : grHalberdLength(diff);
                    targetPos.m_y = shotPos.m_y + length * 0.5f;
                    diff = targetPos - shotPos;
                    diff.normalize();
                    m_rotGoal.m_x = nw4r::math::Atan2Deg(diff.m_z, diff.m_y) - 90.0f;
                    m_rotGoal.m_y = nw4r::math::Atan2Deg(diff.m_x, diff.m_z);
                    m_state = 6;
                    m_rotGoal.m_z = 0.0f;
                }
                break;
            }
            case 6:
                if (m_rotGoal.m_x == m_rot.m_x && m_rotGoal.m_y == m_rot.m_y) {
                    setMotion(1, 0, 1, &m_motionTimer);
                    m_snd.playSE(snd_se_stage_Halberd_Hero_Up_02, 0, 0, -1);
                    m_snd.playSE(snd_se_stage_Halberd_Hero_fire, 0, 0, -1);
                    *m_stateWork = 0xF;
                    m_state = 8;
                }
                break;
            case 8:
                if (*m_stateWork == 0x11) {
                    *m_stateWork = 0x15;
                    m_rotStart.m_x = m_rot.m_x;
                    m_rotStart.m_y = m_rot.m_y;
                    m_rotStart.m_z = m_rot.m_z;
                    m_snd.playSE(snd_se_stage_Halberd_Hero_Down, 0, 0, -1);
                    m_state = 0;
                }
                break;
            }
            if (getMotionFrame(0) >= m_motionTimer) {
                switch (m_motion) {
                case 1:
                    setMotion(2, 0, 1, NULL);
                    *m_stateWork = 0x10;
                    break;
                }
            }
        }
    }
}

// Turns the barrel towards the angles of the goal, no faster than the stage allows.
void grHalberdHero2Hou::updateRot(float deltaFrame) {
    stHalberdData* data = static_cast<stHalberdData*>(getStageData());
    if (data != NULL) {
        Vec3f diff;
        Vec3f rot;
        rot.m_x = m_rot.m_x;
        rot.m_y = m_rot.m_y;
        rot.m_z = m_rot.m_z;
        diff = m_rotGoal - rot;
        float limit = data->unkA8;
        if (diff.m_x > 0.0f && diff.m_x > limit) {
            diff.m_x = limit;
        }
        if (diff.m_x < 0.0f && diff.m_x < -limit) {
            diff.m_x = -limit;
        }
        if (diff.m_y > 0.0f && diff.m_y > limit) {
            diff.m_y = limit;
        }
        if (diff.m_y < 0.0f && diff.m_y < -limit) {
            diff.m_y = -limit;
        }
        m_rot = rot + diff;
        m_mtxWork->rotY(grHalberdToRad(m_rot.m_y));
        fn_8003EA9C(m_mtxWork, grHalberdToRad(m_rot.m_x));
        fn_8003EBF4(m_mtxWork, grHalberdToRad(m_rot.m_z));
    }
}

void grHalberdHero2Hou::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            if (m_mtxWork != NULL) {
                calcWorldCallBack->m_nodeCallbackDatas[0].m_matrix = *m_mtxWork;
                Vec3f pos = m_mtxWork->getTranslation();
                m_snd.setPos(&pos);
            }
        }
    }
}

// The animation of the rear gun (4 animations).
void grHalberdHero2Hou::setMotion(u32 animId, bool shouldLoop, bool force, float* frameCount) {
    if (m_motion == animId && force == 0) {
        return;
    }

    nw4r::g3d::ScnMdl* sceneMdl = *m_sceneModels;
    if (sceneMdl == NULL) {
        return;
    }

    gfModelAnimation* modelAnim = *m_modelAnims;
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
    m_motion = animId;

    if (animId >= 4) {
        return;
    }

    bool result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > animId);
    if (result) {
        grHalberdSetChrAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > animId);
    if (result) {
        grHalberdSetVisibilityAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > animId);
    if (result) {
        grHalberdSetTexPatAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > animId);
    if (result) {
        grHalberdSetTexSrtAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > animId);
    if (result) {
        grHalberdSetColorAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    gfModelAnimation::bind(sceneMdl, modelAnim);
    modelAnim->setFrame(0.0);
    modelAnim->setUpdateRate(1.0);
    modelAnim->setLoop(shouldLoop);

    if (frameCount != NULL) {
        *frameCount = modelAnim->getFrameCount();
    }
}
