#include <types.h>
// BYTES: create_new_seg2 (fn_800685A4) scales with the inline paired-single Vec3f::operator*.
#define MT_VEC3F_MUL_INLINE
#include <mt/mt_vector.h>
#include <nw4r/math/math_arithmetic.h>
#include <mt/mt_matrix.h>
#include <nw4r/ut/ut_Color.h>
#include <revolution/GX/GXVert.h>

struct ecMgr {
    void endEffect(u32 arg0);
};

extern ecMgr* g_ecMgr;
extern f32 lbl_805A1998;
extern "C" void fn_80065C98(struct ecTrace* p1);
extern const f32 lbl_805A1990;
extern const f32 lbl_805A1994;
// HYPOTHESIS: DOL helpers (map: unnamed). fn_800613B8 builds a node's world matrix from a model, a node index and an
// extra scale/rotation/translation; fn_8003ECA0 sets a matrix to a rotation by Euler angles.
extern "C" void fn_800613B8(Matrix* out, u32 model, u16 node, const Vec3f* scale, const Vec3f* rot,
                            const Vec3f* trans);
extern "C" void fn_8003ECA0(Matrix* mtx, float x, float y, float z);

// HYPOTHESIS: an element of the trace's 0x18-byte per-point array (unk0). fn_80065C98 allocates it with new[] and an
// empty constructor; it has no destructor, so delete[] frees the block behind the array header without a destroy call.
struct ecTracePoint {
    u8 _0[0x18];
    ecTracePoint() {}
};

// HYPOTHESIS: one trace segment, a pair of points.
struct tag_TraceBuf {
    Vec3f a;
    Vec3f b;
};

struct ecTrace {
    ecTracePoint* unk0;
    Vec3f* unk4; // HYPOTHESIS: the 0xC-byte elements of the second per-point array (empty constructor, no destructor)
    u16 unk8;
    u16 unkA;
    u16 unkC; // HYPOTHESIS: index of the newest point
    u8 unkE;
    u8 unkF;
    u32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C[0x10];
    u32 unk2C;
    union { s32 unk30; GXColor unk30Color; }; // HYPOTHESIS: trace colors
    union { s32 unk34; GXColor unk34Color; };
    union { s32 unk38; GXColor unk38Color; };
    union { s32 unk3C; GXColor unk3CColor; };
    s32 unk40;
    u32 unk44;
    u16 unk48;
    u16 unk4A;
    Vec3f unk4C;
    Vec3f unk58;
    Vec3f unk64;
    s8 unk70; // HYPOTHESIS: also the number of sides of the tube draw_tube builds (read unsigned there)
    u8 unk71[0x3];
    f32 unk74; // HYPOTHESIS: texture width of the tube (split evenly between the sides)
    f32 unk78;
    u32 unk7C;
    u32 unk80;

    ecTrace(u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6);
    ecTrace(u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6, u32 p7);
    ~ecTrace();
    void end(u32 p1, u32 p2);
    void pause(bool paused);
    bool update_just();
    inline void endInline(u32 p1, u32 p2) {
        f32 ratio;

        if (unkF == 0) {
            if (p2 == 0) {
                unkF = 1;
                if (p1 == 0) {
                    ratio = lbl_805A1998;
                } else {
                    ratio = lbl_805A1998 / (f32) p1;
                }
                unk78 = ratio;
                return;
            }
            unk7C = p2;
            unk80 = p1;
            return;
        }
        if (unkF == 1) {
            if (p1 == 0) {
                ratio = lbl_805A1998;
            } else {
                ratio = lbl_805A1998 / (f32) p1;
            }
            unk78 = ratio;
        }
    }
    void update_odd(f32 p1);
    void set_vtx(const Vec3f* pos1, const Vec3f* pos2, f32 frame, f32 len, f32 texV0, f32 texV1);
    void make_vtx(tag_TraceBuf* a, tag_TraceBuf* b, f32* angle, s32 div, f32 frame, f32 len);
    // HYPOTHESIS: parameter roles from the register use (positions: one per division, local: the two tube points
    // around the origin, angles: start and end x/y/z rotations).
    void make_vtx_tube(const Vec3f* positions, const Vec3f* local, u32 div, Vec3f* origin, const Vec3f* rotations,
                       f32 frame, f32 texV0, f32 texV1, f32 len);
    // HYPOTHESIS: parameter roles from the register use; draws one side of the tube from the point at index backwards.
    void draw_tube(const f32* angles, const Vec3f* rotations, s32 side, const Vec3f* positions, s32 index, s32 count,
                   f32 frame, f32 len);
    // HYPOTHESIS: the shared point update of update_just and update_odd.
    inline void setPoint(s32 idx) {
        Vec3f* p4;
        ecTracePoint* pt = &unk0[idx];
        Vec3f scale(lbl_805A1994, lbl_805A1994, lbl_805A1994);
        Vec3f rot(lbl_805A1990, lbl_805A1990, lbl_805A1990);
        Vec3f trans(lbl_805A1990, lbl_805A1990, lbl_805A1990);
        Matrix mtx(true);
        fn_800613B8(&mtx, unk44, unk48, &scale, &rot, &trans);
        PSMTXMultVec(mtx.m, (const Vec*) &unk4C, (Vec*) pt);
        p4 = unk4;
        if (p4 != NULL) {
            Vec3f angles;
            mtx.getRotate(&angles);
            Matrix rmtx(true);
            fn_8003ECA0(&rmtx, angles.m_x, angles.m_y, angles.m_z);
            rmtx.mulPos(&unk64, &p4[idx]);
        }
        fn_800613B8(&mtx, unk44, unk4A, &scale, &rot, &trans);
        PSMTXMultVec(mtx.m, (const Vec*) &unk58, (Vec*) ((u8*) pt + 0xC));
    }
};

void ecTrace::pause(bool paused) {
    if (paused) {
        unkE |= 0x10;
    } else {
        unkE &= ~0x10;
    }
}

// HYPOTHESIS: end is an inline member in the original's header; update_just has it inlined.
void ecTrace::end(u32 p1, u32 p2) {
    endInline(p1, p2);
}

ecTrace::~ecTrace() {
    if (unk0 != NULL) {
        delete[] unk0;
        unk0 = NULL;
    }
    if (unk4 != NULL) {
        delete[] unk4;
        unk4 = NULL;
    }
    g_ecMgr->endEffect(unk2C);
}

ecTrace::ecTrace(u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6) {
    unk30 = -1;
    unk34 = -1;
    unk38 = -1;
    unk3C = -1;
    unk40 = 0;
    unk8 = p1 + 1;
    unk70 = (s8) p5;
    fn_80065C98(this);
    unkE |= 1;
    if (p6 != 0) {
        unkE |= 2;
    }
    unk44 = p2;
    unk48 = (s16) p3;
    unk4A = (s16) p4;
}

// TODO: clean up - p2 is dereferenced (lwz 0(r5)) although the map signature says u32; find the real pointee type
ecTrace::ecTrace(u32 p1, u32 p2, u32 p3, u32 p4, u32 p5, u32 p6, u32 p7) {
    unk30 = -1;
    unk34 = -1;
    unk38 = -1;
    unk3C = -1;
    unk40 = 0;
    unk8 = p1 + 1;
    unk70 = (s8) p6;
    fn_80065C98(this);
    if (p7 != 0) {
        unkE |= 2;
    }
    u32 value = *(u32*) p2;
    unk44 = p3;
    unk40 = value;
    unk48 = (s16) p4;
    unk4A = (s16) p5;
}

bool ecTrace::update_just() {
    s32 last = unk8 - 1;
    if (!(unkE & 0x10)) {
        if (unkA < last) {
            unkA++;
        }
        if (unk0 != NULL) {
            unkC++;
            if (unkC >= unk8) {
                unkC = 0;
            }
            setPoint(unkC);
        }
        unk18 = lbl_805A1990;
        unkE &= ~4;
    }
    unk10++;
    if (unkF == 0) {
        if (unk7C != 0 && --unk7C == 0) {
            endInline(unk80, 0);
        }
    } else if (unkF == 1) {
        if ((unk14 += unk78) <= lbl_805A1990) {
            return false;
        }
    }
    return true;
}

void ecTrace::update_odd(f32 p1) {
    if (!(unkE & 0x10)) {
        if (unk0 != NULL) {
            s32 idx = unkC + 1;
            if (idx >= unk8) {
                idx = 0;
            }
            setPoint(idx);
        }
        unk18 += p1;
        unkE |= 4;
    }
}

// TODO: clean up, give variables real names
extern "C" void fn_80065BF8(void) {}

extern "C" void fn_80065E60(void) {}

// TODO: clean up, give variables real names
namespace jj_80067B24 {
typedef ::Vec3f Vec3;

typedef ::tag_TraceBuf Seg;

extern "C" void fn_800685A4(Seg* out, Seg* a, Seg* b, f32* tol);

extern "C" void fn_80067B24(Vec3* arg0, Seg* arg1, Seg* arg2, f32* arg3, s32 arg4) {
    Seg buf[15];

    if (arg4 != 0) {
        s32 idx = -1;
        switch (arg4) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            break;
        case 1:
            fn_800685A4(&buf[0], arg1, arg2, arg3);
            idx = 0;
            break;
        case 3:
            fn_800685A4(&buf[1], arg1, arg2, arg3);
            fn_800685A4(&buf[0], arg1, &buf[1], 0);
            fn_800685A4(&buf[2], &buf[1], arg2, 0);
            idx = 2;
            break;
        case 7:
            fn_800685A4(&buf[3], arg1, arg2, arg3);
            fn_800685A4(&buf[1], arg1, &buf[3], 0);
            fn_800685A4(&buf[0], arg1, &buf[1], 0);
            fn_800685A4(&buf[2], &buf[1], &buf[3], 0);
            fn_800685A4(&buf[5], &buf[3], arg2, 0);
            fn_800685A4(&buf[4], &buf[3], &buf[5], 0);
            fn_800685A4(&buf[6], &buf[5], arg2, 0);
            idx = 6;
            break;
        case 15:
            fn_800685A4(&buf[7], arg1, arg2, arg3);
            fn_800685A4(&buf[3], arg1, &buf[7], 0);
            fn_800685A4(&buf[11], &buf[7], arg2, 0);
            fn_800685A4(&buf[1], arg1, &buf[3], 0);
            fn_800685A4(&buf[0], arg1, &buf[1], 0);
            fn_800685A4(&buf[2], &buf[1], &buf[3], 0);
            fn_800685A4(&buf[5], &buf[3], &buf[7], 0);
            fn_800685A4(&buf[4], &buf[3], &buf[5], 0);
            fn_800685A4(&buf[6], &buf[5], &buf[7], 0);
            fn_800685A4(&buf[13], &buf[11], arg2, 0);
            fn_800685A4(&buf[14], &buf[13], arg2, 0);
            fn_800685A4(&buf[12], &buf[11], &buf[13], 0);
            fn_800685A4(&buf[9], &buf[7], &buf[11], 0);
            fn_800685A4(&buf[8], &buf[7], &buf[9], 0);
            fn_800685A4(&buf[10], &buf[9], &buf[11], 0);
            idx = 14;
            break;
        }

        {
            Seg* src = &buf[idx];
            Vec3* dst = &arg0[idx];
            for (u32 i = idx; (s32)i >= 0; i--) {
                dst->m_x = src->a.m_x;
                dst->m_y = src->a.m_y;
                dst->m_z = src->a.m_z;
                dst--;
                src--;
            }
        }
    }
}
}

void ecTrace::make_vtx(tag_TraceBuf* a, tag_TraceBuf* b, f32* angle, s32 div, f32 frame, f32 len) {
    tag_TraceBuf buf[15];
    f32 span = 1.0f;
    s32 i;
    tag_TraceBuf* p;

    if (frame < 0.0f) {
        span = 1.0f + frame;
        frame = 0.0f;
    } else if (frame > len - 1.0f) {
        if (frame > len) {
            frame = len;
        }
        span = len - frame;
    }
    set_vtx(&a->a, &a->b, frame, len, 0.0f, 1.0f);
    if (div != 0) {
        switch (div) {
        case 1:
            jj_80067B24::fn_800685A4(&buf[0], a, b, angle);
            set_vtx(&buf[0].a, &buf[0].b, frame + 0.5f * span, len, 0.0f, 1.0f);
            break;
        case 3:
            jj_80067B24::fn_800685A4(&buf[1], a, b, angle);
            jj_80067B24::fn_800685A4(&buf[0], a, &buf[1], 0);
            jj_80067B24::fn_800685A4(&buf[2], &buf[1], b, 0);
            p = buf;
            for (i = 0; i < 3; i++, p++) {
                set_vtx(&p->a, &p->b, frame + span * (f32) (i + 1) / 4.0f, len, 0.0f, 1.0f);
            }
            break;
        case 7:
            jj_80067B24::fn_800685A4(&buf[3], a, b, angle);
            jj_80067B24::fn_800685A4(&buf[1], a, &buf[3], 0);
            jj_80067B24::fn_800685A4(&buf[0], a, &buf[1], 0);
            jj_80067B24::fn_800685A4(&buf[2], &buf[1], &buf[3], 0);
            jj_80067B24::fn_800685A4(&buf[5], &buf[3], b, 0);
            jj_80067B24::fn_800685A4(&buf[4], &buf[3], &buf[5], 0);
            jj_80067B24::fn_800685A4(&buf[6], &buf[5], b, 0);
            p = buf;
            for (i = 0; i < 7; i++, p++) {
                set_vtx(&p->a, &p->b, frame + span * (f32) (i + 1) / 8.0f, len, 0.0f, 1.0f);
            }
            break;
        case 15:
            jj_80067B24::fn_800685A4(&buf[7], a, b, angle);
            jj_80067B24::fn_800685A4(&buf[3], a, &buf[7], 0);
            jj_80067B24::fn_800685A4(&buf[11], &buf[7], b, 0);
            jj_80067B24::fn_800685A4(&buf[1], a, &buf[3], 0);
            jj_80067B24::fn_800685A4(&buf[0], a, &buf[1], 0);
            jj_80067B24::fn_800685A4(&buf[2], &buf[1], &buf[3], 0);
            jj_80067B24::fn_800685A4(&buf[5], &buf[3], &buf[7], 0);
            jj_80067B24::fn_800685A4(&buf[4], &buf[3], &buf[5], 0);
            jj_80067B24::fn_800685A4(&buf[6], &buf[5], &buf[7], 0);
            jj_80067B24::fn_800685A4(&buf[13], &buf[11], b, 0);
            jj_80067B24::fn_800685A4(&buf[14], &buf[13], b, 0);
            jj_80067B24::fn_800685A4(&buf[12], &buf[11], &buf[13], 0);
            jj_80067B24::fn_800685A4(&buf[9], &buf[7], &buf[11], 0);
            jj_80067B24::fn_800685A4(&buf[8], &buf[7], &buf[9], 0);
            jj_80067B24::fn_800685A4(&buf[10], &buf[9], &buf[11], 0);
            p = buf;
            for (i = 0; i < 15; i++, p++) {
                set_vtx(&p->a, &p->b, frame + span * (f32) (i + 1) / 16.0f, len, 0.0f, 1.0f);
            }
            break;
        }
    }
}

// HYPOTHESIS: Matrix::rotX (map name; unnamed in symbols.txt).
extern "C" void fn_8003EA9C(Matrix* mtx, float angle);

void ecTrace::make_vtx_tube(const Vec3f* positions, const Vec3f* local, u32 div, Vec3f* origin, const Vec3f* rotations,
                            f32 frame, f32 texV0, f32 texV1, f32 len) {
    tag_TraceBuf buf[15];
    f32 span = 1.0f;

    if (frame < 0.0f) {
        span = 1.0f + frame;
        frame = 0.0f;
    } else if (frame > len - 1.0f) {
        if (frame > len) {
            frame = len;
        }
        span = len - frame;
    }
    Matrix mtx(true);
    mtx.setRotateY(rotations[0].m_y);
    fn_8003EA9C(&mtx, rotations[0].m_x);
    mtx.rotY(rotations[0].m_z);
    Vec3f p0;
    Vec3f p1;
    mtx.mulPos(&local[0], &p0);
    mtx.mulPos(&local[1], &p1);
    set_vtx(&(p0 + *origin), &(p1 + *origin), frame, len, texV0, texV1);
    if (div != 0 && div <= 15) {
        f32 step = 1.0f / (f32)(div + 1);
        Vec3f from = rotations[0];
        Vec3f to = rotations[1];
        // Each start angle half a turn or more away from its end angle is wrapped by a full turn (short way round).
        Vec3f diff = from - to;
        if (__fabs(diff.m_x) >= 3.1415927f) {
            if (from.m_x < to.m_x) {
                from.m_x += 6.2831855f;
            } else {
                from.m_x -= 6.2831855f;
            }
        }
        if (__fabs(diff.m_y) >= 3.1415927f) {
            if (from.m_y < to.m_y) {
                from.m_y += 6.2831855f;
            } else {
                from.m_y -= 6.2831855f;
            }
        }
        if (__fabs(diff.m_z) >= 3.1415927f) {
            if (from.m_z < to.m_z) {
                from.m_z += 6.2831855f;
            } else {
                from.m_z -= 6.2831855f;
            }
        }
        f32 fromX = from.m_x;
        f32 fromY = from.m_y;
        f32 fromZ = from.m_z;
        f32 toX = to.m_x;
        f32 toY = to.m_y;
        f32 toZ = to.m_z;
        tag_TraceBuf* p = buf;
        for (u32 i = 0; i < div; i++) {
            f32 t = step * (span * (f32)(s32)(i + 1));
            f32 u = 1.0f - t;
            mtx.setTrans(positions[i].m_x, positions[i].m_y, positions[i].m_z);
            mtx.rotY(fromY * u + toY * t);
            fn_8003EA9C(&mtx, fromX * u + toX * t);
            mtx.rotY(fromZ * u + toZ * t);
            mtx.mulPos(&local[0], &p->a);
            mtx.mulPos(&local[1], &p->b);
            set_vtx(&p->a, &p->b, frame + t, len, texV0, texV1);
            p++;
        }
    }
}

void ecTrace::set_vtx(const Vec3f* pos1, const Vec3f* pos2, f32 frame, f32 len, f32 texV0, f32 texV1) {
    f32 rate = 1.0f - frame / len;
    nw4r::ut::Color color;
    f32 z1 = pos1->m_z;
    f32 z2 = pos2->m_z;
    if (unkE & 8) {
        z1 *= 0.07f;
        z2 *= 0.07f;
    }
    GXPosition3f32(pos1->m_x, pos1->m_y, z1);
    color.r = (unk30Color.r * rate + unk34Color.r * (1.0f - rate)) * unk14;
    color.g = (unk30Color.g * rate + unk34Color.g * (1.0f - rate)) * unk14;
    color.b = (unk30Color.b * rate + unk34Color.b * (1.0f - rate)) * unk14;
    color.a = (unk30Color.a * rate + unk34Color.a * (1.0f - rate)) * unk14;
    GXColor1u32(color);
    GXTexCoord2f32(rate, texV1);
    GXPosition3f32(pos2->m_x, pos2->m_y, z2);
    color.r = (unk38Color.r * rate + unk3CColor.r * (1.0f - rate)) * unk14;
    color.g = (unk38Color.g * rate + unk3CColor.g * (1.0f - rate)) * unk14;
    color.b = (unk38Color.b * rate + unk3CColor.b * (1.0f - rate)) * unk14;
    color.a = (unk38Color.a * rate + unk3CColor.a * (1.0f - rate)) * unk14;
    GXColor1u32(color);
    GXTexCoord2f32(rate, texV0);
}

// HYPOTHESIS: the inline vector length of this unit (0 below FLT_MIN, else lengthSq * rsqrtf(lengthSq)).
static inline float traceLength(const Vec3f& v) {
    float lengthSquared = v.m_x * v.m_x + v.m_y * v.m_y + v.m_z * v.m_z;
    if ((float)__fabs(lengthSquared) <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

// Map name: tag_TraceBuf::create_new_seg2 (out is the new segment). Builds the segment halfway between a and b: their
// midpoints, pushed out along the halfway direction onto the arc that bends a's direction into b's. angle is the
// angle between the two directions when the caller knows it (NULL: computed here).
extern "C" void fn_800685A4(tag_TraceBuf* out, tag_TraceBuf* a, tag_TraceBuf* b, f32* angle) {
    Vec3f dirA = a->b - a->a;
    Vec3f dirB = b->b - b->a;
    float theta;
    if (angle != NULL) {
        theta = *angle;
    } else {
        theta = 0.0f;
        float lengthProduct = (dirA.m_x * dirA.m_x + dirA.m_y * dirA.m_y + dirA.m_z * dirA.m_z) *
                              (dirB.m_x * dirB.m_x + dirB.m_y * dirB.m_y + dirB.m_z * dirB.m_z);
        if (lengthProduct != 0.0f) {
            float dot = dirA.m_x * dirB.m_x + dirA.m_y * dirB.m_y + dirA.m_z * dirB.m_z;
            float cosine = dot * rsqrtf(lengthProduct);
            cosine = nw4r::math::FSelect(cosine - -1.0f, cosine, -1.0f);
            cosine = nw4r::math::FSelect(cosine - 1.0f, 1.0f, cosine);
            theta = acos(cosine);
        }
    }
    float half = theta * 0.5f;
    if (__fabs(half) <= 0.001f) {
        out->a = a->a * 0.5f + b->a * 0.5f;
        out->b = a->b * 0.5f + b->b * 0.5f;
    } else {
        Vec3f dir;
        dirA.slerp(&dirB, &dir, 0.5f);
        dir.normalize();
        float radius = 0.5f * traceLength(b->a - a->a) / (float)sin(half);
        float bulge = radius - radius * (float)cos(half);
        out->a = (a->a + b->a) * 0.5f;
        out->a += dir * bulge;
        radius = 0.5f * traceLength(b->b - a->b) / (float)sin(half);
        bulge = radius - radius * (float)cos(half);
        out->b = (a->b + b->b) * 0.5f;
        out->b += dir * bulge;
    }
}

// Map name: tag_TraceBuf::create_new_seg2_test. create_new_seg2 generalised to the point at rate (0: a, 1: b) instead
// of halfway; renderXlu calls it.
extern "C" void fn_80068A0C(tag_TraceBuf* out, tag_TraceBuf* a, tag_TraceBuf* b, f32* angle, f32 rate) {
    Vec3f dirA = a->b - a->a;
    Vec3f dirB = b->b - b->a;
    float theta;
    if (angle != NULL) {
        theta = *angle;
    } else {
        theta = 0.0f;
        float lengthProduct = (dirA.m_x * dirA.m_x + dirA.m_y * dirA.m_y + dirA.m_z * dirA.m_z) *
                              (dirB.m_x * dirB.m_x + dirB.m_y * dirB.m_y + dirB.m_z * dirB.m_z);
        if (lengthProduct != 0.0f) {
            float dot = dirA.m_x * dirB.m_x + dirA.m_y * dirB.m_y + dirA.m_z * dirB.m_z;
            float cosine = dot * rsqrtf(lengthProduct);
            cosine = nw4r::math::FSelect(cosine - -1.0f, cosine, -1.0f);
            cosine = nw4r::math::FSelect(cosine - 1.0f, 1.0f, cosine);
            theta = acos(cosine);
        }
    }
    float half = theta * (1.0f - rate);
    if (__fabs(half) <= 0.001f) {
        out->a = a->a * (1.0f - rate) + b->a * rate;
        out->b = a->b * (1.0f - rate) + b->b * rate;
    } else {
        Vec3f dir;
        dirA.slerp(&dirB, &dir, rate);
        dir.normalize();
        float radius = rate * traceLength(b->a - a->a) / (float)sin(half);
        float bulge = radius - radius * (float)cos(half);
        out->a = a->a * (1.0f - rate) + b->a * rate;
        out->a += dir * bulge;
        radius = rate * traceLength(b->b - a->b) / (float)sin(half);
        bulge = radius - radius * (float)cos(half);
        out->b = a->b * (1.0f - rate) + b->b * rate;
        out->b += dir * bulge;
    }
}

// HYPOTHESIS: how finely a trace segment is subdivided for its bend angle.
static inline s32 traceTubeDivisions(f32 angle) {
    if (angle < 0.049087387f) {
        return 0;
    } else if (angle < 0.09817477f) {
        return 1;
    } else if (angle < 0.19634955f) {
        return 3;
    } else if (angle < 0.3926991f) {
        return 7;
    }
    return 15;
}

void ecTrace::draw_tube(const f32* angles, const Vec3f* rotations, s32 side, const Vec3f* positions, s32 index, s32 count,
                        f32 frame, f32 len) {
    f32 width = unk74 / (f32)(u8)unk70;
    f32 texV0 = (f32)(side + 1) * width;
    f32 texV1 = width * (f32)side;
    f32 sin0 = sin((f32)side * 3.1415927f * (2.0f / (f32)(u8)unk70));
    f32 cos0 = cos((f32)side * 3.1415927f * (2.0f / (f32)(u8)unk70));
    f32 sin1 = sin((f32)(side + 1) * 3.1415927f * (2.0f / (f32)(u8)unk70));
    f32 cos1 = cos((f32)(side + 1) * 3.1415927f * (2.0f / (f32)(u8)unk70));
    Vec3f edge0(sin0, 0.0f, cos0);
    Vec3f edge1(sin1, 0.0f, cos1);
    // HYPOTHESIS: the per-point array holds the trace's segments.
    tag_TraceBuf* seg = (tag_TraceBuf*)&unk0[index];
    tag_TraceBuf local;
    s32 i;
    for (i = 0; index >= 0 && i < count; i++) {
        f32 segLen = traceLength(seg->b - seg->a);
        local.a = edge0 * segLen;
        local.b = edge1 * segLen;
        s32 div = traceTubeDivisions(*angles);
        make_vtx_tube(positions, &local.a, div, &seg->a, rotations, (f32)i + frame, texV0, texV1, len);
        rotations++;
        seg--;
        index--;
        positions += div;
        angles++;
    }
    if (index < 0) {
        seg = (tag_TraceBuf*)&unk0[unk8 - 1];
        for (; i < count; i++) {
            f32 segLen = traceLength(seg->b - seg->a);
            local.a = edge0 * segLen;
            local.b = edge1 * segLen;
            s32 div = traceTubeDivisions(*angles);
            make_vtx_tube(positions, &local.a, div, &seg->a, rotations, (f32)i + frame, texV0, texV1, len);
            rotations++;
            seg--;
            positions += div;
            angles++;
        }
    }
}

// TODO: clean up, give variables real names
namespace jj_80065C98 {
class ecMgr;
extern "C" ecMgr* g_ecMgr;

extern "C" void* __nwa__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* __construct_new_array(void*, void (*)(), void*, unsigned long, int);
extern "C" void __dla__FPv(void*);
extern "C" int fn_8005F79C(ecMgr*);
extern "C" void fn_80065E60();
extern "C" void fn_80065BF8();

extern "C" const float lbl_805A1990;
extern "C" const float lbl_805A1994;

struct Vec3f {
    float x, y, z;

    Vec3f(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct Obj {
    void* unk0;
    void* unk4;
    unsigned short unk8;
    unsigned short unkA;
    unsigned short unkC;
    unsigned char unkE;
    unsigned char unkF;
    unsigned long unk10;
    float unk14;
    float unk18;
    unsigned char pad1C[0x10];
    unsigned long unk2C;
    unsigned char pad30[8];
    int unk38;
    int unk3C;
    unsigned char pad40[0xC];
    Vec3f unk4C;
    Vec3f unk58;
    Vec3f unk64;
    unsigned char unk70;
    unsigned char pad71[3];
    float unk74;
    unsigned char pad78[4];
    unsigned long unk7C;
};

extern "C" int fn_80065C98(Obj* self) {
    self->unk0 = 0;
    self->unk4 = 0;
    if (self->unk8 - 1 >= 2) {
        self->unk0 = __construct_new_array(
            __nwa__FUlQ25Heaps8HeapType(self->unk8 * 0x18 + 0x10, 3),
            fn_80065E60, 0, 0x18, self->unk8);
        if (self->unk70 != 0) {
            self->unk4 = __construct_new_array(
                __nwa__FUlQ25Heaps8HeapType(self->unk8 * 0xC + 0x10, 3),
                fn_80065BF8, 0, 0xC, self->unk8);
            if (self->unk4 == 0) {
                if (self->unk0) {
                    if (self->unk0)
                        __dla__FPv((char*)self->unk0 - 0x10);
                    self->unk0 = 0;
                }
            } else {
                Vec3f v(lbl_805A1990, lbl_805A1990, lbl_805A1994);
                self->unk64 = v;
            }
        }
    }
    self->unkF = 0;
    self->unk10 = 0;
    self->unkE = 0;
    if (fn_8005F79C(g_ecMgr) != 0) {
        self->unkE = self->unkE | 8;
    }
    self->unk38 = -1;
    self->unk3C = -1;
    self->unkA = 0;
    self->unkC = 0;
    self->unk2C = 0;
    ((unsigned char*)self)[0x30] = ((unsigned char*)self)[0x38];
    ((unsigned char*)self)[0x31] = ((unsigned char*)self)[0x39];
    ((unsigned char*)self)[0x32] = ((unsigned char*)self)[0x3A];
    ((unsigned char*)self)[0x33] = ((unsigned char*)self)[0x3B];
    ((unsigned char*)self)[0x34] = ((unsigned char*)self)[0x3C];
    ((unsigned char*)self)[0x35] = ((unsigned char*)self)[0x3D];
    ((unsigned char*)self)[0x36] = ((unsigned char*)self)[0x3E];
    ((unsigned char*)self)[0x37] = ((unsigned char*)self)[0x3F];
    self->unk14 = lbl_805A1994;
    self->unk74 = lbl_805A1994;
    Vec3f z(lbl_805A1990, lbl_805A1990, lbl_805A1990);
    self->unk58 = z;
    self->unk4C = z;
    self->unk7C = 0;
    self->unk18 = lbl_805A1990;
    return 1;
}
}

