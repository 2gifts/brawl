#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#include <gr/gr_calc_world_callback.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/math/math_types.h>
#include <st_dolpic/gr_dolpic.h>

void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl* mdl, u32 nodeId, const Matrix* mtx);
void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* pObj, u32 flag);
void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* pObj, u32 flag);

// Out of line: create inlines its body, and the REL link drops this unreferenced copy but keeps its 0.0, which is why
// 0.0 opens the unit's literal pool.
grDolpicBellScnObjCallBack::grDolpicBellScnObjCallBack() {
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_rot.m_x = 0.0f;
    m_rot.m_y = 0.0f;
    m_rot.m_z = 0.0f;
}

grDolpicBellScnObjCallBack::~grDolpicBellScnObjCallBack() { }

void grDolpicBellScnObjCallBack::SetCallBackCondition(nw4r::g3d::ScnObj* object) {
    ScnObj_EnableCallbackTiming(object, 1);
    ScnObj_EnableCallbackExecOp(object, 2);
}

// Turns the model's node 1 about the point m_pos by m_rot (degrees).
void grDolpicBellScnObjCallBack::ExecCallback_CALC_WORLD(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* object, u32 param, void* info) {
    if (object != NULL) {
        switch (timing) {
        case 1:
            break;
        case 2: {
            Matrix mtx(true);
            Matrix rotation(true);
            nw4r::math::VEC3 trans;
            nw4r::g3d::ScnMdl* mdl = static_cast<nw4r::g3d::ScnMdl*>(object);
            mdl->GetMtx(nw4r::g3d::ScnObj::MTX_WORLD, &mtx);
            trans.x = -m_pos.m_x;
            trans.y = -m_pos.m_y;
            trans.z = -m_pos.m_z;
            nw4r::math::MTX34Trans(&mtx, &trans, &mtx);
            nw4r::math::MTX34RotXYZDeg(&rotation, m_rot.m_x, m_rot.m_y, m_rot.m_z);
            nw4r::math::MTX34Mult(&mtx, &rotation, &mtx);
            trans.x = m_pos.m_x;
            trans.y = m_pos.m_y;
            trans.z = m_pos.m_z;
            nw4r::math::MTX34Trans(&mtx, &trans, &mtx);
            ScnMdl_SetNodeMtx(mdl, 1, &mtx);
            break;
        }
        case 4:
            break;
        }
    }
}

inline grDolpicBell::grDolpicBell(const char* taskName) : grDolpic(taskName) {
    m_mtxWork = NULL;
    m_type = 0xD;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
}

grDolpicBell* grDolpicBell::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grDolpicBell* ground = new (Heaps::StageInstance) grDolpicBell(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grDolpicBell::~grDolpicBell() {
    if (*m_sceneModels != NULL) {
        (*m_sceneModels)->SetScnObjCallback(NULL);
    }
}

void grDolpicBell::update(float deltaFrame) {
    if (m_isUpdate) {
        updateScaleBase();
        updateActive(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The bells ring from a random point in their swing.
void grDolpicBell::updateActive(float deltaFrame) {
    switch (m_state) {
    case 0:
        m_state = 1;
        break;
    case 1:
        if (m_type == 1) {
            setMotionFrame(getMotionFrame(0) * 0.25f + randf() * 0.5f, 0);
        }
        m_state = 3;
        break;
    case 2:
        return;
    case 3:
        break;
    }
}

// Radians to degrees (the node callback turns the model in degrees).
static inline float toDegree(float radian) {
    return 57.29578f * radian;
}

void grDolpicBell::updateCallBack(float deltaFrame) {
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
            Vec3f pos = m_mtxWork->getTranslation();
            Vec3f rot;
            m_mtxWork->getRotate(&rot);
            rot.m_x = toDegree(rot.m_x);
            rot.m_y = toDegree(rot.m_y);
            rot.m_z = toDegree(rot.m_z);
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_pos = pos;
            data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_scale = m_scaleBase * 0.9f;
            if (scnMdl->m_callback == NULL) {
                m_scnObjCallBack.SetCallBackCondition(scnMdl);
                scnMdl->SetScnObjCallback(&m_scnObjCallBack);
            }
            m_scnObjCallBack.setPos(pos.m_x, pos.m_y, pos.m_z);
            m_scnObjCallBack.setRot(rot.m_x, rot.m_y, rot.m_z);
        }
    }
}
