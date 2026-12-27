#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_OPERATOR_SUB_FRESH_REGS // BYTES: the paired-single subtract and sum of setCtrlPos take fresh registers
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_OPERAND_ORDER

#include <gr/gr_calc_world_callback.h>
#include <math.h>
#include <memory.h>
#include <mt/mt_spline.h>
#include <nw4r/g3d/g3d_scnmdl.h>

#include <st_kart/gr_kart.h>

// The distance between two points: the length of a - b (the difference is a local of the inline function).
static inline float grKartVecDistance(Vec3f& a, Vec3f& b) {
    Vec3f diff;
    Vec3fSub(&diff, &a, &b);
    return grKartVecLength(diff);
}

grKartIcon* grKartIcon::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grKartIcon* ground = new (Heaps::StageInstance) grKartIcon(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grKartIcon::grKartIcon(const char* taskName) : grKart(taskName) {
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_kart = NULL;
    m_path = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
}

grKartIcon::~grKartIcon() {
}

void grKartIcon::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateMove(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The icon follows the kart on the map: it is hidden while the kart is gone.
void grKartIcon::updateMove(float deltaFrame) {
    stKartState* kart = m_kart;
    if (kart != NULL) {
        if (kart->m_state == 7) {
            setVisibility(0);
        } else {
            Vec3f ctrl[4];
            if (setCtrlPos(0, kart->m_point, ctrl)) {
                m_pos.m_x = 0.0f;
                m_pos.m_y = 0.0f;
                m_pos.m_z = 0.0f;
                mtBezierCurve(m_kart->m_rate, ctrl, &m_pos);
                setVisibility(1);
            }
        }
    }
}

void grKartIcon::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[m_unk1];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            Vec3f* nodePos = &calcWorldCallBack->m_nodeCallbackDatas[0].m_pos;
            nodePos->m_x = m_pos.m_x;
            nodePos->m_y = m_pos.m_y;
            nodePos->m_z = m_pos.m_z;
        }
    }
}

// Makes the four control points of a bezier curve from the points of the path (the curve from the point to the next one).
bool grKartIcon::setCtrlPos(u32 pathNo, u32 point, Vec3f* out) {
    grFixedPathCollection* paths = getPathHeader();
    if (paths == NULL) {
        return false;
    }
    if (pathNo >= paths->m_count) {
        return false;
    }
    {
        grFixedPath* path = &paths->m_paths[(u8)pathNo];
        if (path == NULL) {
            return false;
        }
        if (path->m_data == NULL) {
            return false;
        }
        u32 pointNum = path->m_offsetToNextEntry;
        int prev = static_cast<int>(point - 1) < 0 ? static_cast<int>(point - 1) + pointNum : static_cast<int>(point - 1);
        u32 cur = point;
        if (point > pointNum - 1) {
            cur = point - pointNum;
        }
        u32 next = point + 1;
        if (next > pointNum - 1) {
            next = next - pointNum;
        }
        u32 next2 = point + 2;
        if (next2 > pointNum - 1) {
            next2 = next2 - pointNum;
        }
        Vec3f* const& points = path->m_data;
        Vec3f p[4];
        p[0] = points[prev];
        p[1] = points[cur];
        p[2] = points[next];
        p[3] = points[next2];
        Vec3f dir;
        out[0] = p[1];
        dir = p[2] - p[0];
        float third = 0.33333334f * grKartVecDistance(p[2], p[1]);
        dir.normalize();
        dir.m_x *= third;
        dir.m_y *= third;
        dir.m_z *= third;
        out[1] = p[1] + dir;
        dir = p[1] - p[3];
        third = 0.33333334f * grKartVecDistance(p[1], p[2]);
        dir.normalize();
        dir.m_x *= third;
        dir.m_y *= third;
        dir.m_z *= third;
        out[2] = p[2] + dir;
        out[3] = p[2];
        return true;
    }
    return false;
}

grFixedPathCollection* grKartIcon::getPathHeader() {
    return m_path;
}
