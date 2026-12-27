#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#define MT_VEC3F_ADD_ASSIGN_IN_PLACE
#define MT_VEC3F_ADD_FRESH_REGS
#define SO_POSTURE_MODULE_CONST_GETTERS
#define SO_POSTURE_MODULE_INTERPOLATE_VOID
#include <so/link/so_link_module_impl.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/so_module_accesser.h>
#include <types.h>

soPostureModuleSimple::soPostureModuleSimple(soModuleAccesser* moduleAccesser, soArray<soInterpolation<Vec3f> >* interpolations, soEventObserverRegistrationDesc* registrationDesc)
    : m_moduleAccesser(moduleAccesser), m_baseScale(1.0f), m_lr(0.0f) {
    Vec3f zero(0.0f, 0.0f, 0.0f);
    m_pos = zero;
    m_prevPos = zero;
    _36 = zero;
    _48 = Vec3f(0.0f, 0.0f, 0.0f);
}

// HYPOTHESIS: a function nobody calls, which the linker drops; it accounts for the weak soInterpolation destructor that the
// original has at this place.
void deleteInterpolations(soInterpolation<Vec3f>* interpolations) {
    delete[] interpolations;
}

soPostureModuleSimple::~soPostureModuleSimple() { }

void soPostureModuleSimple::init(Vec3f* pos, float lr) {
    initPos(pos);
    setLr(lr);
    initScale();
}

void soPostureModuleSimple::initPos(Vec3f* pos) {
    // MATCH-ONLY: the original loads all three components before storing any.
    float z, y, x;
    x = pos->m_x;
    y = pos->m_y;
    z = pos->m_z;
    m_pos.m_x = x;
    m_pos.m_y = y;
    m_pos.m_z = z;
    m_prevPos.m_x = x;
    m_prevPos.m_y = y;
    m_prevPos.m_z = z;
    _36.m_x = x;
    _36.m_y = y;
    _36.m_z = z;
}

void soPostureModuleSimple::begin() {
    m_prevPos = m_pos;
}

Vec3f soPostureModuleSimple::getPrevRoughPos() const {
    return getPos();
}

void soPostureModuleSimple::rewind() {
    _36 = m_pos;
    Vec3f diff = _36 - m_prevPos;
    m_pos = m_prevPos;
    _48 = diff;
}

void soPostureModuleSimple::turnBack() {
    m_pos = _36;
}

float soPostureModuleSimple::getScale() const {
    return m_baseScale * m_moduleAccesser->getLinkModule().getLinkScale();
}

static inline void step(Vec3f& pos, const Vec3f& speed, float scale) {
    pos += speed * scale;
}

// Moves the position by the vector rewind() keeps (the position change of the last frame) scaled by the argument.
void soPostureModuleSimple::interpolate(float scale) {
    step(m_pos, _48, scale);
}

void soPostureModuleSimple::fixRot() { }

void soPostureModuleSimple::fixConstraintNodePosture(int, void*) { }

void soPostureModuleSimple::setSyncConstraintNode(int) { }

bool soPostureModuleSimple::setStickLR(float stickLR) {
    return false;
}

void soPostureModuleSimple::setOwnerScale(float ownerScale) { }

float soPostureModuleSimple::getOwnerScale() {
    return 1.0f;
}

void soPostureModuleSimple::reverseRotYLr() { }

void soPostureModuleSimple::updateRotYLr() { }

float soPostureModuleSimple::getRotYLr() {
    return 90.0f * m_lr;
}

bool soPostureModuleSimple::isRotYLrDifferentInnerLr() {
    return false;
}

void soPostureModuleSimple::initRotYLr() { }

void soPostureModuleSimple::setRot(Vec3f* rot, u32 index) { }

Vec3f soPostureModuleSimple::getRot(u32 index) {
    return Vec3f(0.0f, 0.0f, 0.0f);
}

void soPostureModuleSimple::initRot() { }

void soPostureModuleSimple::initRot(u32 index) { }

void soPostureModuleSimple::setPrevRoughPos(Vec3f* roughPos) { }
