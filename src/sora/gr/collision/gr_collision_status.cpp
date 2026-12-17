#include <mt/mt_vector.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_manager.h>
#include <gr/collision/gr_collision_status.h>
#include <gr/collision/gr_collision_test_types.h>
#include <mt/mt_coll2d.h>
#include <nw4r/ut/ut_LinkList.h>
#include <types.h>

typedef nw4r::ut::LinkList<grCollStatus, 0> grCollStatusNodeList;
grCollStatusNodeList lbl_8049E594;
extern grCollisionManager* lbl_805A0360;

// The four attack point flags: the top nibble of the byte at 0x6F.
struct grCollStatusAttackBits {
    u8 m_up : 1;
    u8 m_down : 1;
    u8 m_left : 1;
    u8 m_right : 1;
    u8 : 4;
};

void grCollStatus::setStAir() {
    m_setting = Setting_Air;
    if (!(m_unk6D & 8)) {
        m_touchDown = false;
    }
}

// Puts the status back to its initial state: no touched line, no cliff, the step and cloud flags cleared.
void grCollStatus::resetStatus() {
    m_unk6C = 0;
    m_unk6D = 0;
    m_setting = Setting_Air;
    m_unk9 = 2;
    m_unkA = 2;
    m_unkB = 1;
    m_unkC = 2;
    m_cliffSide = 2;
    m_unk124 = 1;
    m_unk125 = 0;
    m_unk78 = 1.0f;
    m_unk2C = 0.0f;
    m_unk30 = 1.0f;
    m_cliffCheckSides = 0;
    m_attackPointBreakBits = 0;
    m_cliffRangeA.m_y = 0.0f;
    m_cliffRangeA.m_x = 0.0f;
    m_cliffRangeB.m_y = 0.0f;
    m_cliffRangeB.m_x = 0.0f;
    m_cliffRangeEndY = 0.0f;
    m_cliffRangeLen = 0.0f;
    m_cliffDir = 1;
    m_unk6F = 0;
    m_touchBits = 0;
    m_unk72_0 = false;
    m_unk72_1 = false;
    m_cliffStop = false;
    m_missStepR = false;
    m_missStepL = false;
    m_isCloudThrough = false;
    m_isCloudThroughOut = false;
    m_attackPointFlag = false;
    m_isCorrectIgnoreSlope = false;
    m_unk74_0 = false;
    m_isPassableGround = false;
    m_cliffCheckOn = false;
    m_exclusiveLineAttr = 0;
    m_unk6C = 0;
    m_unk6D = 0;
}

void grCollStatus::setStCliff() {
    m_setting = Setting_Cliff;
}

void grCollStatus::setPassableCheck(bool passable) {
    if (passable) {
        m_noPassableCheck = false;
    } else {
        m_noPassableCheck = true;
    }
}

void grCollStatus::clearIgnoreLine() {
    m_collLineWorkArray[9].m_collisionLine = NULL;
    m_collLineWorkArray[9].m_collisionJoint = NULL;
    m_collLineWorkArray[9].m_collision = NULL;
    m_collLineWorkArray[9].m_unkC = 0;
}

void grCollStatus::setAttackPoint(bool up, bool down, bool left, bool right) {
    grCollStatusAttackBits* bits = (grCollStatusAttackBits*)&m_unk6F;
    bits->m_up = up;
    bits->m_down = down;
    bits->m_left = left;
    bits->m_right = right;
}

void grCollStatus::setTouchLineSpeed(Vec2f* speed) {
    float y;
    float x;
    x = speed->m_x;
    y = speed->m_y;
    m_touchLineSpeed.m_x = x;
    m_touchLineSpeed.m_y = y;
}

// The shape corners are copied as plain words.
struct grCollStatusRhombusWords {
    u32 m_words[14];
};

void grCollStatus::getShape(clRhombus2D* out) {
    *(grCollStatusRhombusWords*)out = *(grCollStatusRhombusWords*)((char*)m_currentCollShape + 4);
}

void grCollStatus::getShapePrev(clRhombus2D* out) {
    *(grCollStatusRhombusWords*)out = *(grCollStatusRhombusWords*)((char*)m_prevCollShape + 4);
}

bool grCollStatus::isTouch(TouchId touchId) {
    bool touch = false;
    if (touchId == 0xFF && (m_touchUp == true || m_touchDown == true || m_touchLeft == true || m_touchRight == true
                            || m_touchUpRight == true || m_touchDownRight == true || m_touchUpLeft == true
                            || m_touchDownLeft == true)) {
        touch = true;
    } else {
        switch (touchId) {
        case Touch_Up:
            touch = m_touchUp;
            break;
        case Touch_Down:
            touch = m_touchDown;
            break;
        case Touch_Left:
            touch = m_touchLeft;
            break;
        case Touch_Right:
            touch = m_touchRight;
            break;
        case Touch_Up_Right:
            touch = m_touchUpRight;
            break;
        case Touch_Down_Right:
            touch = m_touchDownRight;
            break;
        case Touch_Up_Left:
            touch = m_touchUpLeft;
            break;
        case Touch_Down_Left:
            touch = m_touchDownLeft;
            break;
        }
    }
    return touch;
}

u32 grCollStatus::getTouchCount() {
    u32 count = 0;
    if (isTouch(Touch_Up) == true) {
        count = 1;
    }
    if (isTouch(Touch_Left) == true) {
        count++;
    }
    if (isTouch(Touch_Right) == true) {
        count++;
    }
    if (isTouch(Touch_Down) == true) {
        count++;
    }
    if (isTouch(Touch_Up_Left) == true) {
        count++;
    }
    if (isTouch(Touch_Down_Left) == true) {
        count++;
    }
    if (isTouch(Touch_Up_Right) == true) {
        count++;
    }
    if (isTouch(Touch_Down_Right) == true) {
        count++;
    }
    return count;
}

void grCollStatus::clearTouchLine(TouchId touchId) {
    grCollisionLineWork* work = &m_collLineWorkArray[touchId];
    work->m_collisionLine = NULL;
    work->m_collisionJoint = NULL;
    work->m_collision = NULL;
    work->m_unkC = 0;
    switch (touchId) {
    case Touch_Up:
        m_touchUp = false;
        break;
    case Touch_Left:
        m_touchLeft = false;
        break;
    case Touch_Right:
        m_touchRight = false;
        break;
    case Touch_Down:
        m_touchDown = false;
        break;
    case Touch_Up_Right:
        m_touchUpRight = false;
        break;
    case Touch_Down_Right:
        m_touchDownRight = false;
        break;
    case Touch_Up_Left:
        m_touchUpLeft = false;
        break;
    case Touch_Down_Left:
        m_touchDownLeft = false;
        break;
    }
}

grCollisionLineWork* grCollStatus::getTouchLineWork(TouchId touchId) {
    return &m_collLineWorkArray[touchId];
}

union grCollStatusLineId {
    u32 m_word;
    struct {
        u16 m_collisionIndex;
        u16 m_lineIndex;
    } m_ids;
};

static inline u32 grCollStatusMakeLineId(grCollision* collision, grCollisionLine* line) {
    grCollStatusLineId id;
    id.m_word = 0xFFFF;
    id.m_ids.m_collisionIndex = collision->m_index;
    id.m_ids.m_lineIndex = collision->getLineIndex(line);
    return id.m_word;
}

static inline u32 grCollStatusMakeNoLineId() {
    grCollStatusLineId id;
    id.m_word = 0xFFFF;
    id.m_ids.m_collisionIndex = 0;
    id.m_ids.m_lineIndex = 0;
    return id.m_word;
}

// HYPOTHESIS: the check of grCollisionLineWork::isValid with the result flag declared first.
static inline bool grCollStatusIsValidWork(const grCollisionLineWork& work) {
    bool hasLineJoint;
    bool valid;
    valid = false;
    hasLineJoint = false;
    if (work.m_collisionLine != NULL && work.m_collisionJoint != NULL) {
        hasLineJoint = true;
    }
    if (hasLineJoint && work.m_collision != NULL) {
        valid = true;
    }
    return valid;
}

// HYPOTHESIS: the material type is read as a plain byte here.
struct grCollStatusLineMaterialView {
    char _0[0x11];
    u8 m_materialType;
};

u32 grCollStatus::getTouchLineId(TouchId touchId) {
    grCollisionLineWork* work = &m_collLineWorkArray[touchId];
    if (grCollStatusIsValidWork(*work)) {
        return grCollStatusMakeLineId(work->m_collision, work->m_collisionLine);
    }
    grCollStatusLineId none;
    none.m_word = 0xFFFF;
    none.m_ids.m_collisionIndex = 0;
    none.m_ids.m_lineIndex = 0;
    return none.m_word;
}

int grCollStatus::getTouchLineMaterialType(TouchId touchId) {
    if (grCollStatusIsValidWork(m_collLineWorkArray[touchId]) && isTouch(touchId) == true) {
        return ((grCollStatusLineMaterialView*)m_collLineWorkArray[touchId].m_collisionLine)->m_materialType;
    }
    return 0;
}

void grCollStatus::setCliffRange(Vec2f* a, Vec2f* b, float len) {
    float by;
    float bx;
    float ay;
    float ax;
    by = b->m_y;
    ax = a->m_x;
    ay = a->m_y;
    bx = b->m_x;
    m_cliffRangeA.m_x = ax;
    m_cliffRangeA.m_y = ay;
    m_cliffRangeB.m_x = bx;
    m_cliffRangeB.m_y = by;
    m_cliffRangeLen = len;
    m_cliffRangeEndY = by;
}

void grCollStatus::regist() {
    if (!m_isRegistered) {
        lbl_8049E594.Insert(lbl_8049E594.GetEndIter(), this);
        m_isRegistered = true;
    }
}

void grCollStatus::unRegist() {
    if (m_isRegistered == true) {
        lbl_8049E594.Erase(this);
        m_isRegistered = false;
        clearLineWorks();
    }
}

grCollStatus::~grCollStatus() {
    if (m_isRegistered == true) {
        lbl_8049E594.Erase(this);
        m_isRegistered = false;
        clearLineWorks();
    }
}

void grCollStatus::leaveCliffHang() {
    lbl_805A0360->removeCliffHangInfo(this);
    m_isCliffHang = false;
}

void grCollStatus::getPos(Vec2f* pos) {
    if (m_currentCollShape->getType() == 2) {
        *pos = m_currentCollShape->getDownPos();
    }
}

void grCollStatus::setIgnoreLine(u32* lineId) {
    u32 id = *lineId;
    grCollision::getLineWork(&id, &m_collLineWorkArray[9]);
}

extern "C" bool checkCliffOverlap__18grCollisionManagerFP12grCollStatusRCUl(grCollisionManager* manager, grCollStatus* status, const u32& lineId);

bool grCollStatus::checkCliffEntryOverlap() {
    grCollisionLineWork* work = &m_collLineWorkArray[8];
    grCollisionManager* manager = lbl_805A0360;
    u32 lineId = grCollStatusMakeLineId(work->m_collision, work->m_collisionLine);
    return checkCliffOverlap__18grCollisionManagerFP12grCollStatusRCUl(manager, this, lineId);
}

void grCollStatus::entryCliffHang() {
    grCollisionLineWork* work = &m_collLineWorkArray[8];
    grCollisionManager* manager = lbl_805A0360;
    u32 lineId = grCollStatusMakeLineId(work->m_collision, work->m_collisionLine);
    manager->addCliffHangInfo(this, lineId);
    m_isCliffHang = true;
}

// Drops every line the status remembers (the touch lines, the ledge line, the ignored line and the work lines).
void grCollStatus::clearLineWorks() {
    m_collLineWorkArray[0].m_collisionLine = NULL;
    m_collLineWorkArray[0].m_collisionJoint = NULL;
    m_collLineWorkArray[0].m_collision = NULL;
    m_collLineWorkArray[0].m_unkC = 0;
    m_collLineWorkArray[1].m_collisionLine = NULL;
    m_collLineWorkArray[1].m_collisionJoint = NULL;
    m_collLineWorkArray[1].m_collision = NULL;
    m_collLineWorkArray[1].m_unkC = 0;
    m_collLineWorkArray[2].m_collisionLine = NULL;
    m_collLineWorkArray[2].m_collisionJoint = NULL;
    m_collLineWorkArray[2].m_collision = NULL;
    m_collLineWorkArray[2].m_unkC = 0;
    m_collLineWorkArray[3].m_collisionLine = NULL;
    m_collLineWorkArray[3].m_collisionJoint = NULL;
    m_collLineWorkArray[3].m_collision = NULL;
    m_collLineWorkArray[3].m_unkC = 0;
    m_collLineWorkArray[4].m_collisionLine = NULL;
    m_collLineWorkArray[4].m_collisionJoint = NULL;
    m_collLineWorkArray[4].m_collision = NULL;
    m_collLineWorkArray[4].m_unkC = 0;
    m_collLineWorkArray[5].m_collisionLine = NULL;
    m_collLineWorkArray[5].m_collisionJoint = NULL;
    m_collLineWorkArray[5].m_collision = NULL;
    m_collLineWorkArray[5].m_unkC = 0;
    m_collLineWorkArray[6].m_collisionLine = NULL;
    m_collLineWorkArray[6].m_collisionJoint = NULL;
    m_collLineWorkArray[6].m_collision = NULL;
    m_collLineWorkArray[6].m_unkC = 0;
    m_collLineWorkArray[7].m_collisionLine = NULL;
    m_collLineWorkArray[7].m_collisionJoint = NULL;
    m_collLineWorkArray[7].m_collision = NULL;
    m_collLineWorkArray[7].m_unkC = 0;
    ((u8*)this)[0x75] = 0; // m_touchBits as a plain byte
    m_collLineWorkArray[8].m_collisionLine = NULL;
    m_collLineWorkArray[8].m_collisionJoint = NULL;
    m_collLineWorkArray[8].m_collision = NULL;
    m_collLineWorkArray[8].m_unkC = 0;
    m_collLineWorkArray[9].m_collisionLine = NULL;
    m_collLineWorkArray[9].m_collisionJoint = NULL;
    m_collLineWorkArray[9].m_collision = NULL;
    m_collLineWorkArray[9].m_unkC = 0;
    m_collLineWorkArray[18].m_collisionLine = NULL;
    m_collLineWorkArray[18].m_collisionJoint = NULL;
    m_collLineWorkArray[18].m_collision = NULL;
    m_collLineWorkArray[18].m_unkC = 0;
    ((u8*)this)[0x7D] = 0;
    m_collLineWorkArray[10].m_collisionLine = NULL;
    m_collLineWorkArray[10].m_collisionJoint = NULL;
    m_collLineWorkArray[10].m_collision = NULL;
    m_collLineWorkArray[10].m_unkC = 0;
    m_collLineWorkArray[11].m_collisionLine = NULL;
    m_collLineWorkArray[11].m_collisionJoint = NULL;
    m_collLineWorkArray[11].m_collision = NULL;
    m_collLineWorkArray[11].m_unkC = 0;
    m_collLineWorkArray[12].m_collisionLine = NULL;
    m_collLineWorkArray[12].m_collisionJoint = NULL;
    m_collLineWorkArray[12].m_collision = NULL;
    m_collLineWorkArray[12].m_unkC = 0;
    m_collLineWorkArray[13].m_collisionLine = NULL;
    m_collLineWorkArray[13].m_collisionJoint = NULL;
    m_collLineWorkArray[13].m_collision = NULL;
    m_collLineWorkArray[13].m_unkC = 0;
    m_collLineWorkArray[14].m_collisionLine = NULL;
    m_collLineWorkArray[14].m_collisionJoint = NULL;
    m_collLineWorkArray[14].m_collision = NULL;
    m_collLineWorkArray[14].m_unkC = 0;
    m_collLineWorkArray[15].m_collisionLine = NULL;
    m_collLineWorkArray[15].m_collisionJoint = NULL;
    m_collLineWorkArray[15].m_collision = NULL;
    m_collLineWorkArray[15].m_unkC = 0;
    m_collLineWorkArray[16].m_collisionLine = NULL;
    m_collLineWorkArray[16].m_collisionJoint = NULL;
    m_collLineWorkArray[16].m_collision = NULL;
    m_collLineWorkArray[16].m_unkC = 0;
    m_collLineWorkArray[17].m_collisionLine = NULL;
    m_collLineWorkArray[17].m_collisionJoint = NULL;
    m_collLineWorkArray[17].m_collision = NULL;
    m_collLineWorkArray[17].m_unkC = 0;
}

void grCollStatus::setStGround() {
    if (m_setting == Setting_Cliff) {
        grCollisionLineWork* cliff = &m_collLineWorkArray[8];
        m_collLineWorkArray[Touch_Down] = *cliff;
        if (cliff->isValid()) {
            clSegment2D segment;
            cliff->m_collision->getSegment(&segment, cliff->m_collisionLine);
            Vec2f pos;
            if (m_cliffDir == 1) {
                pos = segment.m_p0Pos;
                pos.m_x += 0.01f;
            } else {
                pos = segment.m_p1Pos;
                pos.m_x -= 0.01f;
            }
            m_currentCollShape->setDownPos(pos);
        }
        cliff->m_collisionLine = NULL;
        cliff->m_collisionJoint = NULL;
        cliff->m_collision = NULL;
        cliff->m_unkC = 0;
    }
    m_setting = Setting_Ground;
    m_touchDown = true;
}

void grCollStatus::setStGroundSimple() {
    m_setting = Setting_Ground;
    m_touchDown = true;
}

void grCollStatus::setShapeKeepPrev(clRhombus2D* rhombus) {
    m_prevCollShape->set(*m_currentCollShape);
    *(grCollStatusRhombusWords*)((char*)m_currentCollShape + 4) = *(grCollStatusRhombusWords*)rhombus;
    m_prevDownPos = m_prevCollShape->getDownPos();
    m_unk1C = m_currentCollShape->getDownPos();
}

// TODO: clean up, give variables real names
namespace jj_80135B94 {
extern "C" {
extern void fn_80135950(int a, int b, int c);

// TODO: clean up, give variables real names
void fn_80135B94(int arg0, int arg1) {
    fn_80135950(arg0, arg0 + 0x1C, arg1);
}
}
}

namespace jj_80135BA0 {
extern "C" {
extern void fn_80135950(void*, void*, int);

// TODO: clean up, give variables real names
void fn_80135BA0(void* arg0, int arg1) {
    fn_80135950(arg0, (char*)arg0 + 0x14, arg1);
}
}
}

namespace jj_80137FF0 {
extern "C" {
    void __dt__Q44nw4r2ut6detail12LinkListImplFv(void* a1, int a2);
    void __dl__FPv(void* a1);
}

// TODO: clean up, give variables real names
extern "C" void* fn_80137FF0(void* arg1, int arg2) {
    if (arg1) {
        if (arg1) {
            __dt__Q44nw4r2ut6detail12LinkListImplFv(arg1, 0);
        }
        if (arg2 > 0) {
            __dl__FPv(arg1);
        }
    }
    return arg1;
}
}

namespace jj_80137074 {
struct Entry {
    u32 a;
    u32 b;
    u32 c;
    u8 d;
    u8 e;

    int equals(const Entry& other) const {
        int result = 0;
        if (a == other.a)
            result = 1;
        return result;
    }
};

struct Owner {
    u8 pad[0x7d];
    u8 count;
    u8 pad2[0x174 - 0x7e];
    Entry entries[8];
};

// TODO: clean up, give variables real names
extern "C" int fn_80137074(Owner* self, const Entry* src) {
    u8 count = self->count;
    int result = 0;

    if (count < 8U) {
        for (u32 i = 0; i < count; ++i) {
            if (self->entries[i].equals(*src)) {
                result = 1;
                break;
            }
        }

        if (result == 0) {
            self->entries[count] = *src;
            ++self->count;
            result = 1;
        }
    }

    return result;
}
}

namespace jj_801371D8 {
struct Entry {
    u32 a, b, c;
    u8 d, e;
    int equals(const Entry& other) const {
        int result = 0;
        if (a == other.a) result = 1;
        return result;
    }
};
struct Owner {
    u8 pad[0x7d];
    u8 count;
    u8 pad2[0x174 - 0x7e];
    Entry entries[8];
};
// TODO: clean up, give variables real names
extern "C" void fn_801371D8(Owner* self, const Entry* src) {
    u8 count = self->count;
    for (u32 i = 0; i < count; ++i) {
        if (self->entries[i].equals(*src)) {
            for (; i < self->count - 1; ++i) {
                self->entries[i] = self->entries[i + 1];
            }
            Entry& last = self->entries[self->count - 1];
            last.a = 0;
            last.b = 0;
            last.c = 0;
            last.d = 0;
            --self->count;
            return;
        }
    }
}
}

namespace jj_80137114 {
struct Entry {
    u8 pad[0xE];
    u16 flags;
};

extern "C" int isLinkSameDirFlag__19grCollisionLineWorkCFP19grCollisionLineWork(void** a, Entry** b);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" int fn_80137114(u8* self, Entry** arg) {
    Entry** p = (Entry**)(self + 0x174);
    int ret = 0;
    u32 i = 0;
    while (i < self[0x7D]) {
        int f;
        Entry* b = *arg;
        int eq = 0;
        Entry* cur = *p;
        if (cur == b) {
            eq = 1;
        }
        if (eq) {
            ret = 1;
            break;
        }
        f = 0;
        if (cur->flags & b->flags & 0xF) {
            f = 1;
        }
        if (f) {
            if (isLinkSameDirFlag__19grCollisionLineWorkCFP19grCollisionLineWork((void**)p, arg)) {
                ret = 1;
                break;
            }
        }
        p += 4;
        i++;
    }
    return ret;
}
}

namespace jj_80137298 {
extern "C" int isLinkSameDirFlag__19grCollisionLineWorkCFP19grCollisionLineWork(void*, void*);

struct Entry {
    u32 a, b, c;
    u8 d, e;
    u8 pad[2];
};

inline bool valid(Entry* p) {
    return p->a != 0 && p->b != 0 && p->c != 0;
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void fn_80137298(void* arg0, u32* arg1) {
    u8* base = (u8*)arg0;
    Entry* p = (Entry*)(base + 0x174);
    u32 i = 0;

    while (i < base[0x7D]) {
        if (valid(p)) {
            int equal = 0;
            if (p->a == *arg1)
                equal = 1;

            if (equal != 0 || isLinkSameDirFlag__19grCollisionLineWorkCFP19grCollisionLineWork(p, arg1) != 0) {
                u8* q = base + i * 0x10;

                for (; i < base[0x7D] - 1; i++, q += 0x10) {
                    *(u32*)(q + 0x174) = *(u32*)(q + 0x184);
                    *(u32*)(q + 0x178) = *(u32*)(q + 0x188);
                    *(u32*)(q + 0x17C) = *(u32*)(q + 0x18C);
                    q[0x180] = q[0x190];
                    q[0x181] = q[0x191];
                }

                u8* last = base + (base[0x7D] - 1) * 0x10;
                *(u32*)(last + 0x174) = 0;
                *(u32*)(last + 0x178) = 0;
                *(u32*)(last + 0x17C) = 0;
                last[0x180] = 0;
                base[0x7D] = base[0x7D] - 1;
                return;
            }
        }

        p++;
        i++;
    }
}
}

namespace jj_80135950 {


extern "C" const f32 lbl_805A2A40;

struct Self {
    u8 pad0[8];
    u32 flags;
    u8 pad1[0x3C - 0x0C];
    Vec2f a;
    Vec2f b;
    Vec2f c;
    u8 pad2[4];
    s32 mode;
};

// TODO: clean up, give variables real names
extern "C" void fn_80135950(const Self* self, Vec2f* base, f32* out) {
    Vec2f a, b, c;
    __memcpy(&a, &self->a, sizeof(Vec2f));
    s32 flags = self->flags;
    __memcpy(&b, &self->b, sizeof(Vec2f));
    __memcpy(&c, &self->c, sizeof(Vec2f));

    if (((s32)((flags << 0x18) | ((flags >> 8) & 0x800000)) >> 0x18) == 0) {
        a.m_x = -a.m_x;
        b.m_x = -b.m_x;
    } else {
        c.m_x = -c.m_x;
    }

    Vec2f p;
    __memcpy(&p, &(*base + a), sizeof(Vec2f));

    Vec2f q1, q0;
    switch (self->mode) {
    case 0:
    default:
        q1 = p;
        q0 = p + b;
        break;
    case 1:
        q1 = p + c;
        q0 = p;
        break;
    case 2:
        f32 m = b.m_y > c.m_y ? b.m_y : c.m_y;
        q1 = p + Vec2f(b.m_x, m);
        q0 = p + Vec2f(c.m_x, lbl_805A2A40);
        break;
    }

    register f32 f0, f1, f2, f3, f4, f5, f6, f7;
    f6 = q0.m_x;
    f7 = q1.m_x;
    f3 = q0.m_y;
    f4 = q1.m_y;
    asm { ps_sub f5, f7, f6 }
    asm { ps_sub f1, f7, f6 }
    asm { ps_sub f2, f4, f3 }
    asm { ps_sub f0, f4, f3 }
    asm { ps_sel f5, f5, f6, f7 }
    asm { ps_sel f2, f2, f3, f4 }
    asm { ps_sel f1, f1, f7, f6 }
    asm { ps_sel f0, f0, f4, f3 }
    out[0] = f5;
    out[1] = f2;
    out[2] = f1;
    out[3] = f0;
}
}

namespace jj_801361F0 {
class Object;

class NtBuffer {
public:
    virtual void slot0(Object*, int);
};

struct Entry {
    void* a;
    void* b;
    void* c;
    unsigned char d;
    unsigned char e;

    bool valid() const { return a && b && c; }
    void clear() { a = 0; b = 0; c = 0; d = 0; }
};

struct Object {
    char pad0[8];
    signed int state : 8;
    unsigned int stateRest : 24;
    char padC[0x58];
    NtBuffer* callback;
    char pad68[4];
    union {
        unsigned int word;
        struct {
            unsigned char first;
            unsigned char flags : 8;
            unsigned char x, y;
        } bytes;
    } u;
    char pad70[5];
    unsigned char f80 : 1, f40 : 1, f20 : 1, f10 : 1;
    unsigned char f08 : 1, f04 : 1, f02 : 1, f01 : 1;
    char pad76[7];
    unsigned char count;
    char pad7E[0x56];
    Entry entries[8];
    Entry special;
    Entry other;
    Entry list[8];
    Entry last;

    int getState() const { return state; }
};

static inline void clearSpecial(Object* self, Entry* entry) {
    entry->clear();
    self->state = 2;
    if (!(self->u.bytes.flags & 8))
        self->f80 = 0;
}

// TODO: clean up, give variables real names
extern "C" void fn_801361F0(Object* self, void* target) {
    bool changed = false;
    Object* cursor = self;

    for (unsigned int i = 0; i < 8;
         cursor = (Object*)((char*)cursor + 16), i++) {
        Entry& e = cursor->entries[0];
        if (e.valid() && e.c == target) {
            e.clear();
            if (i == 3) {
                self->state = 2;
                if (!(self->u.bytes.flags & 8))
                    self->f80 = 0;
                self->f80 = 0;
            } else if (i == 1) {
                self->f20 = 0;
            } else if (i == 2) {
                self->f10 = 0;
            } else if (i == 0) {
                self->f40 = 0;
            } else if (i == 4) {
                self->f04 = 0;
            } else if (i == 5) {
                self->f08 = 0;
            } else if (i == 6) {
                self->f01 = 0;
            } else if (i == 7) {
                self->f02 = 0;
            }
            if (i <= 3)
                self->u.bytes.flags &= ~(1 << i);
            changed = true;
        }
    }

    if (!self->u.bytes.flags)
        self->u.word &= 0xffffff;

    Entry* p = self->list;
    unsigned int n = self->count;
    unsigned int i = 0;
    while (i < n) {
        if (p->valid() && p->c == target) {
            p->clear();
            --self->count;
            for (unsigned int j = i; j < self->count; j++)
                self->list[j] = self->list[j + 1];
            self->list[self->count].clear();
        } else {
            p++;
            i++;
        }
    }

    for (unsigned int j = self->count; j < 8; j++)
        self->list[j].clear();

    if (self->other.valid() && self->other.c == target)
        self->other.clear();

    if (self->last.valid() && self->last.c == target)
        self->last.clear();

    if (self->getState() == 3 && self->special.c == target) {
        clearSpecial(self, &self->special);
        changed = true;
    }

    if (changed && self->callback)
        self->callback->slot0(self, 0);
}
}

// TODO: clean up, give variables real names
namespace jj_8013344C {
namespace Heaps {
enum HeapType { HEAP_DEFAULT = 0 };
}

extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, Heaps::HeapType);
extern "C" void fn_801334A4(void* p, void* a, void* b);

extern "C" void create__12grCollStatusFiQ212grCollStatus7Settingi(Heaps::HeapType heap, void* a, void* b) {
    void* p = __nw__FUlQ25Heaps8HeapType(0x27C, heap);
    if (p != 0) {
        fn_801334A4(p, a, b);
    }
}
}


// The normal of each side when its touched line is too short to give one: up, left, right, down.
static float s_defaultTouchNormals[4][2] = {
    {0.0f, -1.0f},
    {1.0f, 0.0f},
    {-1.0f, 0.0f},
    {0.0f, 1.0f},
};

// The unit normal of the touched line on one side (a corner keeps the normal test() stored); for 0xFF the sum of all
// touched sides' normals, normalized. False when nothing is touched.
bool grCollStatus::getTouchLineNormal(TouchId touchId, Vec2f* out) {
    if (touchId == 0xFF) {
        Vec2f normal(0.0f, 0.0f);
        *out = Vec2f(0.0f, 0.0f);
        if (getTouchLineNormal(Touch_Up, &normal) == true) {
            *out += normal;
        }
        if (getTouchLineNormal(Touch_Left, &normal) == true) {
            *out += normal;
        }
        if (getTouchLineNormal(Touch_Right, &normal) == true) {
            *out += normal;
        }
        if (getTouchLineNormal(Touch_Down, &normal) == true) {
            *out += normal;
        }
        if (getTouchLineNormal(Touch_Up_Left, &normal) == true) {
            *out += normal;
        }
        if (getTouchLineNormal(Touch_Down_Left, &normal) == true) {
            *out += normal;
        }
        if (getTouchLineNormal(Touch_Up_Right, &normal) == true) {
            *out += normal;
        }
        if (getTouchLineNormal(Touch_Down_Right, &normal) == true) {
            *out += normal;
        }
        if (out->length() == 0.0f) {
            return false;
        }
        out->normalize();
        return true;
    } else if (isTouch(touchId)) {
        if (touchId < Touch_Up_Left) {
            grCollisionLineWork* work = &m_collLineWorkArray[touchId];
            grCollSegmentEx segment;
            work->m_collision->getSegment(&segment, work->m_collisionLine, 0);
            if ((segment.m_segment.m_p1Pos - segment.m_segment.m_p0Pos).length() > 0.1f) {
                *out = segment.m_segment.getNormal();
                out->normalize();
            } else {
                out->m_x = s_defaultTouchNormals[touchId][0];
                out->m_y = s_defaultTouchNormals[touchId][1];
            }
        } else {
            *out = m_180[touchId - Touch_Up_Left];
        }
        return true;
    }
    return false;
}

// getLineSpeed in the map: the movement of the touched line under the matching shape corner.
// HYPOTHESIS: the same check as grCollisionLineWork::isValid with the result flag declared first.
extern "C" bool fn_80135FA0(grCollStatus* status, grCollStatus::TouchId touchId, Vec2f* out) {
    if (touchId == 0xFF) {
        return false;
    }
    if (grCollStatusIsValidWork(status->m_collLineWorkArray[touchId]) && status->isTouch(touchId) == true) {
        Vec2f pos;
        grCollShape* shape = status->m_currentCollShape;
        switch (touchId) {
        case grCollStatus::Touch_Down:
            pos = shape->getDownPos();
            break;
        case grCollStatus::Touch_Up:
            pos = shape->getTopPos();
            break;
        case grCollStatus::Touch_Right:
            pos = shape->getRightPos();
            break;
        case grCollStatus::Touch_Left:
            pos = shape->getLeftPos();
            break;
        default:
            return false;
        }
        Vec2f tmp;
        grCollision::calcLineVector(&status->m_collLineWorkArray[touchId], pos, &tmp, out);
        return true;
    }
    return false;
}

extern "C" void fn_801371D8(grCollStatus* status, const grCollisionLineWork* work);

static inline bool grCollStatusIsSameLine(const grCollisionLineWork& work, const grCollisionLineWork& other) {
    bool same = false;
    if (work.m_collisionLine == other.m_collisionLine) {
        same = true;
    }
    return same;
}

// HYPOTHESIS: the three pointers of a work line are all set (one flag).
static inline bool grCollStatusHasAllWork(const grCollisionLineWork& work) {
    bool set = false;
    if (work.m_collisionLine != NULL && work.m_collisionJoint != NULL && work.m_collision != NULL) {
        set = true;
    }
    return set;
}

// HYPOTHESIS: grCollisionLineWork::isValid with the result flag declared first.
static inline bool grCollStatusIsValidWorkB(const grCollisionLineWork& work) {
    bool valid = false;
    bool hasLineJoint = false;
    if (work.m_collisionLine != NULL && work.m_collisionJoint != NULL) {
        hasLineJoint = true;
    }
    if (hasLineJoint && work.m_collision != NULL) {
        valid = true;
    }
    return valid;
}

// HYPOTHESIS: a line of an active joint of an enabled collision.
static inline bool grCollStatusIsMovingWork(const grCollisionLineWork& work) {
    if (grCollStatusIsValidWorkB(work) && work.m_collisionJoint->m_0x54_4 && work.m_collision->m_isEnabled) {
        return true;
    }
    return false;
}

// reconstructIgnoreLine in the map: drops the remembered work lines that left the box.
extern "C" void fn_801373E8(grCollStatus* status, const clAABBox2D* box) {
    u32 i = 0;
    while (true) {
        if (i >= ((u8*)status)[0x7D]) {
            break;
        }
        grCollisionLineWork work = status->m_collLineWorkArray[10 + i];
        if (!grCollStatusIsMovingWork(work)) {
            if (grCollStatusHasAllWork(work)) {
                fn_801371D8(status, &work);
                continue;
            }
            i++;
            continue;
        }
        if (grCollStatusIsSameLine(work, status->m_collLineWorkArray[9])) {
            i++;
            continue;
        }
        grCollSegmentEx segment;
        work.m_collision->getSegment(&segment, work.m_collisionLine, 0);
        if (!box->checkIntersect(segment.m_segment)) {
            fn_801371D8(status, &work);
            continue;
        }
        i++;
    }
}

// The point of the floor under pos: when pos is beyond an end of the touched floor line, the search follows the
// linked floor lines (one way at most, ending if both ways were tried); true when pos was projected onto a line, false
// when it was clamped to an end. normal receives the floor normal (up when there is no floor line).
bool grCollStatus::getDownCorrectPos(Vec3f* pos, Vec3f* normal) {
    bool projected = false;
    grCollisionLineWork* work = &m_collLineWorkArray[Touch_Down];
    grCollisionLineWork candidate;
    grCollisionLineWork linked;
    normal->m_x = 0.0f;
    normal->m_y = 1.0f;
    normal->m_z = 0.0f;
    if (!grCollStatusIsValidWork(*work) || !work->m_collisionLine->m_isUnder) {
        return false;
    }
    u32 triedSides = 0;
    grCollSegmentEx segment;
    grCollSegmentEx linkedSegment;
    while (true) {
        if (triedSides == 3) {
            return false;
        }
        work->m_collision->getSegment(&segment, work->m_collisionLine, 0);
        if (segment.m_segment.m_p0Pos.m_x <= pos->m_x && pos->m_x <= segment.m_segment.m_p1Pos.m_x) {
            Vec2f onLine(pos->m_x, pos->m_y);
            segment.m_segment.projectionX(onLine, onLine);
            projected = true;
            *pos = Vec3f(onLine.m_x, onLine.m_y, 0.0f);
            break;
        }
        if (pos->m_x < segment.m_segment.m_p0Pos.m_x) {
            triedSides |= 1;
            if (work->getPrev(&candidate) && grCollStatusIsMovingWork(candidate) && candidate.m_collisionLine->m_isUnder) {
                candidate.m_collision->getSegment(&linkedSegment, candidate.m_collisionLine, 0);
                if (linkedSegment.m_segment.m_p0Pos.m_x < linkedSegment.m_segment.m_p1Pos.m_x &&
                    pos->m_x <= linkedSegment.m_segment.m_p1Pos.m_x) {
                    linked = candidate;
                    work = &linked;
                    continue;
                }
            }
            *pos = Vec3f(segment.m_segment.m_p0Pos.m_x, segment.m_segment.m_p0Pos.m_y, 0.0f);
            break;
        }
        if (segment.m_segment.m_p1Pos.m_x < pos->m_x) {
            triedSides |= 2;
            if (work->getNext(&candidate) && grCollStatusIsMovingWork(candidate) && candidate.m_collisionLine->m_isUnder) {
                candidate.m_collision->getSegment(&linkedSegment, candidate.m_collisionLine, 0);
                if (linkedSegment.m_segment.m_p0Pos.m_x < linkedSegment.m_segment.m_p1Pos.m_x &&
                    linkedSegment.m_segment.m_p0Pos.m_x <= pos->m_x) {
                    linked = candidate;
                    work = &linked;
                    continue;
                }
            }
            *pos = Vec3f(segment.m_segment.m_p1Pos.m_x, segment.m_segment.m_p1Pos.m_y, 0.0f);
        }
        break;
    }
    if (grCollStatusHasAllWork(*work)) {
        Vec2f lineNormal = segment.m_segment.getNormal();
        lineNormal.normalize();
        *normal = Vec3f(lineNormal.m_x, lineNormal.m_y, 0.0f);
    }
    return projected;
}

// True when the shape reaches past the end of the floor it stands on: following the linked floor lines to the right
// (side 1) or left (side 0) or both (3), a line without a floor neighbour is found before one ends beyond the shape's
// corner. The left walk starts from the touched line again but keeps the segment the right walk ended on.
bool grCollStatus::isCliffOver(int side) {
    Vec2f leftPos;
    Vec2f rightPos;
    rightPos = m_currentCollShape->getRightPos();
    leftPos = m_currentCollShape->getLeftPos();
    grCollisionLineWork work;
    grCollisionLineWork next;
    if (grCollStatusIsValidWork(m_collLineWorkArray[Touch_Down])) {
        grCollSegmentEx segment;
        m_collLineWorkArray[Touch_Down].m_collision->getSegment(&segment, m_collLineWorkArray[Touch_Down].m_collisionLine, 0);
        work = m_collLineWorkArray[Touch_Down];
        if (side == 1 || side == 3) {
            while (true) {
                if (rightPos.m_x < segment.m_segment.m_p1Pos.m_x) {
                    break;
                }
                if (work.getNext(&next) && next.m_collisionLine->m_isUnder) {
                    next.m_collision->getSegment(&segment, next.m_collisionLine, 0);
                    work = next;
                } else {
                    return true;
                }
            }
        }
        if (side == 0 || side == 3) {
            work = m_collLineWorkArray[Touch_Down];
            while (true) {
                if (segment.m_segment.m_p0Pos.m_x < leftPos.m_x) {
                    break;
                }
                if (work.getPrev(&next) && next.m_collisionLine->m_isUnder) {
                    next.m_collision->getSegment(&segment, next.m_collisionLine, 0);
                    work = next;
                } else {
                    return true;
                }
            }
        }
    }
    return false;
}

// isCliffOver with the shape moved so that its center is at pos.
bool grCollStatus::isCliffOverPos(Vec2f pos, int side) {
    grCollisionLineWork work;
    grCollisionLineWork next;
    Vec2f offset;
    offset = pos - m_currentCollShape->getCenterPos();
    Vec2f leftPos;
    Vec2f rightPos;
    rightPos = m_currentCollShape->getRightPos() + offset;
    leftPos = m_currentCollShape->getLeftPos() + offset;
    if (grCollStatusIsValidWork(m_collLineWorkArray[Touch_Down])) {
        grCollSegmentEx segment;
        m_collLineWorkArray[Touch_Down].m_collision->getSegment(&segment, m_collLineWorkArray[Touch_Down].m_collisionLine, 0);
        work = m_collLineWorkArray[Touch_Down];
        if (side == 1 || side == 3) {
            while (true) {
                if (rightPos.m_x < segment.m_segment.m_p1Pos.m_x) {
                    break;
                }
                if (work.getNext(&next) && next.m_collisionLine->m_isUnder) {
                    next.m_collision->getSegment(&segment, next.m_collisionLine, 0);
                    work = next;
                } else {
                    return true;
                }
            }
        }
        if (side == 0 || side == 3) {
            work = m_collLineWorkArray[Touch_Down];
            while (true) {
                if (segment.m_segment.m_p0Pos.m_x < leftPos.m_x) {
                    break;
                }
                if (work.getPrev(&next) && next.m_collisionLine->m_isUnder) {
                    next.m_collision->getSegment(&segment, next.m_collisionLine, 0);
                    work = next;
                } else {
                    return true;
                }
            }
        }
    }
    return false;
}

// HYPOTHESIS: a test of the work's line (as grCollStatusIsSameLine) against a line kept aside.
static inline bool grCollStatusIsLine(const grCollisionLineWork& work, const grCollisionLine* line) {
    bool same = false;
    if (work.m_collisionLine == line) {
        same = true;
    }
    return same;
}

// HYPOTHESIS: grCollStatusIsMovingWork with the three pointers checked under one flag.
static inline bool grCollStatusIsMovingWorkAll(const grCollisionLineWork& work) {
    if (grCollStatusHasAllWork(work) && work.m_collisionJoint->m_0x54_4 && work.m_collision->m_isEnabled) {
        return true;
    }
    return false;
}

// True when the shape stands within dist of a floor edge in direction dir (1 right, 0 left) that ends in a drop or
// a wall/ceiling line: the floor lines of the same attribute are followed (100 at most) until one ends farther than
// dist from the down corner or the walk comes back to the touched line.
bool grCollStatus::isOttotto(float dist, int dir) {
    grCollisionLine* startLine = m_collLineWorkArray[Touch_Down].m_collisionLine;
    bool result = false;
    grCollisionLineWork work = m_collLineWorkArray[Touch_Down];
    grCollisionLineWork next;
    if (grCollStatusIsMovingWorkAll(work)) {
        Vec2f downPos = m_currentCollShape->getDownPos();
        grCollSegmentEx segment;
        work.m_collision->getSegment(&segment, work.m_collisionLine, 0);
        u32 count = 0;
        if (dir == 1 && !m_touchRight) {
            while (true) {
                if (++count > 100 || segment.m_segment.m_p1Pos.m_x - downPos.m_x > dist) {
                    return false;
                }
                if (!work.getNextSameAttr(&next)) {
                    break;
                }
                next.m_collision->getSegment(&segment, next.m_collisionLine, 0);
                if (grCollStatusIsLine(next, startLine)) {
                    return false;
                }
                work = next;
            }
            if (!work.getNext(&next)) {
                result = true;
            } else if (next.m_collisionLine->m_isLeft || next.m_collisionLine->m_isUpper) {
                result = true;
            }
        } else if (dir == 0 && !m_touchLeft) {
            while (true) {
                if (++count > 100 || downPos.m_x - segment.m_segment.m_p0Pos.m_x > dist) {
                    return false;
                }
                if (!work.getPrevSameAttr(&next)) {
                    break;
                }
                next.m_collision->getSegment(&segment, next.m_collisionLine, 0);
                if (grCollStatusIsLine(next, startLine)) {
                    return false;
                }
                work = next;
            }
            if (!work.getPrev(&next)) {
                result = true;
            } else if (next.m_collisionLine->m_isRight || next.m_collisionLine->m_isUpper) {
                result = true;
            }
        }
    }
    return result;
}

// The position a teetering shape is put back at: its down corner, moved onto the floor dist inside the edge it
// teeters over (m_unk9: 1 right, 0 left) when that edge ends in a drop (or a wall line on that side).
void grCollStatus::getOttottoRecoveryPos(Vec3f* out, float dist) {
    grCollisionLine* startLine = m_collLineWorkArray[Touch_Down].m_collisionLine;
    bool atEdge = false;
    grCollisionLineWork work = m_collLineWorkArray[Touch_Down];
    grCollisionLineWork next;
    if (grCollStatusHasAllWork(work)) {
        Vec2f downPos = m_currentCollShape->getDownPos();
        out->m_x = downPos.m_x;
        out->m_y = downPos.m_y;
        out->m_z = 0.0f;
        grCollSegmentEx segment;
        work.m_collision->getSegment(&segment, work.m_collisionLine, 0);
        u32 count = 0;
        if (m_unk9 == 1) {
            while (true) {
                if (++count > 100) {
                    return;
                }
                if (segment.m_segment.m_p1Pos.m_x - out->m_x > dist) {
                    return;
                }
                if (!work.getNextSameAttr(&next)) {
                    break;
                }
                next.m_collision->getSegment(&segment, next.m_collisionLine, 0);
                if (grCollStatusIsLine(next, startLine)) {
                    return;
                }
                work = next;
            }
            if (!work.getNext(&next)) {
                atEdge = true;
            } else if (next.m_collisionLine->m_isLeft) {
                atEdge = true;
            }
            if (atEdge) {
                work.m_collision->getSegment(&segment, work.m_collisionLine, 0);
                Vec2f pos;
                pos.m_x = segment.m_segment.m_p1Pos.m_x - dist;
                if (segment.m_segment.m_p0Pos.m_x < pos.m_x) {
                    pos.m_y = out->m_y;
                    Vec2f onLine;
                    segment.m_segment.projectionX(pos, onLine);
                    out->m_x = onLine.m_x;
                    out->m_y = onLine.m_y;
                    out->m_z = 0.0f;
                }
            }
        } else if (m_unk9 == 0) {
            while (true) {
                if (++count > 100) {
                    return;
                }
                if (out->m_x - segment.m_segment.m_p0Pos.m_x > dist) {
                    return;
                }
                if (!work.getPrevSameAttr(&next)) {
                    break;
                }
                next.m_collision->getSegment(&segment, next.m_collisionLine, 0);
                if (grCollStatusIsLine(next, startLine)) {
                    return;
                }
                work = next;
            }
            if (!work.getPrev(&next)) {
                atEdge = true;
            } else if (next.m_collisionLine->m_isRight) {
                atEdge = true;
            }
            if (atEdge) {
                work.m_collision->getSegment(&segment, work.m_collisionLine, 0);
                Vec2f pos;
                pos.m_x = segment.m_segment.m_p0Pos.m_x + dist;
                if (pos.m_x < segment.m_segment.m_p1Pos.m_x) {
                    pos.m_y = out->m_y;
                    Vec2f onLine;
                    segment.m_segment.projectionX(pos, onLine);
                    out->m_x = onLine.m_x;
                    out->m_y = onLine.m_y;
                    out->m_z = 0.0f;
                }
            }
        }
    }
}
