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

// ---- base ----


// MATCH-ONLY: deadstripped function that makes this unit emit Ground::setMdlIndex first (as in gr_famicom.cpp)
static void emitSetMdlIndex(grDonkey* ground, s32 mdlIndex) {
    ground->setMdlIndex(mdlIndex);
}

grDonkey::grDonkey(const char* taskName) : grYakumono(taskName) {
    m_state = 0;
    m_timer = 0.0f;
    m_scaleBase.m_x = 0.0f;
    m_scaleBase.m_y = 0.0f;
    m_scaleBase.m_z = 0.0f;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 4;
    setupMelee();
}

grDonkey::~grDonkey() { }

void grDonkey::update(float deltaFrame) {
    if (m_isUpdate) {
        updateScaleBase(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

static inline bool donkeyNearZero(float v) {
    bool result = false;
    if ((float)fabs(v) < 1e-5f) {
        result = true;
    }
    return result;
}

// Reads the scale of the root node of the model once (the models are authored too big and shrunk by 0.9 in the callback).
void grDonkey::updateScaleBase(float deltaFrame) {
    bool unset = false;
    if (donkeyNearZero(m_scaleBase.m_x) && donkeyNearZero(m_scaleBase.m_y) && donkeyNearZero(m_scaleBase.m_z)) {
        unset = true;
    }
    if (unset) {
        nw4r::g3d::ResMdl model;
        if (m_sceneModels[0] != NULL) {
            model = m_sceneModels[0]->m_resMdl;
            if (model.IsValid()) {
                nw4r::g3d::ResNode node = model.GetResNode((u32)m_nodeIndex);
                if (node.IsValid()) {
                    m_scaleBase.m_x = node.ptr()->m_scale.m_x;
                    m_scaleBase.m_y = node.ptr()->m_scale.m_y;
                    m_scaleBase.m_z = node.ptr()->m_scale.m_z;
                }
            }
        }
    }
}

void grDonkey::updateCallBack(float deltaFrame) {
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
            Vec3f scale = m_scaleBase * 0.9f;
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_scale.m_x = scale.m_x;
            data->m_scale.m_y = scale.m_y;
            data->m_scale.m_z = scale.m_z;
        }
    }
}
