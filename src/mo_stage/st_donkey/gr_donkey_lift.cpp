#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#include <gr/gr_calc_world_callback.h>
#include <math.h>
#include <memory.h>
#include <string.h>
#include <stdlib.h>

#include <st_donkey/gr_donkey.h>
#include <st_donkey/gr_donkey_anim.h>

// ---- lift ----

inline grDonkeyLift::grDonkeyLift(const char* taskName) : grDonkey(taskName) {
    m_posWork = NULL;
    m_rate = 0.0f;
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
}

grDonkeyLift* grDonkeyLift::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grDonkeyLift* ground = new (Heaps::StageInstance) grDonkeyLift(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grDonkeyLift::~grDonkeyLift() { }

// The lift travels between the two ends: state 0 starts it at the end it comes from, 1 moves it by the stage's lift speed
// and 2 waits a second before it appears again.
// TODO(match): 95%. In the original the three field loads of the end point are done before the stores of m_pos.y/z (loads of
// y and z first, then the fadds); ours interleaves load and store per field. Also updateNumber of grDonkeyScore (98%) differs in
// the order of its length checks.
void grDonkeyLift::update(float deltaFrame) {
    if (m_isUpdate) {
        if (m_posWork != NULL) {
            float* data = static_cast<float*>(getStageData());
            if (data == NULL) {
                return;
            }
            m_timer -= deltaFrame;
            if (m_timer < 0.0f) {
                m_timer = 0.0f;
            }
            switch (m_state) {
            case 0: {
                Vec3f* ends = m_posWork;
                if (ends[0].m_y != ends[1].m_y) {
                    Vec3f dir;
                    if (m_rate > 0.0f) {
                        Vec3f diff;
                        Vec3fSub(&diff, &ends[0], &ends[1]);
                        dir = diff;
                    }
                    if (m_rate < 0.0f) {
                        ends = m_posWork;
                        Vec3f diff;
                        Vec3fSub(&diff, &ends[1], &ends[0]);
                        dir = diff;
                    }
                    float length = dir.m_z * dir.m_z + (dir.m_x * dir.m_x + dir.m_y * dir.m_y);
                    if ((float)fabs(length) <= 1.17549435e-38f) {
                        length = 0.0f;
                    } else {
                        length = length * rsqrtf(length);
                    }
                    dir.normalize();
                    float scale = length * __fabsf(m_rate);
                    dir.m_x = dir.m_x * scale;
                    dir.m_y = dir.m_y * scale;
                    dir.m_z = dir.m_z * scale;
                    if (m_rate > 0.0f) {
                        ends = m_posWork;
m_pos.set(ends[1].m_x, ends[1].m_y + dir.m_y, ends[1].m_z);
                    }
                    if (m_rate < 0.0f) {
                        ends = m_posWork;
m_pos.set(ends[0].m_x, ends[0].m_y + dir.m_y, ends[0].m_z);
                    }
                    m_state = 1;
                }
                break;
            }
            case 1:
                if (m_rate > 0.0f) {
                    m_pos.m_y = m_pos.m_y + data[16] * deltaFrame;
                }
                if (m_rate < 0.0f) {
                    m_pos.m_y = m_pos.m_y - data[16] * deltaFrame;
                }
                bool arrived = false;
                if (m_rate > 0.0f && m_pos.m_y > m_posWork[0].m_y) {
                    arrived = true;
                }
                if (m_rate < 0.0f && m_pos.m_y < m_posWork[1].m_y) {
                    arrived = true;
                }
                if (arrived != false && arrived == true) {
                    setVisibility(false);
                    setEnableCollisionStatus(false);
                    if (m_rate > 0.0f) {
                        m_pos.m_y = m_posWork[1].m_y;
                    }
                    if (m_rate < 0.0f) {
                        m_pos.m_y = m_posWork[0].m_y;
                    }
                    m_state = 2;
                    m_timer = 1.0f;
                }
                break;
            case 2:
                if (m_timer == 0.0f) {
                    setVisibility(true);
                    setEnableCollisionStatus(true);
                    m_state = 1;
                }
                break;
            }
        }
        updateScaleBase(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

void grDonkeyLift::updateCallBack(float deltaFrame) {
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
            if (m_posWork != NULL) {
                grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
                data->m_pos.m_x = m_pos.m_x;
                data->m_pos.m_y = m_pos.m_y;
                data->m_pos.m_z = m_pos.m_z;
            }
            Vec3f scale = m_scaleBase * 0.9f;
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_scale.m_x = scale.m_x;
            data->m_scale.m_y = scale.m_y;
            data->m_scale.m_z = scale.m_z;
        }
    }
}
