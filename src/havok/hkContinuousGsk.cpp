#include <nw4r/ut/ut_algorithm.h>
// Havok translation unit hkContinuousGsk.o (main.dol 0x803130EC-0x80315780).
// Not yet decompiled. Functions in address order:
//   0x803130EC  1064  hk4dGskCollideInitMatrices
//   0x80313514     8  getSweptTransform
//   0x8031351C     4  getRotation
//   0x80313520   628  hk4dGskCollidePointWithPlaneFinal
//   0x80313794  1276  hk4dGskCollidePointsWithPlane
//   0x80313C90   804  hk4dGskCalcPointVelocityAssumingAngularVelError
//   0x80313FB4  1312  hk4dGskCollideCalcToi
//   0x803144D4   116  calcAngularTimInfo
//   0x80314548    12  __ct
//   0x80314554   192  init
//   0x80314614  3040  hk4dGskCalcToiFinal
//   0x803151F4   388  hk4dGskCalcWorstCaseProjectedVelocity
//   0x80315378   352  hk4dGskCollPInputInitialize
//   0x803154D8    12  __ct
//   0x803154E4   596  hk4dGskCalcSeparatingNormal
//   0x80315738    20  checkForChangesAndUpdateCache
//   0x8031574C    48  hkDeallocateStack<9hkVector4>
//   0x8031577C     4  __ct

#define HK_GSK_OUTLINE_CTOR
#include <havok/hkGsk.h>
#include <havok/hkConvexShape.h>
#include <havok/hk4dGskVertexCollidePointsInput.h>
#include <havok/hk4dGskVertexCollidePointsOutput.h>

hkGsk::hkGsk() {
    unk10 = 0;
}

hk4dGskVertexCollidePointsOutput::hk4dGskVertexCollidePointsOutput() {
    unk0 = 1.0f;
}

void hkGsk::init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkGskCache& cache) {
    m_dimA = cache.m_dimA;
    m_dimB = cache.m_dimB;
    unk8 = cache.unkA;
    unkC = cache.unkB;
    unk14 = 0;
    shapeA->convertVertexIdsToVertices(&cache.m_vertices[0], m_dimA, verticesA());
    shapeB->convertVertexIdsToVertices(&cache.m_vertices[m_dimA], m_dimB, verticesB());
}

void hkGsk::checkForChangesAndUpdateCache(void* arg) {
    if (unk14 != 0) {
        exitAndExportCacheImpl(arg);
    }
}

hk4dGskVertexCollidePointsInput::hk4dGskVertexCollidePointsInput() {}

// Weak inline copies emitted in this unit; extern "C" placeholders under their fn_ names until the
// instantiating callers are written (shape from https://github.com/jj-link/brawl src/havok/fn_<addr>.cpp).
// hkTransform::getRotation (bare blr), hkMotionState::getSweptTransform (+0x40)
// TODO: cleanup (shape from jj-link/brawl fn_8031351C)
extern "C" void* fn_8031351C(void* t) { return t; }
// TODO: cleanup (shape from jj-link/brawl fn_80313514)
extern "C" char* fn_80313514(char* p) { return p + 0x40; }

// fn_803144D4: body from https://github.com/jj-link/brawl src/havok/fn_803144D4.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_803144D4 {
#pragma fp_contract on

struct Data {
    char pad0[0x5c];
    float scale;
    char pad60[0x30];
    float x;
    float y;
    float z;
    float w;
};

// TODO: cleanup (shape from jj-link/brawl fn_803144D4)
extern "C" void fn_803144D4(const Data* a, const Data* b, float* outA, float* outB, float scale) {
    float sa = a->scale;
    float sb = b->scale;
    float ta = scale * sa;
    float tb = scale * sb;

    outA[0] = ta * a->x;
    outA[1] = ta * a->y;
    outA[2] = ta * a->z;
    outA[3] = ta * a->w;

    outB[0] = tb * b->x;
    outB[1] = tb * b->y;
    outB[2] = tb * b->z;
    outB[3] = tb * b->w;
}
} // namespace jj_fn_803144D4

// fn_8031574C: body from https://github.com/jj-link/brawl src/havok/fn_8031574C.cpp (namespaced; memory singletons rebound to our names).
#include <havok/hkMotionState.h>

// hk4dGskCalcWorstCaseProjectedVelocity (map name): the relative linear velocity along the normal, and the largest
// normal speed the two bodies' rotations can add (object radius times |angular velocity x normal| per body).
// TODO: clean up: draft (71%): FPR colouring only (the target keeps frsqrte and frsp in separate registers).
extern "C" void fn_803151F4(const hkMotionState& msA, const hkMotionState& msB, const hkVector4& normal,
                            const hkVector4& linearVelocity, const hkVector4* angularVelocity,
                            hkReal& linearVelocityOut, hkReal& angularVelocityOut) {
    hkVector4 armA;
    armA.setCross(angularVelocity[0], normal);
    hkVector4 armB;
    armB.setCross(angularVelocity[1], normal);
    hkReal speedA = msA.m_objectRadius * armA.length3();
    hkReal speedB = msB.m_objectRadius * armB.length3();
    angularVelocityOut = speedA + speedB;
    linearVelocityOut = linearVelocity.dot3(normal);
}

#include <havok/hkThreadMemory.h>

#include <havok/hkAgent1nTrack.h>
#include <havok/hkCdBody.h>
#include <havok/hkStepInfo.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkSphereRepShape.h>

// Input of the continuous GSK point collision (hk4dGskCollidePInput, the name from the map's
// hk4dGskCollPInputInitialize). HYPOTHESIS: the member names; 0x20..0x3F, 0x44..0x4F and the vectors at 0x60/0x70
// are filled by the caller (hk4dGskCollideCalcToi, not decompiled yet).
struct hk4dGskCollidePInput {
    const hkMotionState* m_motionA;   // 0x00
    const hkMotionState* m_motionB;   // 0x04
    hkVector4* m_vertices;            // 0x08 collision spheres of A (thread memory stack)
    int m_numVertices;                // 0x0C
    int m_numVerticesAllocated;       // 0x10
    hkReal m_radiusSum;               // 0x14
    hkReal m_maxAngularMotion;        // 0x18
    hkReal m_invMaxAngularMotion;     // 0x1C
    u8 unk20[0x40 - 0x20];
    const hkStepInfo* m_stepInfo;     // 0x40
    u8 unk44[0x50 - 0x44];
    hkVector4 m_linearTimInfo;        // 0x50
    hkVector4 m_deltaAngleA;          // 0x60
    hkVector4 m_deltaAngleB;          // 0x70
};

// Fills the input of the continuous GSK point collision from the agent3 process input: the motions, the summed
// convex radii, the linear time of impact info, A's collision spheres (on the thread memory stack) and the
// worst case angular motion (and its inverse).
extern "C" void fn_80315378(const hkAgent3ProcessInput& in, hk4dGskCollidePInput& out) {
    const hkCdBody& bodyA = *in.m_bodyA;
    const hkCdBody& bodyB = *in.m_bodyB;
    const hkConvexShape* shapeA = (const hkConvexShape*)bodyA.m_shape;
    const hkMotionState* msA = bodyA.getMotionState();
    const hkConvexShape* shapeB = (const hkConvexShape*)bodyB.m_shape;
    const hkMotionState* msB = bodyB.getMotionState();
    out.m_motionA = msA;
    out.m_motionB = msB;
    hkReal radiusB = shapeB->m_radius;
    hkReal radiusA = shapeA->m_radius;
    out.m_radiusSum = radiusA + radiusB;
    out.m_linearTimInfo = in.m_linearTimInfo;
    out.m_stepInfo = &in.m_input->m_stepInfo;
    hkCollisionSpheresInfo info;
    shapeA->getCollisionSpheresInfo(&info);
    out.m_numVerticesAllocated = info.m_numSpheres;
    out.m_numVertices = info.m_numSpheres;
    out.m_vertices = (hkVector4*)hkThreadMemory::s_instance->allocateStack(info.m_numSpheres * sizeof(hkVector4));
    shapeA->getCollisionSpheres(out.m_vertices);
    hkReal angA = msA->m_objectRadius * out.m_deltaAngleA(3) * out.m_deltaAngleA(3);
    hkReal angB = msB->m_objectRadius * out.m_deltaAngleB(3) * out.m_deltaAngleB(3);
    out.m_maxAngularMotion = angA + angB;
    out.m_invMaxAngularMotion = 1.0f / (1.1920929e-07f + out.m_maxAngularMotion);
}

#include <types.h>
#include <havok/hkMemory.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkArray.h>
namespace jj_fn_8031574C {
struct FnObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(u32 val);
    char pad[0x10 - 4];
    u32 m10;
    char pad2[4];
    u32 m18;
};


// TODO: cleanup (shape from jj-link/brawl fn_8031574C)
extern "C" void fn_8031574C(u32 val) {
    FnObj* obj = ((FnObj*)hkThreadMemory::s_instance);
    obj->m10 = val;
    if (val == obj->m18) {
        obj->v4(val);
    }
}
} // namespace jj_fn_8031574C

// fn_803154E4: body from https://github.com/jj-link/brawl src/havok/fn_803154E4.cpp (namespaced; callee rebound to our C++ name).
#include <types.h>
#include <havok/hkTransform.h>
namespace jj_fn_803154E4 {
#pragma fp_contract on

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    float m[4][4];
} __attribute__((aligned(16)));

struct State {
    int a, b;
    char pad[0x18];
    Vec4 p;
    char pad30[0x70];
    Vec4 q;
    char padb0[0x80];
    Vec4 r;
};

extern "C" void fn_803198C8(State*, Vec4*, Vec4*, Matrix*, Vec4*);
extern "C" const float lbl_805A4650;

// TODO: cleanup (shape from jj-link/brawl fn_803154E4)
extern "C" void fn_803154E4(
    Matrix* a, Matrix* b, Vec4* sa, Vec4* sb, State* s, Vec4* out, Vec4* out2)
{
    Matrix m;
    Vec4 v;
    Vec4 p;

    ((hkTransform*)(&m))->setMulInverseMul(*(const hkTransform*)(a), *(const hkTransform*)(b));
    fn_803198C8(s, sa, sb, &m, &v);

    float x = v.x, y = v.y, z = v.z;
    float ox = z * a->m[2][0] + (x * a->m[0][0] + y * a->m[1][0]);
    float oy = z * a->m[2][1] + (x * a->m[0][1] + y * a->m[1][1]);
    float oz = z * a->m[2][2] + (x * a->m[0][2] + y * a->m[1][2]);
    out->x = ox;
    out->y = oy;
    out->z = oz;
    out->w = lbl_805A4650;

    if (s->a == 1) {
        p = s->p;
    } else if (s->b == 1) {
        float qz, qy, qx;
        qx = s->q.x;
        qy = s->q.y;
        qz = s->q.z;
        float qw = s->q.w;
        float w = v.w;
        float px = w * v.x + qx;
        float py = w * v.y + qy;
        float pz = w * v.z + qz;
        p.w = w * w + qw;
        p.x = px;
        p.y = py;
        p.z = pz;
    } else {
        p = s->r;
    }

    p.x = p.x - v.w * v.x;
    p.y = p.y - v.w * v.y;
    p.z = p.z - v.w * v.z;
    p.w = p.w - v.w * v.w;

    float dz = p.z - m.m[3][2];
    float dy = p.y - m.m[3][1];
    float dx = p.x - m.m[3][0];

    out2->x = dz * m.m[0][2] + (dx * m.m[0][0] + dy * m.m[0][1]);
    out2->y = dz * m.m[1][2] + (dx * m.m[1][0] + dy * m.m[1][1]);
    out2->z = dz * m.m[2][2] + (dx * m.m[2][0] + dy * m.m[2][1]);
    out2->w = lbl_805A4650;

    float ra = sa->w;
    float rb = sb->w;
    out->w = (v.w - ra) - rb;
}
} // namespace jj_fn_803154E4

// TODO: clean up, give variables real names
namespace jj_80313520 {
#pragma fp_contract on

extern float lbl_805A4654;
extern float lbl_805A4658;
extern float lbl_805A465C;
extern float lbl_805A4660;

struct Vec { float x, y, z, w; } __attribute__((aligned(16)));
struct Plane { float value; float unk4; float unk8; float unkC; float tolerance; };
struct Result { char pad[0xc0]; Vec normal; Vec point; Vec unkE0; Vec unkF0; Vec unk100; } __attribute__((aligned(16)));
extern "C" void fn_803130EC(void*, Result*, float);

extern "C" float fn_80313520(void* obj, Plane* plane, Vec* point, float* out, float a, float b, float va, float vb) {
    float one, upper, lower, negTolerance, result, tolerance;
    tolerance = lbl_805A4654 * plane->tolerance;
    lower = lbl_805A4658;
    upper = lbl_805A465C;
    one = lbl_805A4660;
    negTolerance = -tolerance;
    result = a;
    int i = 0;
    do {
        if (va <= plane->value) break;
        float delta = vb - va;
        if (delta > negTolerance) break;
        float t = (plane->value - va) / delta;
        t = t > lower ? t : lower;
        t = t < upper ? t : upper;
        result = a * (one - t) + b * t;
        Result r;
        fn_803130EC(obj, &r, result);
        Vec diff;
        diff.x = point->x - r.point.x;
        diff.y = point->y - r.point.y;
        diff.z = point->z - r.point.z;
        diff.w = point->w - r.point.w;
        float target = plane->value;
        float value = r.normal.w + (r.normal.x * diff.x + r.normal.y * diff.y + r.normal.z * diff.z);
        signed char close = (float)(double)nw4r::ut::Abs(value - target) < tolerance;
        if ((unsigned int)(-close | close) >> 31) break;
        if (value < target) {
            b = result;
            vb = value;
        } else {
            a = result;
            va = value;
        }
        ++i;
    } while (i < 10);
    if (result < *out) *out = result;
    return result;
}

// hk4dGskCollidePointsWithPlane (map name): conservative advancement of A's vertices against the plane over the step.
// HYPOTHESIS: the input fields beyond those named in hk4dGskCollidePInput (0x44 a distance per time, 0x80 the start
// time) and the plane's 0x4 / 0x8 bounds; the vertex w lanes keep each vertex's last distance.
struct PointsInput {
    char pad0[8];
    Vec* vertices;           // 0x08
    int numVertices;         // 0x0C
    char pad10[8];
    float maxAngularMotion;  // 0x18
    float invAngularMotion;  // 0x1C
    char pad20[0x24];
    float maxLinearSpeed;    // 0x44
    char pad48[0x38];
    float startTime;         // 0x80
};

static inline float sqrtInl(float x) { return 1.0f / hkVector4_sqrtInverse(x); }

// TODO: clean up: draft (72.8%) from the asm; the target keeps one fewer vector temp and its sqrt numerator in f0.
extern "C" void fn_80313794(PointsInput* in, Plane* plane, float* out) {
    hk4dGskVertexCollidePointsOutput output;
    float t = in->startTime;
    float tPrev = t;
    for (;;) {
        Result r;
        fn_803130EC(in, &r, t);
        float dt = output.unk0 - t;
        float linTol = dt * in->maxLinearSpeed;
        float newT = output.unk0;
        Vec* v = in->vertices;
        Vec* keep = v;
        for (int i = in->numVertices - 1; i >= 0; i--, v++) {
            Vec d;
            d.x = v->x - r.point.x;
            d.y = v->y - r.point.y;
            d.z = v->z - r.point.z;
            d.w = v->w - r.point.w;
            float dist = r.normal.w + (r.normal.x * d.x + r.normal.y * d.y + r.normal.z * d.z);
            if (dist > linTol + plane->value) {
                continue;
            }
            Vec a;
            a.x = v->x - r.unk100.x;
            a.y = v->y - r.unk100.y;
            a.z = v->z - r.unk100.z;
            a.w = v->w - r.unk100.w;
            Vec c;
            c.x = a.y * r.unkF0.z - a.z * r.unkF0.y;
            c.y = a.z * r.unkF0.x - a.x * r.unkF0.z;
            c.z = a.x * r.unkF0.y - a.y * r.unkF0.x;
            c.w = 0.0f;
            Vec e;
            e.x = c.x - r.unkE0.x;
            e.y = c.y - r.unkE0.y;
            e.z = c.z - r.unkE0.z;
            e.w = c.w - r.unkE0.w;
            float vel = r.normal.x * e.x + r.normal.y * e.y + r.normal.z * e.z;
            if (vel * dt + (dist - plane->value) > in->maxAngularMotion * (0.5f * dt * dt)) {
                continue;
            }
            if (dist < plane->value) {
                output.unk0 = fn_80313520(in, plane, v, out, tPrev, t, v->w, dist);
                continue;
            }
            Vec old = *v;
            *v = *keep;
            keep->x = old.x;
            keep->y = old.y;
            keep->z = old.z;
            keep->w = dist;
            keep++;
            float s0 = 2.0f * (dist - plane->unk4) * in->invAngularMotion;
            if (s0 > dt * dt) {
                continue;
            }
            float s1 = 2.0f * (plane->value - plane->unk4) * in->invAngularMotion;
            float root0 = sqrtInl(s0);
            float step;
            if (vel >= 0.0f) {
                step = 2.0f * (vel * in->invAngularMotion) + root0;
            } else {
                step = -vel * in->invAngularMotion;
                if (step <= root0) {
                    step = root0;
                }
            }
            if (step > dt) {
                continue;
            }
            float next = step + sqrtInl(s1);
            if (next <= plane->unk8) {
                next = plane->unk8;
            }
            next = t + next;
            if (newT >= next) {
                newT = next;
            }
        }
        if (t > output.unk0 || (t == newT && t >= output.unk0)) {
            break;
        }
        tPrev = t;
        t = newT;
    }
}
}

// hk4dGskCalcPointVelocityAssumingAngularVelError (map name): the speed at which point closes along normal at time,
// from the relative linear velocity and both bodies' angular velocities; the angular part is scaled by 1.2 in the
// pessimistic direction (multiplied when it closes, divided when it separates).
// HYPOTHESIS: the parameter names and meaning (behaviour only).
// TODO: clean up: draft (76.5%): register allocation and scheduling only (the target keeps 9 FPRs, this 10).
extern "C" hkReal fn_80313C90(hkReal time, const hkMotionState& msA, const hkMotionState& msB, const hkVector4& point,
                              const hkVector4& normal, const hkVector4& linearVelocity,
                              const hkVector4* angularVelocity) {
    hkVector4 negLinear;
    negLinear.setNeg4(linearVelocity);
    hkReal velocity;
    {
        hkVector4 comA;
        const hkSweptTransform& st = msA.m_sweptTransform;
        comA.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1,
                             st.m_centerOfMass1.w * (time - st.m_centerOfMass0.w));
        hkVector4 armA;
        armA.setSub4(point, comA);
        hkVector4 velA;
        velA.setCross(angularVelocity[0], armA);
        hkReal projA = velA.dot3(normal);
        velocity = negLinear.dot3(normal);
        if (projA <= 0.0f) {
            velocity += 1.2f * projA;
        } else {
            velocity += projA / 1.2f;
        }
    }
    {
        hkVector4 comB;
        const hkSweptTransform& st = msB.m_sweptTransform;
        comB.setInterpolate4(st.m_centerOfMass0, st.m_centerOfMass1,
                             st.m_centerOfMass1.w * (time - st.m_centerOfMass0.w));
        hkVector4 armB;
        armB.setSub4(point, comB);
        hkVector4 velB;
        velB.setCross(angularVelocity[1], armB);
        hkReal projB = velB.dot3(normal);
        if (projB >= 0.0f) {
            velocity -= 1.2f * projB;
        } else {
            velocity -= projB / 1.2f;
        }
    }
    return velocity;
}
