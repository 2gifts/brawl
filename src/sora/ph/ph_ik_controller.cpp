#include <types.h>
// Brawl physics wrapper translation unit ph_ik_controller.o (main.dol 0x800966EC-0x800985D8).
// Not yet decompiled. Functions in address order with their map names:
//   0x800966EC   136  __ct
//   0x80096774   600  __dt
//   0x800969CC    20  setEnable
//   0x800969E0  1488  calacCallBackTimingCForIKCharacter
//   0x80096FB0  2112  createIKSolverInit (fn_80096FB0)
//   0x800977F0  1188  updatePose
//   0x80097C94   512  setHeelPoint
//   0x80097E94   512  setToePoint
//   0x80098094   204  setNormal
//   0x80098160    40  setStressReferencePoint
//   0x80098188   512  setGain
//   0x80098388   496  setToeAngle
//   0x80098578    16  resetToeAngle
//   0x80098588    80  setSolverParamData
#include <ph/phIkController.h>
#include <ph/ph_container.h>
#include <ph/phIkTwoJointSolver.h>
#include <havok/hkArray.h>
#include <havok/hkSkeleton.h>
#include <havok/hkString.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <sr/sr_common.h>

// TODO: clean up: the solver's set-up block (0x10..0x70, phIkTwoJointSolver::SetupInfo) is reached through this
// copy type and a cast until the solver header embeds SetupInfo with these member types (separate shorts and
// vectors: the setters copy the block in and out member by member).
struct phIkSetupCopy {
    s32 a;
    s16 b0;
    s16 b1;
    s16 b2;
    s16 b3;
    hkVector4 v10;
    hkVector4 v20;
    hkVector4 v30;
    hkVector4 v40;
    hkVector4 v50;

    phIkSetupCopy() {}
    phIkSetupCopy(const phIkSetupCopy& other) { *this = other; }
};
static inline phIkSetupCopy& phIkSetup(phIkTwoJointSolver* solver) {
    return *(phIkSetupCopy*)((char*)solver + 0x10);
}

void phIkController::setEnable(int idx, bool enable) {
    m_solvers[idx]->m_enable = enable;
}

void phIkController::setStressReferencePoint(int idx, const f32* pos) {
    phIkTwoJointSolver* solver = m_solvers[idx];
    solver->m_stressRef[0] = pos[0];
    solver->m_stressRef[1] = pos[1];
    solver->m_stressRef[2] = pos[2];
}

void phIkController::resetToeAngle(int idx) {
    m_solvers[idx]->applyParam();
}

void phIkController::setSolverParamData(int idx, const f32* data) {
    m_solvers[idx]->setSolverParamData(data);
    m_solvers[idx]->savedParam();
}

// TODO: clean up, give variables real names
namespace jj_800966EC {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* __ct__11phContainerFv(void*);

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
extern "C" void* fn_800966EC(void* self, int arg) {
    void* p;
    *(unsigned char*)((char*)self + 0x0) = 1;
    *(int*)((char*)self + 0x4) = 0;
    *(int*)((char*)self + 0x8) = 0;
    *(int*)((char*)self + 0xC) = 0;
    *(unsigned int*)((char*)self + 0x10) = 0x80000000;
    *(int*)((char*)self + 0x14) = 0;
    *(int*)((char*)self + 0x18) = 0;
    *(unsigned int*)((char*)self + 0x1C) = 0x80000000;
    p = __nw__FUlQ25Heaps8HeapType(0x40, 0xD);
    if (p != 0) {
        p = __ct__11phContainerFv(p);
    }
    *(void**)((char*)self + 0x4) = p;
    ((phContainer*)p)->applyData((const void*)arg);
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_80098188 {
struct S {
    int a;
    short b, c, d, e;
    float f0 __attribute__((aligned(16)));
    float f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18, f19;
    S() {}
    S(const S& o) { *this = o; }
    S& operator=(const S& o) {
        a = o.a; b = o.b; c = o.c; d = o.d; e = o.e;
        f0 = o.f0; f1 = o.f1; f2 = o.f2; f3 = o.f3; f4 = o.f4; f5 = o.f5;
        f6 = o.f6; f7 = o.f7; f8 = o.f8; f9 = o.f9; f10 = o.f10; f11 = o.f11;
        f12 = o.f12; f13 = o.f13; f14 = o.f14; f15 = o.f15; f16 = o.f16;
        f17 = o.f17; f18 = o.f18; f19 = o.f19;
        return *this;
    }
};
struct Obj { char pad[0x10]; S s; };
struct Mgr { char pad[8]; Obj** objs; };

// TODO: clean up, give variables real names
// setGain
extern "C" void fn_80098188(Mgr* m, int i, float v) {
    Obj* o = m->objs[i];
    S tmp = o->s;
    tmp.f6 = v;
    tmp.f7 = v;
    o->s = tmp;
}
}

// TODO: clean up, give variables real names
namespace jj_800977F0 {
struct S {
 int a; short b,c,d,e;
 float f0 __attribute__((aligned(16)));
 float f1,f2,f3,f4,f5,f6,f7,f8,f9,f10,f11,f12,f13,f14,f15,f16,f17,f18,f19;
 S() {}
 S(const S& o) { *this=o; }
 S& operator=(const S& o) {
 a=o.a;b=o.b;c=o.c;d=o.d;e=o.e;
 f0=o.f0;f1=o.f1;f2=o.f2;f3=o.f3;f4=o.f4;f5=o.f5;f6=o.f6;f7=o.f7;f8=o.f8;f9=o.f9;
 f10=o.f10;f11=o.f11;f12=o.f12;f13=o.f13;f14=o.f14;f15=o.f15;f16=o.f16;f17=o.f17;f18=o.f18;f19=o.f19;
 return *this;
 }
};
struct Obj { u8 flags[2]; char pad[14]; S s; char pad2[0xA0]; float out; };
struct Entry { short id; short pad; int pos; };
struct Mgr { char pad[8]; Obj** objs; int count; int pad2; Entry* entries; int n; };
struct Mat {
 float a,b,c,d,e,f,g,h,i,j,k,l;
 Mat& operator=(const Mat& o) { a=o.a;b=o.b;c=o.c;d=o.d;e=o.e;f=o.f;g=o.g;h=o.h;i=o.i;j=o.j;k=o.k;l=o.l;return *this; }
};
struct V { float x,y,z; V() {} V(const V& o) {x=o.x;y=o.y;z=o.z;} V& operator=(const V& o) {x=o.x;y=o.y;z=o.z;return *this;} };
extern "C" Mat** accessPoseModelSpace__6hkPoseFv(void*);
extern "C" int isHaveNodeFromhkIndex__18phIkTwoJointSolverCFi(void*,s32);
extern "C" void get4x4ColumnMajor__9hkMatrix4CFPf(float*,float*);
extern "C" void set4x4ColumnMajor__13hkQsTransformFPCf(Mat*,float*);
extern "C" void copy__6MatrixCFP6Matrix(const Mat*,Mat*);
extern "C" void getScalingFactor__FP6MatrixP5Vec3f(const Mat*,V*);
static inline V getScale(const Mat* m) { V v; getScalingFactor__FP6MatrixP5Vec3f(m,&v); return v; }
extern "C" Mat lbl_804864C0;
extern "C" float lbl_805A1D28,lbl_805A1D2C;
// TODO: clean up, give variables real names
static inline Obj* find(Mgr* m,int id) {
 for(int i=0;i<m->count;++i) {
  Obj* o=m->objs[i];
  if(o && isHaveNodeFromhkIndex__18phIkTwoJointSolverCFi(o,id)) return o;
 }
 return 0;
}
static inline bool contains(Mgr* m,int id) {
 for(int i=0;i<m->count;++i) {
  S s=m->objs[i]->s;
  if(s.b==id || s.c==id || s.d==id || s.e==id) return true;
 }
 return false;
}
struct Row {
 float x,y,z,w;
 Row(float a,float b,float c,float d) {x=a;y=b;z=c;w=d;}
} __attribute__((aligned(16)));
struct Mat4 {
 float in[16];
 void set(const Row& a,const Row& b,const Row& c,const Row& d) {
 in[0]=a.x;in[1]=b.x;in[2]=c.x;in[3]=d.x;
 in[4]=a.y;in[5]=b.y;in[6]=c.y;in[7]=d.y;
 in[8]=a.z;in[9]=b.z;in[10]=c.z;in[11]=d.z;
 in[12]=a.w;in[13]=b.w;in[14]=c.w;in[15]=d.w;
 }
} __attribute__((aligned(16)));
// TODO: clean up, give variables real names
extern "C" void fn_800977F0(Mgr* self,Mat* matrices,void* arg) {
 Mat** result=accessPoseModelSpace__6hkPoseFv(arg);
 Mat converted;
 float out[16];
 Mat4 in;
 Mat copy;
 V v2;
 V v1;
 V v;
 Mat4* inPtr=&in;
 float one,zero;
 zero=lbl_805A1D28;
 one=lbl_805A1D2C;
 for(int i=0;i<self->n;++i) {
  Entry* entry=&self->entries[i];
  int id=entry->id;
  int pos=entry->pos;
  Obj* found=find(self,id);
  if(found && contains(self,id) && found->flags[1]) {
   Mat* src=&matrices[pos];
   const Row& a=Row(src->a,src->b,src->c,src->d);
   const Row& b=Row(src->e,src->f,src->g,src->h);
   const Row& c=Row(src->i,src->j,src->k,src->l);
   const Row& d=Row(zero,zero,zero,one);
   inPtr->set(a,b,c,d);
   get4x4ColumnMajor__9hkMatrix4CFPf(inPtr->in,out);
   set4x4ColumnMajor__13hkQsTransformFPCf(&converted,out);
   (*result)[id]=converted;
   copy__6MatrixCFP6Matrix(&matrices[pos],&copy);
   v1=getScale(&copy);
   v2=v1;
   found->out=v2.y;
  } else {
   (*result)[id]=lbl_804864C0;
  }
 }
}
}

namespace jj_800969E0 {
struct Snap {
    int a;
    short b, c, d, e;
    float f0 __attribute__((aligned(16)));
    float f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18, f19;
    Snap() {}
    Snap(const Snap& o) { *this = o; }
    Snap& operator=(const Snap& o) {
        a = o.a; b = o.b; c = o.c; d = o.d; e = o.e;
        f0 = o.f0; f1 = o.f1; f2 = o.f2; f3 = o.f3; f4 = o.f4; f5 = o.f5;
        f6 = o.f6; f7 = o.f7; f8 = o.f8; f9 = o.f9; f10 = o.f10; f11 = o.f11;
        f12 = o.f12; f13 = o.f13; f14 = o.f14; f15 = o.f15; f16 = o.f16;
        f17 = o.f17; f18 = o.f18; f19 = o.f19;
        return *this;
    }
};

struct Ent { u8 f0, f1, f2, f3; char pad[0xc]; Snap snap; };
struct Rec { s16 id; s16 pad; s32 idx; };
struct Arr { void* data; s32 size; s32 cap; };
struct Pool { char pad[0x10]; s32 count; void* data; };
struct Sub { char pad[0x30]; Pool* pool; };
struct Buf { Pool* pool; Arr a0; Arr a1; Arr a2; u8 b0, b1; };
struct Ctx {
    u8 active; char pad[3];
    Sub* sub;
    Ent** ents;
    s32 nEnts;
    s32 pad10;
    Rec* recs;
    s32 nRecs;
};
struct M12 { float a[12]; };

extern "C" {
void fn_800977F0(void* self, void* dst, void* buf);
void init__18phIkTwoJointSolverFv(void* e, void* buf);
void fn_800986AC(void* e, void* buf);
void fn_800988EC(void* e, void* buf);
void fn_80098E14(void* e, void* buf);
void fn_80099838(void* e, void* buf);
s32 isHaveNodeFromhkIndex__18phIkTwoJointSolverCFi(void* e, s16 id);
void _reserve__11hkArrayUtilFP11hkArrayBaseii(void* arr, s32 n, s32 elem);
void deallocateChunk__14hkThreadMemoryFPvii(s32 heap, void* p, s32 n, s32 tag);
void set4x4ColumnMajor__9hkMatrix4FPCf(float* dst, const float* src);
void get4x4ColumnMajor__13hkQsTransformCFPf(void* src, float* dst);
void* getPoseModelSpace__6hkPoseFv(void* buf);
void setToReferencePose__6hkPoseFv(void* buf);
}
extern "C" s32 lbl_805A0EC8;

static inline s32 flags(const Arr& arr) {
    return arr.cap & 0x80000000;
}

// TODO: clean up, give variables real names
static inline void initBuf(Buf& buf, Pool* pool) {
    buf.pool = pool;
    buf.a0.data = 0; buf.a0.size = 0; buf.a0.cap = (s32)0x80000000;
    buf.a1.data = 0; buf.a1.size = 0; buf.a1.cap = (s32)0x80000000;
    buf.a2.data = 0; buf.a2.size = 0; buf.a2.cap = (s32)0x80000000;
    buf.b0 = 0; buf.b1 = 0;

    s32 count = buf.pool->count;

    s32 cap = buf.a1.cap & 0x3FFFFFFF;
    if (cap < count) {
        s32 d = cap * 2;
        _reserve__11hkArrayUtilFP11hkArrayBaseii(&buf.a1, (count < d) ? d : count, 0x30);
    }
    buf.a1.size = count;

    s32 cap2 = buf.a0.cap & 0x3FFFFFFF;
    if (cap2 < count) {
        s32 d = cap2 * 2;
        _reserve__11hkArrayUtilFP11hkArrayBaseii(&buf.a0, (count < d) ? d : count, 0x30);
    }
    buf.a0.size = count;

    s32 cap3 = buf.a2.cap & 0x3FFFFFFF;
    if (cap3 < count) {
        s32 d = cap3 * 2;
        _reserve__11hkArrayUtilFP11hkArrayBaseii(&buf.a2, (count < d) ? d : count, 1);
    }
    buf.a2.size = count;

}

// TODO: clean up, give variables real names
static inline Ent* findEnt(Ctx* self, s16 id) {
    for (s32 k = 0; k < self->nEnts; k++) {
        Ent* q = self->ents[k];
        if (q != 0 && isHaveNodeFromhkIndex__18phIkTwoJointSolverCFi(q, id) != 0) return q;
    }
    return 0;
}

static inline bool contains(Ctx* self, s16 id) {
    Ent* q;
    for (s32 m = 0; m < self->nEnts; m++) {
        q = self->ents[m];
        Snap s = q->snap;
        if (s.b == id || s.c == id || s.d == id || s.e == id) return true;
    }
    return false;
}

// TODO: clean up, give variables real names
extern "C" void fn_800969E0(Ctx* self, void* dst) {
    s32 idx;
    s16 id;
    s32 j;
    s32 i;
    Buf buf;
    float raw[16] __attribute__((aligned(16)));
    float mtx[16] __attribute__((aligned(16)));
    M12 out;
    float m44[16] __attribute__((aligned(16)));

    if (self->active == 0) return;

    initBuf(buf, self->sub->pool);

    setToReferencePose__6hkPoseFv(&buf);
    fn_800977F0(self, dst, &buf);

    for (i = 0; i < self->nEnts; i++) {
        Ent* e = self->ents[i];
        if (e == 0) continue;
        if (e->f1 == 0) continue;
        if (e->f0 == 0) {
            init__18phIkTwoJointSolverFv(e, &buf);
            e->f0 = 1;
        }
        if (e->f3 != 0) fn_80099838(e, &buf);
        if (e->f2 != 0) fn_800986AC(e, &buf);
        if (e->f3 != 0) {
            fn_800988EC(e, &buf);
            fn_80098E14(e, &buf);
        }

        float** base = (float**)getPoseModelSpace__6hkPoseFv(&buf);

        for (j = 0; j < self->nRecs; j++) {
            Rec* rec = &self->recs[j];
            id = rec->id;
            idx = rec->idx;

            Ent* found = findEnt(self, id);

            if (contains(self, id) && found->f1 != 0) {
                get4x4ColumnMajor__13hkQsTransformCFPf((char*)*base + id * 0x30, raw);
                set4x4ColumnMajor__9hkMatrix4FPCf(mtx, raw);
                M12* d = (M12*)((char*)dst + idx * 0x30);
                m44[0] = mtx[0];   m44[1] = mtx[1];   m44[2] = mtx[2];   m44[3] = mtx[3];
                m44[4] = mtx[4];   m44[5] = mtx[5];   m44[6] = mtx[6];   m44[7] = mtx[7];
                m44[8] = mtx[8];   m44[9] = mtx[9];   m44[10] = mtx[10]; m44[11] = mtx[11];
                m44[12] = mtx[12]; m44[13] = mtx[13]; m44[14] = mtx[14]; m44[15] = mtx[15];
                out.a[0] = mtx[0];  out.a[1] = mtx[4];  out.a[2] = mtx[8];  out.a[3] = mtx[12];
                out.a[4] = mtx[1];  out.a[5] = mtx[5];  out.a[6] = mtx[9];  out.a[7] = mtx[13];
                out.a[8] = mtx[2];  out.a[9] = mtx[6];  out.a[10] = mtx[10]; out.a[11] = mtx[14];
                *d = out;
            }
        }
    }

    if (flags(buf.a2) == 0)
        deallocateChunk__14hkThreadMemoryFPvii(lbl_805A0EC8, buf.a2.data, buf.a2.cap & 0x3FFFFFFF, 0x15);
    if (flags(buf.a1) == 0)
        deallocateChunk__14hkThreadMemoryFPvii(lbl_805A0EC8, buf.a1.data, (buf.a1.cap & 0x3FFFFFFF) * 0x30, 0x15);
    if (flags(buf.a0) == 0)
        deallocateChunk__14hkThreadMemoryFPvii(lbl_805A0EC8, buf.a0.data, (buf.a0.cap & 0x3FFFFFFF) * 0x30, 0x15);
}
}

// TODO: clean up, give variables real names
namespace jj_80096774 {
extern "C" void deallocateChunk__14hkThreadMemoryFPvii(void*, void*, unsigned int, int);
extern "C" void __dl__FPv(void*);
extern "C" void relAll__11phContainerFv(void*);
extern "C" void __dt__11phContainerFv(void*, int);
extern "C" void* s_instance__14hkThreadMemory;
extern "C" void* lbl_8049DEC8[3];

struct Array {
    void* data;
    int size;
    unsigned int raw;
    unsigned int rawValue() const { return raw; }
};
struct Child { char pad[0x114]; Array a; };
struct Object { void* unk; void* p; Array a; Array b; };
struct List { Object** data; int size; unsigned int raw; unsigned int rawValue() const { return raw; } int sizeValue() const { return size; } };
extern "C" List* getArrayIKController__11phInterfaceFv(void*);
extern "C" Object* __dt__14phIkControllerFv(Object* self, int flag) {
    if (self) {
        Child* child;
        int offset;
        int i = 0;
        offset = 0;
        for (; i < self->a.size; offset += 4, i++) {
            child = *(Child**)((char*)self->a.data + offset);
            if (child) {
                if ((unsigned int)child + 0x114 != 0 && !(child->a.raw & 0x80000000)) {
                    deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, child->a.data, (child->a.rawValue() & 0x3fffffff) * 0x30, 0x15);
                }
                __dl__FPv(child);
            }
        }
        if (!(self->a.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->a.data, self->a.rawValue() << 2, 0x15);
        }
        self->a.data = 0;
        self->a.size = 0;
        self->a.raw = (self->a.raw & 0x40000000) | 0x80000000;
        if (!(self->b.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->b.data, self->b.rawValue() << 3, 0x15);
        }
        self->b.data = 0;
        self->b.size = 0;
        self->b.raw = (self->b.raw & 0x40000000) | 0x80000000;
        List* list = getArrayIKController__11phInterfaceFv(lbl_8049DEC8[0]);
        int index;
        int byteOffset;
        index = 0;
        byteOffset = 0;
        for (int j = 0; j < list->size; byteOffset += 4, index++, j++) {
            if (*(Object**)((char*)list->data + byteOffset) == self) {
                if (list->sizeValue() == 1) {
                    if (!(list->raw & 0x80000000)) {
                        deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, list->data, list->rawValue() << 2, 0x15);
                    }
                    list->data = 0;
                    list->size = 0;
                    list->raw = (list->raw & 0x40000000) | 0x80000000;
                } else {
                    list->size--;
                    list->data[index] = list->data[list->size];
                }
                break;
            }
        }
        relAll__11phContainerFv(self->p);
        __dt__11phContainerFv(self->p, 1);
        if ((unsigned int)self + 0x14 != 0 && !(self->b.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->b.data, self->b.rawValue() << 3, 0x15);
        }
        if ((unsigned int)self + 8 != 0 && !(self->a.raw & 0x80000000)) {
            deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, self->a.data, self->a.rawValue() << 2, 0x15);
        }
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}
}

// TODO: clean up, give variables real names
namespace jj_80098388 {
extern "C" float lbl_805A1D38;
struct S {
    int a;
    short b, c, d, e;
    float f0 __attribute__((aligned(16)));
    float f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18, f19;
    S() {}
    S(const S& o) { *this = o; }
    S& operator=(const S& o) {
        a = o.a; b = o.b; c = o.c; d = o.d; e = o.e;
        f0 = o.f0; f1 = o.f1; f2 = o.f2; f3 = o.f3; f4 = o.f4; f5 = o.f5;
        f6 = o.f6; f7 = o.f7; f8 = o.f8; f9 = o.f9; f10 = o.f10; f11 = o.f11;
        f12 = o.f12; f13 = o.f13; f14 = o.f14; f15 = o.f15; f16 = o.f16;
        f17 = o.f17; f18 = o.f18; f19 = o.f19;
        return *this;
    }
};
struct Obj { char pad[0x10]; S s; };
struct Mgr { char pad[8]; Obj** objs; };
extern "C" void setToeAngle__14phIkControllerFif(Mgr* m, int i, float v) {
    Obj* o = m->objs[i];
    S tmp = o->s;
    tmp.f16 = tmp.f17 = lbl_805A1D38 * v;
    o->s = tmp;
}
}


// setHeelPoint
extern "C" void fn_80097C94(phIkController* self, int idx, const f32* pos) {
    phIkTwoJointSolver* solver = self->m_solvers[idx];
    phIkSetupCopy info = phIkSetup(solver);
    hkReal z = pos[2];
    hkReal y = pos[1];
    hkReal x = pos[0];
    info.v30 = hkVector4(x, y, z, 0.0f);
    phIkSetup(solver) = info;
}

// setToePoint
extern "C" void fn_80097E94(phIkController* self, int idx, const f32* pos) {
    phIkTwoJointSolver* solver = self->m_solvers[idx];
    phIkSetupCopy info = phIkSetup(solver);
    hkReal z = pos[2];
    hkReal y = pos[1];
    hkReal x = pos[0];
    info.v40 = hkVector4(x, y, z, 0.0f);
    phIkSetup(solver) = info;
}

// Reciprocal square root (one Newton step on the estimate), +infinity for x <= 0; same as in ph_math.cpp.
// BYTES: the estimate is held in a double, so its rounding gets a register of its own.
static inline hkReal phSqrtInverse(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double e = __frsqrte(x);
    hkReal r = (hkReal)e;
    return (0.5f * r) * (3.0f - r * (x * r));
}

// Sets the solver's ground normal (w kept) and scales it to unit length.
void phIkController::setNormal(int idx, const f32* normal) {
    phIkTwoJointSolver* solver = m_solvers[idx];
    solver->m_normal.x = normal[0];
    solver->m_normal.y = normal[1];
    solver->m_normal.z = normal[2];
    hkVector4& n = solver->m_normal;
    hkReal inv = 0.0f;
    hkReal lenSq = n.lengthSquared3();
    if (lenSq != inv) {
        inv = phSqrtInverse(lenSq);
    }
    n.mul4(inv);
}

// Havok skeleton utilities (hkSkeletonUtils.o, lane C; declared here until a header exists).
struct hkSkeletonUtils {
    static s16 findBoneWithName(const hkSkeleton& skeleton, const char* name,
                                    int (*compare)(const char*, const char*));
    static void getDescendants(const hkSkeleton& skeleton, s16 bone, hkArray<s16>& descendants);
};

// HYPOTHESIS: hkString's shared empty representation (bss).
extern hkString::Rep lbl_80532470;

// hkString with its inline constructor from a C string and its inline destructor.
struct phIkString : hkString {
    bool startsWith(const char* prefix) const {
        hkBool result = beginsWith(prefix);
        return result.m_bool != 0;
    }

    phIkString(const char* s) {
        if (s != NULL) {
            int length = hkString::strLen(s);
            hkString::Rep* rep = hkString::Rep::create(length);
            m_string = (char*)rep + sizeof(hkString::Rep);
            hkString::memCpy(m_string, s, length + 1);
        } else {
            m_string = (char*)&lbl_80532470 + sizeof(hkString::Rep);
            lbl_80532470.unk8++;
        }
    }
    ~phIkString() {
        hkString::Rep* rep = (hkString::Rep*)(m_string - sizeof(hkString::Rep));
        if (--rep->unk8 < 0) {
            hkString::Rep::freeMemory(rep);
        }
    }
};

// Owner of the Havok skeleton (HYPOTHESIS: the phContainer the controller's constructor creates).
struct phIkSkeletonOwner {
    u8 unk00[0x30];
    hkSkeleton* m_skeleton; // 0x30
};

// Entry of the controller's node table (0x14): a Havok bone and the matching model matrix id.
struct phIkNodeEntry {
    s16 m_hkIndex;
    u32 m_mtxId;

    phIkNodeEntry(s16 hkIndex, u32 mtxId) {
        m_hkIndex = hkIndex;
        m_mtxId = mtxId;
    }
};

static inline void phIkSolverConstruct(phIkTwoJointSolver* solver, phIkSetupCopy setup) {
    solver->unk00 = 0;
    solver->m_enable = 0;
    solver->unk02[0] = 1;
    solver->unk02[1] = 1;
    solver->m_inReach = 1;
    solver->unk05 = 1;
    solver->m_useStepDir = 0;
    phIkSetup(solver) = setup;
    ((phIkTwoJointSolver::SetupInfo*)((char*)solver + 0x70))->init();
    solver->m_normal = hkVector4(0.0f, 1.0f, 0.0f, 0.0f);
    *(hkVector4*)solver->m_stressRef = hkVector4(0.0f, 0.0f, 0.0f, 0.0f);
    solver->m_insideStepDir = hkVector4(0.0f, 0.0f, 0.0f, 0.0f);
    solver->m_reachScale = 1.0f;
    hkArrayBase* array = (hkArrayBase*)((char*)solver + 0x114);
    array->m_data = NULL;
    array->m_size = 0;
    array->m_capacityAndFlags = hkArrayBase::DONT_DEALLOCATE_FLAG;
}

// TODO: clean up: 97.36: the callee-saved registers are coloured differently (names 2 and 3, the flag, the model
// and the string lengths); the aligned dummy keeps the node entry on the stack as in the target.
// createIKSolverInit: a two-joint solver over the four named bones; returns its index.
extern "C" int fn_80096FB0(phIkController* self, const char* name0, const char* name1, const char* name2,
                           const char* name3, nw4r::g3d::ResMdl model, int useStepDir) {
    int dummy __attribute__((aligned(16))) = 0;
    phIkTwoJointSolver::SetupInfo info;
    info.init();
    info.unk04[0] = hkSkeletonUtils::findBoneWithName(*((phIkSkeletonOwner*)self->unk04)->m_skeleton, name0, NULL);
    info.unk04[1] = hkSkeletonUtils::findBoneWithName(*((phIkSkeletonOwner*)self->unk04)->m_skeleton, name1, NULL);
    info.unk04[2] = hkSkeletonUtils::findBoneWithName(*((phIkSkeletonOwner*)self->unk04)->m_skeleton, name2, NULL);
    info.unk04[3] = hkSkeletonUtils::findBoneWithName(*((phIkSkeletonOwner*)self->unk04)->m_skeleton, name3, NULL);
    phIkString string0(name0);
    phIkString string1(name1);
    phIkString string2(name2);
    phIkString string3(name3);
    bool all = false;
    bool three = false;
    bool two = false;
    if (string0.startsWith("L") && string1.startsWith("L")) {
        two = true;
    }
    if (two && string2.startsWith("L")) {
        three = true;
    }
    if (three && string3.startsWith("L")) {
        all = true;
    }
    if (all) {
        info.unk00 = 0;
    } else {
        all = false;
        three = false;
        two = false;
        if (string0.startsWith("R") && string1.startsWith("R")) {
            two = true;
        }
        if (two && string2.startsWith("R")) {
            three = true;
        }
        if (three && string3.startsWith("R")) {
            all = true;
        }
        if (all) {
            info.unk00 = 1;
        }
    }
    {
        hkArray<s16> descendants;
        s16 root = info.unk04[0];
        descendants.pushBack(root);
        hkSkeletonUtils::getDescendants(*((phIkSkeletonOwner*)self->unk04)->m_skeleton, root, descendants);
        for (int i = 0; i < descendants.getSize(); i++) {
            hkSkeleton* sk = ((phIkSkeletonOwner*)self->unk04)->m_skeleton;
            nw4r::g3d::ResNode node = model.GetResNode(*(const char**)sk->m_bones[descendants[i]]);
            nw4r::g3d::ResNode mtxNode = model.GetResNode((u32)(node.IsValid() ? node.ptr()->m_nodeIndex : 0));
            u32 mtxId = mtxNode.IsValid() ? mtxNode.ptr()->m_id : 0;
            phIkNodeEntry entry(descendants[i], mtxId);
            ((hkArray<phIkNodeEntry>*)&self->unk14)->pushBack(entry);
        }
    }
    phIkTwoJointSolver* solver = (phIkTwoJointSolver*)operator new(0x120, Heaps::Physics);
    if (solver != NULL) {
        phIkSolverConstruct(solver, *(phIkSetupCopy*)&info);
    }
    hkArray<phIkTwoJointSolver*>& solvers = *(hkArray<phIkTwoJointSolver*>*)&self->m_solvers;
    solvers.pushBack(solver);
    solver->m_useStepDir = useStepDir != 0;
    return solvers.indexOf(solver);
}
