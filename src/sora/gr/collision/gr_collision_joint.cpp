#include <revolution/GX/GXTypes.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_joint.h>
#include <gr/collision/gr_collision_test_types.h>
#include <gr/ground.h>
#include <mt/mt_matrix.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <types.h>
#include <mt/mt_ps_minmax.h>

// HYPOTHESIS: set from grCollisionManager::processUpdate (the debug-check flag of the task).
extern bool lbl_805A0358;

// The lines of a collision are 18 bytes apart (grCollisionLine pads itself to 20), so they are walked through this view.
struct grCollLineSlot {
    short m_unk0;
    short m_unk2;
    short m_unk4;
    short m_unk6;
    u8 m_unk8;
    u8 m_unk9;
    short m_unkA;
    short m_unkC;
    short m_unkE;
    short m_unk10;
};
static_assert(sizeof(grCollLineSlot) == 18, "Class is wrong size!");

static inline grCollisionLine* lineAt(grCollisionLine* lines, int index) {
    return (grCollisionLine*)((grCollLineSlot*)lines + index);
}

u8 grCollisionJoint::getCollisionId() {
    return m_collision->m_index;
}

grCollisionLine* grCollisionJoint::getLine(u32 index) {
    return lineAt(lineAt(m_lines, m_lineStart), index);
}

grCollisionJoint::grCollisionJoint(grCollision* collision, grCollData::JointData* data) {
    m_0x48 = 0;
    m_0x54_7 = false;
    m_0x54_6 = true;
    m_0x54_5 = false;
    m_0x54_3 = false;
    m_0x54_2 = false;
    m_0x55_6 = true;
    m_0x55_5 = true;
    m_0x55_4 = false;
    m_0x55_3 = false;
    m_0x55_1 = false;
    m_0x56_7 = false;
    m_matrix = NULL;
    m_0x54_0 = !(data->m_flags & 1);
    m_0x55_3 = (data->m_flags >> 2) & 1;
    m_0x55_2 = (data->m_flags >> 1) & 1;
    m_0x52 = 0;
    m_0x54_4 = m_0x54_6;
    m_0x55_7 = m_0x54_0;
    m_vtxDatas = collision->m_vtxDatas;
    m_vtxPositions = collision->m_vtxPositions;
    m_collision = collision;
    m_lines = collision->m_lines;
    m_unk40 = m_vtxDatas + data->m_lineStart;
    m_unk44 = m_vtxPositions + 2 * data->m_lineStart;
    m_lineStart = data->m_lineStart;
    m_lineLen = data->m_lineLen;
    m_unk4 = data->m_unk4;
    m_unk6 = data->m_unk6;
    m_unk8 = data->m_unk8;
    m_unkA = data->m_unkA;
    m_unkC = data->m_unkC;
    m_unkE = data->m_unkE;
    // Copy both coordinates of each corner before writing it.
    float minX, minY;
    minY = data->m_aabBox.m_unk2;
    minX = data->m_aabBox.m_unk1;
    m_aabBox.m_unk1 = minX;
    m_aabBox.m_unk2 = minY;
    float maxX, maxY;
    maxY = data->m_aabBox.m_unk4;
    maxX = data->m_aabBox.m_unk3;
    m_aabBox.m_unk3 = maxX;
    m_aabBox.m_unk4 = maxY;
    m_vtxStart = data->m_vtxStart;
    m_vtxLen = data->m_vtxLen;
    m_nodeIndex = data->m_nodeIndex;
    m_ground = NULL;
}

static inline void subtract(Vec2f& lhs, const Vec2f& rhs) {
    lhs.m_x = lhs.m_x - rhs.m_x;
    lhs.m_y = lhs.m_y - rhs.m_y;
}

static inline bool equals(const Vec2f& lhs, const Vec2f& rhs) {
    return lhs.m_x == rhs.m_x && lhs.m_y == rhs.m_y;
}

// Stores the grown boxes in the joint; the joint is flagged as moved unless both boxes are unchanged.
static inline void setBoxes(grCollisionJoint* joint, Vec2f& minCur, Vec2f& maxCur, Vec2f& minPrev, Vec2f& maxPrev) {
    Vec2f margin(1.0f, 1.0f);
    maxCur += margin;
    subtract(minCur, margin);
    maxPrev += margin;
    subtract(minPrev, margin);
    joint->m_aabBox.m_unk1 = minCur.m_x;
    joint->m_aabBox.m_unk2 = minCur.m_y;
    joint->m_aabBox.m_unk3 = maxCur.m_x;
    joint->m_aabBox.m_unk4 = maxCur.m_y;
    joint->m_prevAabBox.m_unk1 = minPrev.m_x;
    joint->m_prevAabBox.m_unk2 = minPrev.m_y;
    joint->m_prevAabBox.m_unk3 = maxPrev.m_x;
    joint->m_prevAabBox.m_unk4 = maxPrev.m_y;
    if (!equals(minCur, minPrev) || !equals(maxCur, maxPrev)) {
        joint->m_0x54_1 = true;
    }
}

// The current position of a vertex and the previous one that follows it, added to the two running boxes.
// BYTES: paired-single asm, see mt/mt_ps_minmax.h.
// lastDiff: scratch register for the previous-maximum difference. updatePosNormal reuses d0 (the target does).
#define grCollJointBoundsAdd(pos, lastDiff) \
    { \
        register const Vec2f* point = pos; \
        asm { \
            psq_l curPair, 0(point), 0, 0; \
            psq_l prevPair, 8(point), 0, 0; \
            ps_sub d0, minC, curPair; \
            ps_sub d1, maxC, curPair; \
            ps_sub d2, minP, prevPair; \
            ps_sel minC, d0, curPair, minC; \
            ps_sub lastDiff, maxP, prevPair; \
            ps_sel maxC, d1, maxC, curPair; \
            ps_sel minP, d2, prevPair, minP; \
            ps_sel maxP, lastDiff, maxP, prevPair; \
            psq_st minC, 0(pMinCur), 0, 0; \
            psq_st maxC, 0(pMaxCur), 0, 0; \
            psq_st minP, 0(pMinPrev), 0, 0; \
            psq_st maxP, 0(pMaxPrev), 0, 0; \
        } \
    }

#define grCollJointBoundsLoad()                                   \
    register Vec2f* pMinCur = &minCur;                            \
    register Vec2f* pMaxCur = &maxCur;                            \
    register Vec2f* pMinPrev = &minPrev;                          \
    register Vec2f* pMaxPrev = &maxPrev;                          \
    register float minC, d0, curPair, maxC, d1, minP, d2, prevPair, maxP, d3; \
    asm {                                                         \
        psq_l minC, 0(pMinCur), 0, 0;                             \
        psq_l maxC, 0(pMaxCur), 0, 0;                             \
        psq_l minP, 0(pMinPrev), 0, 0;                            \
        psq_l maxP, 0(pMaxPrev), 0, 0;                            \
    }

static inline void set2(Vec2f& d, float x, float y) {
    d.m_x = x;
    d.m_y = y;
}

static inline void copy2(Vec2f& d, const Vec3f& s) {
    set2(d, s.m_x, s.m_y);
}

// Transforms a source vertex, placed at depth z, into world space.
static inline void transformVertex(Matrix* matrix, const grCollData::VtxData* src, float z, Vec3f& world) {
    Vec3f local(src->m_pos.m_x, src->m_pos.m_y, z);
    matrix->mulPos(&local, &world);
}

void grCollisionJoint::updatePosNormal(Matrix* matrix) {
    Vec2f* dst;
    u32 count;
    grCollData::VtxData* src;
    u32 i;
    src = m_collision->getSrcVtx(this, 0);
    dst = m_collision->getDstVtx(this, 0);
    count = m_vtxLen;
    Vec2f minCur;
    Vec2f maxCur;
    Vec2f minPrev;
    Vec2f maxPrev;
    Vec3f world;
    float y = src->m_pos.m_y;
    float x = src->m_pos.m_x;
    Vec3f local(x, y, 0.0f);
    matrix->mulPos(&local, &world);
    src++;
    dst[1] = dst[0];
    copy2(dst[0], world);
    minCur = maxCur = *dst++;
    minPrev = maxPrev = *dst++;
    i = 1;
    if (i < count) {
        float z = 0.0f;
        grCollJointBoundsLoad();
        for (; i < count; i++, dst += 2) {
            Vec3f world;
            transformVertex(matrix, src, z, world);
            src++;
            dst[1] = dst[0];
            copy2(dst[0], world);
            grCollJointBoundsAdd(dst, d0);
        }
    }
    setBoxes(this, minCur, maxCur, minPrev, maxPrev);
}

// Each vertex starts with identical current and previous positions. Both boxes use the same extrema.
void grCollisionJoint::updatePosInit(Matrix* matrix) {
    u32 count;
    grCollData::VtxData* src;
    Vec2f* dst;
    u32 i;
    src = m_collision->getSrcVtx(this, 0);
    dst = m_collision->getDstVtx(this, 0);
    count = m_vtxLen;
    Vec2f min;
    Vec2f max;
    if (count != 0) {
        Vec3f world;
        float y = src->m_pos.m_y;
        float x = src->m_pos.m_x;
        Vec3f local(x, y, 0.0f);
        matrix->mulPos(&local, &world);
        copy2(*dst++, world);
        dst[0] = dst[-1];
        src++;
        dst++;
        max = dst[-2];
        min = dst[-2];
    }
    i = 1;
    if (i < count) {
        register Vec2f* lo = &min;
        register Vec2f* hi = &max;
        float z = 0.0f;
        register float loPair, hiPair;
        asm {
            psq_l loPair, 0(lo), 0, 0
            psq_l hiPair, 0(hi), 0, 0
        }
        for (; i < count; src++, i++, dst++) {
            Vec3f world;
            transformVertex(matrix, src, z, world);
            copy2(*dst++, world);
            dst[0] = dst[-1];
            register const Vec2f* point = dst - 1;
            register float loDiff, pointPair, hiDiff;
            asm {
                psq_l pointPair, 0(point), 0, 0
                ps_sub loDiff, loPair, pointPair
                ps_sub hiDiff, hiPair, pointPair
                ps_sel loPair, loDiff, pointPair, loPair
                ps_sel hiPair, hiDiff, hiPair, pointPair
                psq_st loPair, 0(lo), 0, 0
                psq_st hiPair, 0(hi), 0, 0
            }
        }
    }
    min.m_x -= 1.0f;
    min.m_y -= 1.0f;
    max.m_x += 1.0f;
    max.m_y += 1.0f;
    m_aabBox.m_unk1 = min.m_x;
    m_aabBox.m_unk2 = min.m_y;
    m_aabBox.m_unk3 = max.m_x;
    m_aabBox.m_unk4 = max.m_y;
    m_prevAabBox.m_unk1 = min.m_x;
    m_prevAabBox.m_unk2 = min.m_y;
    m_prevAabBox.m_unk3 = max.m_x;
    m_prevAabBox.m_unk4 = max.m_y;
    m_0x54_1 = true;
}

void grCollisionJoint::updateAABB() {
    Vec2f* pos = m_collision->getDstVtx(this, 0);
    u32 count = m_vtxLen;
    Vec2f minCur;
    Vec2f maxCur;
    Vec2f minPrev;
    Vec2f maxPrev;
    minCur = maxCur = pos[0];
    minPrev = maxPrev = pos[1];
    pos += 2;
    u32 i = 1;
    if (i < count) {
        grCollJointBoundsLoad();
        for (; i < count; i++, pos += 2) {
            grCollJointBoundsAdd(pos, d3);
        }
    }
    setBoxes(this, minCur, maxCur, minPrev, maxPrev);
}

void grCollisionJoint::updatePos(bool init) {
    if (m_0x55_5) {
        Matrix matrix(true);
        getWorldMatrix(&matrix);
        if (init || !m_0x54_7) {
            updatePosInit(&matrix);
            m_0x54_7 = true;
        } else {
            updatePosNormal(&matrix);
        }
        if (lbl_805A0358) {
            float scaleSq = matrix.m[0][0] * matrix.m[0][0] + matrix.m[1][0] * matrix.m[1][0] + matrix.m[2][0] * matrix.m[2][0] +
                            (matrix.m[0][1] * matrix.m[0][1] + matrix.m[1][1] * matrix.m[1][1] + matrix.m[2][1] * matrix.m[2][1]);
            bool degenerate = scaleSq < 0.8f;
            if (degenerate) {
                m_0x54_4 = false;
                m_0x54_7 = false;
            }
        }
    } else {
        updateAABB();
    }
}

void grCollisionJoint::clearVLink() {
    m_0x55_0 = false;
    u32 lineLen = m_lineLen;
    for (u32 i = 0; i < lineLen; i++) {
        grCollLineSlot* line = (grCollLineSlot*)m_lines + m_lineStart + i;
        line->m_unkA = -1;
        line->m_unkC = -1;
        line->m_unk8 = 0;
        line->m_unk9 = 0;
    }
}

void grCollisionJoint::updateStatus() {
    if (this == NULL) {
        return;
    }
    if (m_0x54_5) {
        m_0x54_6 = true;
        m_0x54_5 = false;
    }
    m_0x54_4 = m_0x54_6;
    m_0x55_7 = m_0x54_0;
    if (m_0x56_7 == 1) {
        return;
    }
    m_0x54_1 = false;
    if (m_ground == NULL) {
        return;
    }
    if (m_ground->m_isEnableCollisionStatus) {
        m_0x54_6 = m_0x54_4 = true;
    } else {
        m_0x54_6 = m_0x54_4 = m_0x54_7 = false;
    }
    m_0x54_4 = m_0x54_6;
}

void grCollisionJoint::getWorldMatrix(Matrix* out) const {
    if (m_0x54_3 == 1 && m_matrix != NULL) {
        *out = *m_matrix;
        return;
    }
    bool found = false;
    if (m_ground != NULL && m_ground->isEnableCalcCollision()) {
        nw4r::g3d::ScnMdl* model = m_ground->m_sceneModels[_0x4E];
        if (m_nodeIndex != 0xFFFF) {
            found = model->GetScnMtxPos(out, nw4r::g3d::ScnObj::MTX_WORLD, m_nodeIndex);
        }
    }
    if (!found) {
        out->setIdentity();
    }
}

void grCollisionJoint::getSegment(u16 index, grCollSegmentEx* out) {
    m_collision->getSegment(out, getLine(index), 0);
}
