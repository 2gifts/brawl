#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS 3 // MATCH-ONLY: the sum in setOffsetGlobalRectCenter
#include <cm/cm_camera_controller.h>
#include <cm/cm_subject.h>
#include <so/camera/so_camera_subject.h>
#include <so/so_module_accesser.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/model/so_model_module_impl.h>

// main.dol cmSubject and CameraController helpers that are not named in symbols.txt yet (map names in comments).
extern "C" void fn_8009CD94(CameraController* controller, cmSubject* subject, u16 frame, Vec2f pos, float zoom); // startZoomIn

soCameraSubject::soCameraSubject() :
    m_cmSubject(0), m_rangeData(0), m_trainingRangeData(0), m_zoomParam(0), m_offset(0.0f, 0.0f, 0.0f), m_demoDistScaleMul(1.0f)
{
    m_isEnableUpdatePos = true;
    m_isEnableInterpolatePos = false;
    m_isResetRange = true;
}

soCameraSubject::~soCameraSubject() {
    if (m_cmSubject != 0) {
        delete m_cmSubject;
        m_cmSubject = 0;
    }
}

cmSubject* soCameraSubject::getInstance() {
    return m_cmSubject;
}

void soCameraSubject::construct(HeapType heap, soCameraRange* range, u32 activeState) {
    m_rangeData = range;
    m_cmSubject = cmSubjectGetStruct(heap, 1, 0);
    m_activeState = activeState;
}

void soCameraSubject::deactivate() {
    cmSubject* subject = m_cmSubject;
    CameraController::getInstance()->cancelZoomIn(subject);
    subject->m_state = 1;
    subject->updateDispStatus();
    subject->unRegist();
}

void soCameraSubject::reset() {
    m_cmSubject->clear();
    resetRange();
    m_isEnableUpdatePos = true;
    m_isResetRange = true;
    m_isEnableInterpolatePos = false;
}

static inline void camSetRect(Rect2D* r, float left, float right, float up, float down) {
    r->m_left = left;
    r->m_right = right;
    r->m_up = up;
    r->m_down = down;
}

static inline void camScaleRect(Rect2D* r, const Rect2D& src, float scale) {
    float down = src.m_down * scale;
    float up = src.m_up * scale;
    float right = src.m_left * scale;
    float left = src.m_right * scale;
    r->m_left = left;
    r->m_right = right;
    r->m_up = up;
    r->m_down = down;
}
static inline void camMirrorRect(Rect2D* r, const Rect2D& src, float scale) {
    float down = src.m_down * scale;
    float up = src.m_up * scale;
    float right = -src.m_right * scale;
    float left = -src.m_left * scale;
    r->m_left = left;
    r->m_right = right;
    r->m_up = up;
    r->m_down = down;
}

// The vector add of update: left halves loaded into the first registers, fresh sums.
static inline void camVecAdd(register Vec3f* pOut, register const Vec3f* lhs, register const Vec3f* rhs) {
    register f32 leftXY, leftZ, rightXY, rightZ, resultXY, resultZ;
    // clang-format off
    asm {
        psq_l leftXY, Vec3f.m_x(lhs), 0, 0
        psq_l rightXY, Vec3f.m_x(rhs), 0, 0
        psq_l leftZ, Vec3f.m_z(lhs), 1, 0
        psq_l rightZ, Vec3f.m_z(rhs), 1, 0
        ps_add resultXY, leftXY, rightXY
        ps_add resultZ, leftZ, rightZ
        psq_st resultXY, Vec3f.m_x(pOut), 0, 0
        psq_st resultZ, Vec3f.m_z(pOut), 1, 0
    }
    // clang-format on
}
static inline Vec3f camSubV(const Vec3f& a, const Vec3f& b) {
    Vec3f r;
    Vec3fSub(&r, &a, &b);
    return r;
}
static inline Vec3f camScaleV(const Vec3f& a, float c) {
    Vec3f r;
    Vec3fScale(&r, &a, c);
    return r;
}
static inline Vec3f camAddV(const Vec3f& a, const Vec3f& b) {
    Vec3f r;
    camVecAdd(&r, &a, &b);
    return r;
}

// The fields of soCameraZoom behind the node index, and the cmSubject bit update clears.
struct camZoomView {
    u32 m_nodeIndex;
    float m_offsetY;
    float m_offsetZ;
    float unkC;
    float m_distance;
};
struct camSubjectBits {
    u32 unk0 : 12;
    u32 m_bit12 : 1;
    u32 unk13 : 19;
};

void soCameraSubject::update(Vec3f* pos, Vec3f* prevPos, soModuleAccesser* moduleAccesser, bool isActive) {
    cmSubject* subject = m_cmSubject;
    float lr = moduleAccesser->getPostureModule().getLr();
    float scale = moduleAccesser->getPostureModule().getScale();
    CameraController* controller = CameraController::getInstance();
    if (isActive == true && !subject->m_isRegist) {
        subject->regist();
    }
    if (lr == 1.0f) {
        camScaleRect(&subject->m_60, m_range.m_range, scale);
        if (m_trainingRangeData != 0 && (controller->isSubjectSettingFlags() & 4)) {
            camScaleRect(&subject->unk74, m_trainingRangeData->m_range, scale);
        }
    } else {
        camMirrorRect(&subject->m_60, m_range.m_range, scale);
        if (m_trainingRangeData != 0 && (controller->isSubjectSettingFlags() & 4)) {
            camMirrorRect(&subject->unk74, m_trainingRangeData->m_range, scale);
        }
    }
    subject->m_facing = lr;
    if (m_isEnableUpdatePos == true) {
        Vec3f center(pos->m_x + m_offset.m_x * scale, pos->m_y + m_offset.m_y * scale + m_rangeData->unk0 * scale,
                     pos->m_z + m_offset.m_z * scale);
        if (m_isEnableInterpolatePos == true) {
            Vec3f current = subject->m_pos;
            center = camAddV(current, camScaleV(camSubV(center, current), 0.2f));
        }
        subject->setPos(&center);
        *reinterpret_cast<Vec3f*>(&subject->_5C[4]) = camSubV(*pos, *prevPos);
    }
    if (m_isResetRange == 1) {
        subject->m_range.m_left = subject->m_60.m_left;
        subject->m_range.m_right = subject->m_60.m_right;
        subject->m_range.m_up = subject->m_60.m_up;
        subject->m_range.m_down = subject->m_60.m_down;
        m_isResetRange = false;
    }
    reinterpret_cast<camSubjectBits*>(&subject->_0[8])->m_bit12 = 0;
    if (m_zoomParam != 0 && (controller->isSubjectSettingFlags() & 3)) {
        camZoomView* zoom = reinterpret_cast<camZoomView*>(m_zoomParam);
        Vec3f offset(0.0f, zoom->m_offsetY, zoom->m_offsetZ);
        Vec3f node = moduleAccesser->getModelModule().getNodeGlobalPosition(m_zoomParam->m_nodeIndex, &offset, false, false);
        subject->m_facePos = camAddV(node, m_offset);
        float demo = m_demoDistScaleMul;
        float distance = reinterpret_cast<camZoomView*>(m_zoomParam)->m_distance * scale;
        subject->unk6C = distance * demo;
        subject->unk70 = reinterpret_cast<camZoomView*>(m_zoomParam)->unkC;
    }
    subject->m_state = isActive == true ? m_activeState : 1;
}

void soCameraSubject::sleep() {
    cmSubject* subject = m_cmSubject;
    if (subject != 0) {
        subject->m_state = 1;
    }
}

void soCameraSubject::unRegist() {
    cmSubject* subject = m_cmSubject;
    if (subject->m_isRegist == 1) {
        subject->unRegist();
    }
}

void soCameraSubject::resetRange() {
    soCameraRange* rangeData = m_rangeData;
    m_range.unk0 = rangeData->unk0;
    m_range.m_range.m_left = rangeData->m_range.m_left;
    m_range.m_range.m_right = rangeData->m_range.m_right;
    m_range.m_range.m_up = rangeData->m_range.m_up;
    m_range.m_range.m_down = rangeData->m_range.m_down;
    m_offset = Vec3f(0.0f, 0.0f, 0.0f);
    m_demoDistScaleMul = 1.0f;
}

float soCameraSubject::getCenterY() {
    return m_rangeData->unk0;
}

void soCameraSubject::addOffset(Vec3f* offset) {
    Vec3fAdd(&m_offset, &m_offset, offset);
}

void soCameraSubject::addRect(const Rect2D* rect) {
    m_range.m_range.m_left += rect->m_right;
    m_range.m_range.m_right += rect->m_left;
    m_range.m_range.m_up += rect->m_up;
    m_range.m_range.m_down += rect->m_down;
}

void soCameraSubject::addZoom(float zoom) { }

void soCameraSubject::setPri(u8 pri) {
    m_cmSubject->m_stateB = pri;
}

u8 soCameraSubject::getPri() {
    return m_cmSubject->m_stateB;
}

void soCameraSubject::setAdvPri(u8 pri) {
    m_cmSubject->m_advPri = pri;
}

u8 soCameraSubject::getAdvPri() {
    return m_cmSubject->m_advPri;
}

void soCameraSubject::zoomIn(int frame, Vec2f pos, float zoom) {
    fn_8009CD94(CameraController::getInstance(), m_cmSubject, frame, pos, zoom);
}

void soCameraSubject::zoomOut() {
    if (CameraController::getInstance()->m_currentControllerKind == CameraController::Tech) {
        CameraController::getInstance()->cancelZoomIn(0);
    }
}

void soCameraSubject::setPlayerNo(u8 playerNo) {
    m_cmSubject->m_playerNo = playerNo;
}

u8 soCameraSubject::getPlayerNo() {
    return m_cmSubject->m_playerNo;
}

void soCameraSubject::getCameraRangeGlobalRect(Rect2D* outRange) {
    cmSubject* subject = m_cmSubject;
    Rect2D range;
    range.m_left = subject->m_60.m_left;
    range.m_right = subject->m_60.m_right;
    range.m_up = subject->m_60.m_up;
    range.m_down = subject->m_60.m_down;
    Vec3f pos = subject->m_pos;
    outRange->m_up = range.m_up + pos.m_y;
    outRange->m_down = range.m_down + pos.m_y;
    outRange->m_left = range.m_left + pos.m_x;
    outRange->m_right = range.m_right + pos.m_x;
}

// Sets the camera range from a global rectangle: the sides become distances from the owner's position (less the
// scaled range offset), in the owner's unscaled units; facing left mirrors the horizontal sides.
// MATCH-ONLY: __restrict lets the range loads move above the calls' stores; posX is declared early for the register order.
void soCameraSubject::setCameraRangeGlobalRect(Rect2D* __restrict range, soModuleAccesser* moduleAccesser) {
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    float lr = moduleAccesser->getPostureModule().getLr();
    float scale = moduleAccesser->getPostureModule().getScale();
    if (scale <= 0.0f) {
        return;
    }
    float rl = range->m_left;
    float posX;
    float rr = range->m_right;
    posX = pos.m_x;
    float down = range->m_down;
    float offsetY = m_offset.m_y;
    float up = range->m_up;
    float offsetX = m_offset.m_x * scale;
    float left = (rr - posX - offsetX) / scale;
    m_range.m_range.m_left = left;
    float right = (rl - pos.m_x - offsetX) / scale;
    m_range.m_range.m_right = right;
    m_range.m_range.m_up = (up - pos.m_y - scale * (offsetY + m_rangeData->unk0)) / scale;
    m_range.m_range.m_down = (down - pos.m_y - scale * (offsetY + m_rangeData->unk0)) / scale;
    if (lr < 0.0f) {
        m_range.m_range.m_right = -left;
        m_range.m_range.m_left = -right;
    }
}

// Moves the range offset so that the range is centred on the centre of a global rectangle.
void soCameraSubject::setOffsetGlobalRectCenter(Rect2D* __restrict range, soModuleAccesser* moduleAccesser) {
    Vec3f prevOffset = m_offset;
    float scale = moduleAccesser->getPostureModule().getScale();
    if (scale <= 0.0f) {
        return;
    }
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    m_offset.m_x = ((range->m_right + range->m_left) / 2.0f - pos.m_x) / scale;
    m_offset.m_y = ((range->m_up + range->m_down) / 2.0f - pos.m_y - m_rangeData->unk0 * scale) / scale;
    // MATCH-ONLY: the original adds the previous offset to the new one with a paired-single add and stores the sum to a
    // stack slot nothing reads; without this line the function is 14 instructions shorter.
    Vec3f sum;
    Vec3fAdd(&sum, &m_offset, &prevOffset);
}
