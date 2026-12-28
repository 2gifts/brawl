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

// ---- score digits ----

inline grDonkeyScore::grDonkeyScore(const char* taskName) : grDonkey(taskName) {
    m_posWork = NULL;
    m_scoreWork = NULL;
    m_lastScore = 999999;
    m_type = 8;
    m_motionRatio = 0.0f;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
}

grDonkeyScore* grDonkeyScore::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grDonkeyScore* ground = new (Heaps::StageInstance) grDonkeyScore(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grDonkeyScore::~grDonkeyScore() { }

void grDonkeyScore::update(float deltaFrame) {
    if (m_isUpdate) {
        updateScaleBase(deltaFrame);
        updateNumber(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// Shows the digit at this decimal place of the score as the frame of the motion (frame 9 = blank).
void grDonkeyScore::updateNumber(float deltaFrame) {
    if (static_cast<u32>(*m_scoreWork) != static_cast<u32>(m_lastScore)) {
        m_lastScore = *m_scoreWork;
        u8 digit = 0;
        char buf[8];
        char text[64];
        strcpy(buf, "");
        itoa(*m_scoreWork, text, 10);
        u32 length = strlen(text);
        switch (m_type) {
        case 2:
            if (length >= 1) {
                strncpy(buf, text + (length - 1), 1);
                digit = atoi(buf);
            }
            break;
        case 3:
            if (length >= 2) {
                strncpy(buf, text + (length - 2), 1);
                digit = atoi(buf);
            }
            break;
        case 4:
            if (length >= 3) {
                strncpy(buf, text + (length - 3), 1);
                digit = atoi(buf);
            }
            break;
        case 5:
            if (length >= 4) {
                strncpy(buf, text + (length - 4), 1);
                digit = atoi(buf);
            }
            break;
        case 6:
            if (length >= 5) {
                strncpy(buf, text + (length - 5), 1);
                digit = atoi(buf);
            }
            break;
        case 7:
            if (length >= 6) {
                strncpy(buf, text + (length - 6), 1);
                digit = atoi(buf);
            }
            break;
        }
        if (digit == 0) {
            setMotionFrame(9.0f, 0);
        } else {
            setMotionFrame(digit - 1, 0);
        }
    }
}

void grDonkeyScore::updateCallBack(float deltaFrame) {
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
            grNodeCallbackData* data;
            Vec3f* pos = m_posWork;
            if (pos != NULL) {
                data = calcWorldCallBack->m_nodeCallbackDatas;
                data->m_pos.m_x = pos->m_x;
                data->m_pos.m_y = pos->m_y;
                data->m_pos.m_z = pos->m_z;
            }
            Vec3f scale = m_scaleBase * 0.9f;
            data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_scale.m_x = scale.m_x;
            data->m_scale.m_y = scale.m_y;
            data->m_scale.m_z = scale.m_z;
        }
    }
}
