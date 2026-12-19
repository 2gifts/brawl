#include <types.h>

#define ST_POSITIONS_IMPL
// MATCH-ONLY: the position sums keep their separate paired-single register lifetimes (see mt_vector.h).
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_OPERAND_ORDER
#include <string.h>
#include <mt/mt_matrix.h>
#include <st/st_positions.h>

// TODO: clean up, give variables real names
namespace jj_225910 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void loadPositionData__11stPositionsFPQ34nw4r3g3d7ResFile(void*, void*);

extern "C" void* create__11stPositionsFQ34nw4r3g3d7ResFile(void** arg) {
    void* data;
    void* obj = __nw__FUlQ25Heaps8HeapType(0x64, 0xf);
    if (obj) {
        char* p = (char*)obj;
        *(void**)(p + 0) = 0;
        data = *arg;
        *(unsigned char*)(p + 4) = 1;
        *(void**)(p + 8) = data;
        *(int*)(p + 0x50) = 0;
        *(unsigned char*)(p + 0x62) = 0;
        *(void**)p = __nw__FUlQ25Heaps8HeapType(0xEC, 0xf);
        ((stPositions*)obj)->fn_27_225A14();
        void* resFile = data;
        loadPositionData__11stPositionsFPQ34nw4r3g3d7ResFile(obj, &resFile);
    }
    return obj;
}
}

// TODO: clean up, give variables real names
namespace jj_2259A4 {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);

extern "C" {
void* create__11stPositionsFv() {
    unsigned char* p = (unsigned char*)__nw__FUlQ25Heaps8HeapType(0x64, 0xf);
    if (p != 0) {
        *(unsigned int*)(p + 0x00) = 0;
        *(unsigned char*)(p + 0x04) = 0;
        *(unsigned int*)(p + 0x08) = 0;
        *(unsigned int*)(p + 0x50) = 0;
        *(unsigned char*)(p + 0x62) = 0;
        *(void**)(p + 0x00) = __nw__FUlQ25Heaps8HeapType(0xEC, 0xf);
        ((stPositions*)p)->fn_27_225A14();
    }
    return p;
}
}
}

// MATCH-ONLY: the unit's literal pool is not reproduced in the source yet; the constants and the default block are
// read from the original's data labels.
extern const stPositions::Block lbl_27_rodata_34C0;
extern const float lbl_27_rodata_3698;
extern const float lbl_27_rodata_369C[4];

void stPositions::fn_27_225A14() {
    Block* d = unk0;
    d->unk0 = lbl_27_rodata_34C0.unk0;
    d->unk3C = lbl_27_rodata_34C0.unk3C;
    d->unk78 = lbl_27_rodata_34C0.unk78;
    d->unkB4 = lbl_27_rodata_34C0.unkB4;
    unk4 = 0;
    m_scnMdl = 0;
    unk10 = 0;
    m_centerPos = Vec3f(lbl_27_rodata_3698, lbl_27_rodata_3698, lbl_27_rodata_3698);
    m_offsetPos = Vec3f(lbl_27_rodata_3698, lbl_27_rodata_3698, lbl_27_rodata_3698);
    m_0x2c = 0;
    memset(unk2E, 0, sizeof(unk2E));
    memset(unk32, 0, sizeof(unk32));
    memset(unk36, 0, sizeof(unk36));
    memset(unk3E, 0, sizeof(unk3E));
    memset(unk46, 0, sizeof(unk46));
    memset(unk56, 0, sizeof(unk56));
    unk50 = 0;
    m_itemPosCount = 0;
    unk60 = 0;
    unk61 = 0;
    unk62 = 1;
}

// TODO: clean up, give variables real names
namespace jj_22633C {
namespace nw4r {
namespace g3d {
class G3dObj {
public:
    void Destroy();
};
} // namespace g3d
} // namespace nw4r

struct Fn27Sub {
    u32 unk;
};

struct Fn27Big {
    u32 unk;
};

struct Fn27Obj {
    Fn27Sub* m_ptr0;
    u8 m_type;
    u8 pad5[0x0c - 0x05];
    nw4r::g3d::G3dObj* m_obj0;
    nw4r::g3d::G3dObj* m_obj1;
    u8 pad14[0x50 - 0x14];
    Fn27Big* m_ptr50;
};

extern "C" {
Fn27Obj* __dt__11stPositionsFv(Fn27Obj* self, s32 flag) {
    if (self) {
        if (self->m_ptr50) {
            delete self->m_ptr50;
        }
        if (self->m_type == 1) {
            if (self->m_obj0) {
                self->m_obj0->Destroy();
            }
            if (self->m_obj1) {
                self->m_obj1->Destroy();
            }
        }
        if (self->m_ptr0) {
            delete self->m_ptr0;
        }
        if (flag > 0) {
            delete self;
        }
    }
    return self;
}
}
}

// TODO: clean up, give variables real names
namespace jj_2263D8 {
struct Inner;

struct Sub {
    char padding[4];
    float a;
    float b;
};

struct GameGlobal {
    char padding[0x44];
    Sub* sub;
};

extern "C" {
extern GameGlobal* g_GameGlobal;
}

struct Inner {
    virtual void unused2();
    virtual void unused3(int, int, int);
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10(void*, float);
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void unused14();
    virtual void unused15();
    virtual Inner* unused16(int);
};

struct Outer {
    char padding[0xC];
    Inner* inner;
};

extern "C" void update__11stPositionsFv(Outer* self) {
    if (self->inner) {
        Inner* t = self->inner->unused16(0);
        if (t) {
            Sub* s = g_GameGlobal->sub;
            t->unused10(s, s->a * s->b);
        }
        self->inner->unused3(1, 0, 0);
        self->inner->unused3(8, 0, 0);
    }
}
}

// HYPOTHESIS: the camera center is the scene-model node position plus the stage center, and the stage offset once
// the node has been found.
void stPositions::getCameraCenter(Vec3f* pos) {
    u32 found = 0;
    if (unk4 == 1) {
        nw4r::math::MTX34 mtx;
        found = m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, m_0x2c);
        pos->set(mtx._03, mtx._13, mtx._23);
        Vec3fAdd(pos, pos, &m_centerPos);
        if (found == 1) {
            Vec3f sum = *pos + m_offsetPos;
            *pos = sum;
        }
    }
    if (found == 0) {
        pos->m_x = lbl_27_rodata_3698;
        pos->m_y = lbl_27_rodata_369C[0];
        pos->m_z = lbl_27_rodata_3698;
    }
}

void stPositions::getItemPos(u32 index, Vec3f* pos, Vec3f* safePos) {
    pos->m_x = pos->m_y = pos->m_z = lbl_27_rodata_3698;
    safePos->m_x = safePos->m_y = safePos->m_z = lbl_27_rodata_3698;
    if (index < m_itemPosCount && unk4 == 1) {
        u8 i = index;
        nw4r::math::MTX34 mtx;
        m_scnMdl->GetScnMtxPos(&mtx, nw4r::g3d::ScnObj::MTX_WORLD, unk50[i * 2]);
        pos->set(mtx._03, mtx._13, mtx._23);
        Vec3fAdd(pos, pos, &m_centerPos);
        nw4r::math::MTX34 mtx2;
        m_scnMdl->GetScnMtxPos(&mtx2, nw4r::g3d::ScnObj::MTX_WORLD, unk50[i * 2 + 1]);
        safePos->set(mtx2._03, mtx2._13, mtx2._23);
        Vec3fAdd(safePos, safePos, &m_centerPos);
    }
}

// TODO: clean up, give variables real names
namespace jj_227B68 {
extern "C" void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
extern "C" void __dl__FPv(void*);

extern "C" void fn_27_227B68(void* this_, u8 arg) {
    u8* self = (u8*)this_;
    if (self[4] == 1) {
        if (*(void**)(self + 0x0C))
            Destroy__Q34nw4r3g3d6G3dObjFv(*(void**)(self + 0x0C));
        if (*(void**)(self + 0x10))
            Destroy__Q34nw4r3g3d6G3dObjFv(*(void**)(self + 0x10));
    }
    if (*(void**)(self + 0x50))
        __dl__FPv(*(void**)(self + 0x50));
    ((stPositions*)this_)->fn_27_225A14();
    self[0x62] = arg;
    self[0x61] = 1;
}
}

