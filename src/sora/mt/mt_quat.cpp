#include <math.h>
#include <mt/mt_matrix.h>
#include <mt/mt_quaternion.h>
#include <mt/mt_vector.h>
#include <types.h>

typedef nw4r::math::QUAT Quatf;

static inline void quatSet(Quatf* q, float x, float y, float z, float w) {
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

static inline void vecSet(Vec3f* v, float x, float y, float z) {
    v->m_x = x;
    v->m_y = y;
    v->m_z = z;
}

// quaternion from axis and angle
void mtQuatRotAxis(Quatf* out, const Vec3f* axis, float angle) {
    float s = sin(0.5f * angle);
    float c = cos(0.5f * angle);
    Vec3f n;
    n.normalize(axis);
    out->x = n.m_x * s;
    out->y = n.m_y * s;
    out->z = n.m_z * s;
    out->w = c;
}

asm void Quat::mul(const Quat* other, Quat* out) const {
    nofralloc
    psq_l f2, 0x0(r3), 0, 0
    psq_l f4, 0x0(r4), 0, 0
    psq_l f3, 0x8(r3), 0, 0
    psq_l f5, 0x8(r4), 0, 0
    ps_muls1 f11, f4, f2
    ps_muls1 f6, f4, f3
    ps_muls1 f7, f5, f3
    ps_muls1 f10, f5, f2
    ps_muls0 f8, f5, f2
    ps_muls0 f12, f4, f3
    ps_muls0 f9, f4, f2
    ps_muls0 f13, f5, f3
    ps_add f10, f6, f10
    ps_sub f11, f7, f11
    ps_sub f12, f8, f12
    ps_merge10 f4, f10, f10
    ps_add f13, f9, f13
    ps_merge10 f5, f11, f11
    ps_sum0 f2, f10, f10, f12
    ps_sum0 f3, f11, f11, f13
    ps_sub f4, f4, f12
    ps_sub f5, f5, f13
    psq_st f2, 0x0(r5), 1, 0
    psq_st f3, 0x8(r5), 1, 0
    psq_st f4, 0x4(r5), 1, 0
    psq_st f5, 0xc(r5), 1, 0
    blr
}

// rotate a vector by a quaternion
void mtQuatRotVec(const Quatf* q, const Vec3f* v, Vec3f* out) {
    Quatf conj;
    conj.x = -q->x;
    conj.y = -q->y;
    conj.z = -q->z;
    conj.w = q->w;
    Quatf vq;
    quatSet(&vq, v->m_x, v->m_y, v->m_z, 0.0f);
    Quatf tmp;
    reinterpret_cast<const Quat*>(q)->mul(reinterpret_cast<const Quat*>(&vq), reinterpret_cast<Quat*>(&tmp));
    reinterpret_cast<const Quat*>(&tmp)->mul(reinterpret_cast<const Quat*>(&conj), reinterpret_cast<Quat*>(&tmp));
    vecSet(out, tmp.x, tmp.y, tmp.z);
}
