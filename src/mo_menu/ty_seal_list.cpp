#include <types.h>

#define MT_VEC3F_ADD_Z_FRESH
#define MT_VEC3F_ADD_Z_FRESH_RIGHT_Z_FIRST
#include <mu/mu_msg.h>
#include <mu/menu.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_file_io_handle.h>
#include <stdio.h>
#include <revolution/OS/OSError.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_pad_status.h>
// TODO: clean up, give variables real names
namespace jj_EEBC {
inline void clearWords(int* p, int* e) { do { *p=0; ++p; } while (p<e); }
extern "C" {
void* __ct__6gfTaskFPCcQ26gfTask8Categoryiib(void*, const char*, int, int, int, bool);
void fn_800B96E8(void*, int);
void __ct__14gfFileIOHandleFv(void*);
void __dt__14gfFileIOHandleFv(void*);
void __construct_array(void*, void (*)(void*), void (*)(void*), unsigned long, int);
void* create__16muObjProcessTaskFQ25Heaps8HeapType(int);
void* create__8MenuRootFPCciPCc(const char*, int, const char*);
void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
void* __ct__21tySealListDataManagerFb(void*, int);
MuMsg* create__5MuMsgFUlQ25Heaps8HeapTypeUl(unsigned long, HeapType, unsigned long);
extern const char lbl_2_data_1608[], lbl_2_data_1618[];
extern char lbl_2_data_18E8[];
extern const char* lbl_2_data_16C8[];
extern void* lbl_2_bss_40;
void* __ct__14tySealListTaskFv(void* self) {
    const char** files;
    char* b=(char*)self;
    __ct__6gfTaskFPCcQ26gfTask8Categoryiib(self,lbl_2_data_1608,0x12,0xe,6,true);
    *(int*)(b+0x44)=0; *(void**)(b+0x3c)=lbl_2_data_18E8;
    *(int*)(b+0x48)=0; *(int*)(b+0x58)=0; b[0x5c]=0;
    fn_800B96E8(b+0x60,0xff);
    b[0x5164]=0; *(int*)(b+0x52d4)=0; *(int*)(b+0x52d8)=0;
    clearWords((int*)(b+0x52d8),(int*)(b+0x5358));
    *(int*)(b+0x5358)=0;
    __construct_array(b+0x5364,__ct__14gfFileIOHandleFv,__dt__14gfFileIOHandleFv,4,4);
    __construct_array(b+0x5394,__ct__14gfFileIOHandleFv,__dt__14gfFileIOHandleFv,4,32);
    b[0x5414]=0; b[0x2c]&=~2; *(int*)(b+0x31f4)=0;
    char* q=b;
    for(int i=0;i<25;i++){
        *(int*)(q+0x4194)=0;
        *(int*)(q+0x4198)=0;
        *(int*)(q+0x419c)=0;
        *(int*)(q+0x41a0)=0;
        *(int*)(q+0x41a4)=0;
        *(int*)(q+0x41a8)=0;
        *(int*)(q+0x41ac)=0;
        *(int*)(q+0x41b0)=0;
        *(int*)(q+0x41b4)=0;
        *(int*)(q+0x41b8)=0;
        *(int*)(q+0x41bc)=0;
        *(int*)(q+0x41c0)=0;
        *(int*)(q+0x41c4)=0;
        *(int*)(q+0x41c8)=0;
        *(int*)(q+0x41cc)=0;
        *(int*)(q+0x41d0)=0;
        *(int*)(q+0x41d4)=0;
        *(int*)(q+0x41d8)=0;
        *(int*)(q+0x41dc)=0;
        *(int*)(q+0x41e0)=0;
        *(int*)(q+0x41e4)=0;
        *(int*)(q+0x41e8)=0;
        *(int*)(q+0x41ec)=0;
        *(int*)(q+0x41f0)=0;
        *(int*)(q+0x41f4)=0;
        *(int*)(q+0x41f8)=0;
        *(int*)(q+0x41fc)=0;
        *(int*)(q+0x4200)=0;
        *(int*)(q+0x4204)=0;
        *(int*)(q+0x4208)=0;
        *(int*)(q+0x420c)=0;
        *(int*)(q+0x4210)=0;
        *(int*)(q+0x4214)=0;
        *(int*)(q+0x4218)=0;
        *(int*)(q+0x421c)=0;
        *(int*)(q+0x4220)=0;
        *(int*)(q+0x4224)=0;
        *(int*)(q+0x4228)=0;
        *(int*)(q+0x422c)=0;
        *(int*)(q+0x4230)=0;
        q+=0xa0;
    }
    char* p=(char*)create__16muObjProcessTaskFQ25Heaps8HeapType(0x2a);
    *(void**)(b+0x52c4)=p; *(void**)(p+0x40)=b+0x5168; *(int*)(p+0x44)=0x55;
    *(void**)(b+0x40)=create__8MenuRootFPCciPCc(lbl_2_data_1608,0x55,lbl_2_data_1618);
    void* obj=__nw__FUlQ25Heaps8HeapType(0x3eb4,0x2a);
    if(obj) obj=__ct__21tySealListDataManagerFb(obj,1);
    *(void**)(b+0x4c)=obj;
    {
        char* base=b; int count=0;
        while(count<80){
            *(int*)(base+0x5168)=0; count+=40;
            *(int*)(base+0x516c)=0;
            *(int*)(base+0x5170)=0;
            *(int*)(base+0x5174)=0;
            *(int*)(base+0x5178)=0;
            *(int*)(base+0x517c)=0;
            *(int*)(base+0x5180)=0;
            *(int*)(base+0x5184)=0;
            *(int*)(base+0x5188)=0;
            *(int*)(base+0x518c)=0;
            *(int*)(base+0x5190)=0;
            *(int*)(base+0x5194)=0;
            *(int*)(base+0x5198)=0;
            *(int*)(base+0x519c)=0;
            *(int*)(base+0x51a0)=0;
            *(int*)(base+0x51a4)=0;
            *(int*)(base+0x51a8)=0;
            *(int*)(base+0x51ac)=0;
            *(int*)(base+0x51b0)=0;
            *(int*)(base+0x51b4)=0;
            *(int*)(base+0x51b8)=0;
            *(int*)(base+0x51bc)=0;
            *(int*)(base+0x51c0)=0;
            *(int*)(base+0x51c4)=0;
            *(int*)(base+0x51c8)=0;
            *(int*)(base+0x51cc)=0;
            *(int*)(base+0x51d0)=0;
            *(int*)(base+0x51d4)=0;
            *(int*)(base+0x51d8)=0;
            *(int*)(base+0x51dc)=0;
            *(int*)(base+0x51e0)=0;
            *(int*)(base+0x51e4)=0;
            *(int*)(base+0x51e8)=0;
            *(int*)(base+0x51ec)=0;
            *(int*)(base+0x51f0)=0;
            *(int*)(base+0x51f4)=0;
            *(int*)(base+0x51f8)=0;
            *(int*)(base+0x51fc)=0;
            *(int*)(base+0x5200)=0;
            *(int*)(base+0x5204)=0;
            base+=0xa0;
        }
        int* tail=(int*)b+count;
        files=lbl_2_data_16C8;
        tail[0x145a]=0;
        tail[0x145b]=0;
        tail[0x145c]=0;
        tail[0x145d]=0;
        tail[0x145e]=0;
    }
    *(int*)(b+0x52bc)=0; *(int*)(b+0x52c0)=0; *(int*)(b+0x52d4)=0;
    *(int*)(b+0x5358)=0; *(int*)(b+0x52d8)=0;
    for(int i=0;i<31;i++) ((int*)(b+0x52dc))[i]=0;
    for(int i=0;i<32;i++) b[0x5374+i]=1;
    for(int i=0;i<6;i++) b[0x535c+i]=0;
    const char* names[4]={files[0],files[1],files[2],files[3]};
    unsigned int index=0; const char** name=names; int offset=0;
    do{
        ((gfFileIOHandle*)(b+0x5364+offset))->readRequest(*name,(HeapType)0x2b,0,0);
        ++name; ++index; offset+=4;
    }while(index<4);
    muMenu::loadMenuSound();
    MuMsg* msg=create__5MuMsgFUlQ25Heaps8HeapTypeUl(1,(HeapType)0x2a,0x2b);
    *(MuMsg**)(b+0x52c8)=msg; msg->allocMsgBuf(0x100,10);
    msg=create__5MuMsgFUlQ25Heaps8HeapTypeUl(2,(HeapType)0x2a,0x2b);
    *(MuMsg**)(b+0x52d0)=msg; msg->allocMsgBuf(0x80,3);
    fn_800B96E8(b+0x60,0xf0);
    CameraController::getInstance()->changeInput(CameraController::MenuFixed);
    lbl_2_bss_40=gfHeapManager::alloc((HeapType)0x2a,0x6400);
    return self;
}
}
}

// TODO: clean up, give variables real names
namespace jj_FB18 {
extern "C" {
void fn_800AEC70(void*);
void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
void* getBuffer__14gfFileIOHandleCFv(void*);
void free__13gfHeapManagerFPv(void*);
void release__14gfFileIOHandleFv(void*);
void __dt__5MuMsgFv(void*, int);
void fn_800AD87C(void*, int);
void exit__6gfTaskFv(void*);
void __destroy_arr(void*, void (*)(void*, int), unsigned long, unsigned long);
void __dt__14gfFileIOHandleFv(void*, int);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);
extern char lbl_2_data_18E8[];
extern void* lbl_2_bss_40;
}

class gfPad5CProbe {
public:
    char pad[0x5C];
};

class gfVCallProbe : public gfPad5CProbe {
public:
    virtual void f(int);
};

extern "C" {

void* __dt__14tySealListTaskFv(void* self, int arg1) {
    char* s = (char*)self;

    if (self != 0) {
        unsigned int i;
        char* p;
        char* q;

        *(void**)(s + 0x3C) = lbl_2_data_18E8;
        fn_800AEC70(*(void**)(s + 0x4C));

        p = s;
        i = 0;
        do {
            void* o = *(void**)(p + 0x52BC);
            if (o != 0) {
                Destroy__Q34nw4r3g3d6G3dObjFv(o);
                *(void**)(p + 0x52BC) = 0;
            }
            i++;
            p += 4;
        } while (i < 2);

        p = s;
        i = 0;
        do {
            void* o = *(void**)(p + 0x5168);
            if (o != 0) {
                if (o != 0) {
                    ((gfVCallProbe*)o)->f(1);
                }
                *(void**)(p + 0x5168) = 0;
            }
            i++;
            p += 4;
        } while (i < 0x55);

        q = s + 0x5364;
        i = 0;
        do {
            void* b = getBuffer__14gfFileIOHandleCFv(q);
            free__13gfHeapManagerFPv(b);
            release__14gfFileIOHandleFv(q);
            i++;
            q += 4;
        } while (i < 4);

        p = s;
        i = 0;
        do {
            void* o = *(void**)(p + 0x52D8);
            if (o != 0) {
                free__13gfHeapManagerFPv(o);
                *(void**)(p + 0x52D8) = 0;
            }
            i++;
            p += 4;
        } while (i < 0x20);

        if (lbl_2_bss_40 != 0) {
            free__13gfHeapManagerFPv(lbl_2_bss_40);
            lbl_2_bss_40 = 0;
        }

        __dt__5MuMsgFv(*(void**)(s + 0x52C8), 1);
        __dt__5MuMsgFv(*(void**)(s + 0x52D0), 1);
        fn_800AD87C(*(void**)(s + 0x4C), 1);
        exit__6gfTaskFv(*(void**)(s + 0x52C4));
        *(void**)(s + 0x52C4) = 0;
        exit__6gfTaskFv(*(void**)(s + 0x40));
        *(void**)(s + 0x40) = 0;

        __destroy_arr(s + 0x5394, __dt__14gfFileIOHandleFv, 4, 0x20);
        __destroy_arr(s + 0x5364, __dt__14gfFileIOHandleFv, 4, 4);

        __dt__6gfTaskFv(s, 0);
        if (arg1 > 0) {
            __dl__FPv(s);
        }
    }

    return self;
}

}
}

// TODO: clean up, give variables real names
namespace jj_10EC0 {

extern "C" {
extern char lbl_2_data_1398[];
extern char* lbl_2_data_878[];

int numberPrint__14tySealListTaskFv(void* self, char* out, unsigned int value, int width) {
    char buffer[128];
    const char* formats = lbl_2_data_1398;
    int digits;
    unsigned int place;
    int result;
    unsigned int i;
    unsigned int count;
    result = 0;
    place = 1;

    sprintf(out, formats + 0x408);
    digits = 0;

loop:
    if (value >= place) {
        unsigned int next = place * 10;
        result = sprintf(buffer, formats + 0x40c,
                         lbl_2_data_878[(value % next) / place], out);
        sprintf(out, formats + 0x414, buffer);
        place = next;
        digits++;
        goto loop;
    }

    if (digits < width) {
        count = width - digits;
        for (i = 0; i < count; i++) {
            result = sprintf(buffer, formats + 0x40c, lbl_2_data_878[11], out);
            sprintf(out, formats + 0x414, buffer);
        }
    }

    return result;
}
}
}

// TODO: clean up, give variables real names
namespace jj_114FC {
class MuMsg;

struct Sub {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13(void* a);
};

struct Mid {
    char pad[0x48];
    Sub* sub;
};

struct Arg {
    char pad[0xc];
    void* val;
};

struct Self {
    char pad0[0x40];
    Mid* mid;
    char pad44[0x517c - 0x44];
    Arg* a517c[5];
    char pad5190[0x5198 - 0x5190];
    Arg* a5198;
    Arg* a519c[8];
    Arg* a51bc[32];
    Arg* a523c[32];
    Sub* s52bc;
    char pad52c0[0x52c8 - 0x52c0];
    MuMsg* msg52c8;
    char pad52cc[4];
    MuMsg* msg52d0;
    char pad52d4[4];
    void* buf52d8[32];
    char pad5358[0x5414 - 0x5358];
    unsigned char flag5414;
};

extern "C" void printf__5MuMsgFUlPCce(MuMsg*, unsigned long, const char*, ...);
extern "C" void free__13gfHeapManagerFPv(void*);
extern "C" char lbl_2_data_17A0[];

extern "C" void clearSealPage__14tySealListTaskFv(Self* self) {
    int i;
    for (i = 6; i < 10; i++) {
        printf__5MuMsgFUlPCce(self->msg52c8, i, lbl_2_data_17A0);
    }
    printf__5MuMsgFUlPCce(self->msg52d0, 1, lbl_2_data_17A0);
    printf__5MuMsgFUlPCce(self->msg52d0, 2, lbl_2_data_17A0);
    for (i = 0; i < 5; i++) {
        self->s52bc->f13(self->a517c[i]->val);
    }
    for (i = 0; i < 32; i++) {
        self->mid->sub->f13(self->a51bc[i]->val);
        if (self->buf52d8[i]) {
            free__13gfHeapManagerFPv(self->buf52d8[i]);
            self->buf52d8[i] = 0;
        }
        self->mid->sub->f13(self->a523c[i]->val);
    }
    for (i = 0; i < 8; i++) {
        self->mid->sub->f13(self->a519c[i]->val);
    }
    self->mid->sub->f13(self->a5198->val);
    printf__5MuMsgFUlPCce(self->msg52d0, 0, lbl_2_data_17A0);
    self->flag5414 = 0;
}
}

// TODO: clean up, give variables real names
namespace jj_116AC {
extern "C" u32 getSealList__21tySealListDataManagerFUlUlPPv(s32*, u32, u32, s32*);
extern "C" char lbl_2_data_17BC[];
extern "C" char lbl_2_data_17C8[];
struct Entry { char pad[8]; const char* name; };
struct Object {
 char pad0[0x4c]; s32* source; char pad50[0xb8]; u32 index;
 Entry* entries[0xc3a]; u32 ids[0x3e8]; u32 counts[0x478];
 u8 flags[0x20]; gfFileIOHandle handles[0x20]; u8 loaded;
};
extern "C" void loadPage__14tySealListTaskFv(Object* obj) {
 char path[64];
 if (obj->loaded) { OSReport(lbl_2_data_17BC); return; }
 getSealList__21tySealListDataManagerFUlUlPPv(obj->source, 0x20, obj->ids[obj->index], (s32*)obj->entries);
 unsigned n = 0;
 unsigned j;
 unsigned k = 0;
 for (; n < 2; n++) {
  for (j = 0; j < obj->counts[obj->index + n]; j++) {
   sprintf(path, lbl_2_data_17C8, obj->entries[k]->name);
   obj->handles[k].readRequest(path, (HeapType)0x2b, 0, 0);
   obj->flags[k] = 0;
   k++;
  }
 }
 obj->loaded = 1;
}
}

// TODO: clean up, give variables real names
namespace jj_12C6C {

extern "C" void fn_800B9984(void*);

struct MenuMain {
    char padding[0x68];
    unsigned int current;
    unsigned int unknown;
    unsigned int pressed;
};

extern "C" void ctrlSetup__14tySealListTaskFv(MenuMain* self, gfPadStatus* output) {
    fn_800B9984((char*)self + 0x60);
    output->m_buttonsPressedThisFrame2.bits |= self->pressed;
    output->m_buttonsCurrentFrame2.bits |= self->current;

    for (int i = 0; i < 8; ++i) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(i, &status);
        if (status.m_error < 0)
            continue;

        switch (status.m_controllerType) {
        case gfPadType::WIIMOTE:
            if (status.m_buttonsCurrentFrame2.bits & 0x400000) {
                output->m_buttonsCurrentFrame2.bits = 0;
                output->m_buttonsPressedThisFrame2.bits = 0;

                if (status.m_buttonsPressedThisFrame.bits & 0x200)
                    output->m_buttonsPressedThisFrame.bits ^= 0x200;

                if ((status.m_buttonsPressedThisFrame2.bits & 0x10000) ||
                    (status.m_buttonsPressedThisFrame2.bits & 1)) {
                    output->m_buttonsPressedThisFrame2.bits |= 0x40;
                } else if ((status.m_buttonsPressedThisFrame2.bits & 0x20000) ||
                           (status.m_buttonsPressedThisFrame2.bits & 2)) {
                    output->m_buttonsPressedThisFrame2.bits |= 0x20;
                }

                if ((status.m_buttonsCurrentFrame2.bits & 0x10000) ||
                    (status.m_buttonsCurrentFrame2.bits & 1)) {
                    output->m_buttonsCurrentFrame2.bits |= 0x40;
                } else if ((status.m_buttonsCurrentFrame2.bits & 0x20000) ||
                           (status.m_buttonsCurrentFrame2.bits & 2)) {
                    output->m_buttonsCurrentFrame2.bits |= 0x20;
                }
            }
            break;

        case gfPadType::NUNCHUK:
            if (status.m_buttonsCurrentFrame2.bits & 0x40000)
                output->m_buttonsPressedThisFrame2.bits &= ~0x400;

            if ((status.m_buttonsPressedThisFrame2.bits & 0x10000) ||
                (status.m_buttonsPressedThisFrame2.bits & 0x80000)) {
                output->m_buttonsPressedThisFrame2.bits |= 0x40;
            } else if ((status.m_buttonsPressedThisFrame2.bits & 0x20000) ||
                       (status.m_buttonsPressedThisFrame2.bits & 0x1000)) {
                output->m_buttonsPressedThisFrame2.bits |= 0x20;
            }

            if ((status.m_buttonsCurrentFrame2.bits & 0x10000) ||
                (status.m_buttonsCurrentFrame2.bits & 0x80000)) {
                output->m_buttonsCurrentFrame2.bits |= 0x40;
            } else if ((status.m_buttonsCurrentFrame2.bits & 0x20000) ||
                       (status.m_buttonsCurrentFrame2.bits & 0x1000)) {
                output->m_buttonsCurrentFrame2.bits |= 0x20;
            }
            break;
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_12E60 {

struct MenuMain {
    char pad0[0x108];
    int unk108;
    char pad10C[0x200];
    unsigned int unk30C;
    unsigned char b310;
    char pad311[0x5164 - 0x311];
    unsigned char b5164;
};

extern "C" void ctrlSetup__14tySealListTaskFv(MenuMain* self, gfPadStatus* output);

extern "C" int isSkipOff__14tySealListTaskFv(MenuMain* self) {
    gfPadStatus status;
    if (self->b5164 == 0) {
        return 0;
    }
    g_gfPadSystem->getSysPadStatus(0xF0, &status);
    ctrlSetup__14tySealListTaskFv(self, &status);
    int v = self->unk108;
    if (v == 0) {
        goto ret1;
    }
    if (self->b310 != 0 && self->unk30C <= (unsigned)(v + 2)) {
    ret1:
        return 1;
    }
    if (status.m_buttonsCurrentFrame2.bits & 0x20) {
        return 0;
    }
    if (status.m_buttonsCurrentFrame2.bits & 0x40) {
        return 0;
    }
    if (status.m_buttonsCurrentFrame2.bits & 0x400) {
        return 0;
    }
    return (status.m_buttonsCurrentFrame2.bits & 0x800) == 0;
}
}

#include <gf/gf_application.h>
#include <gf/gf_keep_fb.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <mu/mu_menuroot.h>
#include <mu/mu_object.h>
#define TY_SEAL_LIST_TASK_IMPL
#include <ty/ty_seal_listmng.h>
#include <nw4r/g3d/g3d_scnmdl.h>

// HYPOTHESIS: expand the opaque task storage from ty/ty_seal_list.h locally.
// The page offsets and counts have 1000 entries each. Two pages share the 32 models.
class tySealListTask : public gfTask {
public:
    MenuRoot* unk40;
    s32 unk44;
    u32 unk48;
    tySealListDataManager* unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u8 unk5C;
    u8 unk5D[0x108 - 0x5D];
    s32 unk108;
    struct {
        u8 unk0[0x52];
        s16 unk52;
        s16 unk54;
        s16 unk56;
    }* unk10C[32];
    u8 unk18C[0x30C - 0x18C];
    u32 unk30C;
    u8 unk310;
    Vec3f unk314[1000];
    u32 unk31F4[1000];
    u32 unk4194[1000];
    Rect2D unk5134;
    Rect2D unk5144;
    float unk5154;
    float unk5158;
    float unk515C;
    u32 unk5160;
    u8 unk5164;
    MuObject* unk5168;
    MuObject* unk516C;
    MuObject* unk5170[10];
    MuObject* unk5198;
    MuObject* unk519C[8];
    MuObject* unk51BC[32];
    MuObject* unk523C[32];
    u8 unk52BC[0xC];
    MuMsg* unk52C8;
    u32 unk52CC;
    MuMsg* unk52D0;
    nw4r::g3d::ResFile unk52D4;
    nw4r::g3d::ResFile unk52D8[32];
    nw4r::g3d::ResFile unk5358;
    u8 unk535C[4];
    u8 unk5360;
    u8 unk5361;
    gfFileIOHandle unk5364[4];
    u8 unk5374[32];
    gfFileIOHandle unk5394[32];
    u8 unk5414;

    tySealListTask();
    virtual ~tySealListTask();
    virtual void processAnim();
    void calcSort();
    void calcSeal();
    bool selectSeal(int direction);
    void calcSetPage();
    void initMdlData();
    void drawSealData();
    u32 isSkipOff();
    void loadPage();
    void clearSealPage();
    void drawSealPage();
    void setLineMdl();
};
static_assert(sizeof(tySealListTask) == 0x5418, "Class is the wrong size!");

extern "C" MuAnimNameData lbl_2_data_154C;
extern "C" MuAnimNameData lbl_2_data_15F4;
extern "C" const char lbl_2_data_17B0[];

void tySealListTask::processAnim() {
    u32 i;
    char* names = jj_10EC0::lbl_2_data_1398;
    switch (unk44) {
    case 0:
        if (!unk5360) {
            if (!unk40->m_isLoaded) {
                return;
            }
            CameraController::getInstance()->changeInput(CameraController::MenuFixed);
            unk5360 = true;
        }
        if (!unk5361) {
            if (!unk4C->isLoadFinish()) {
                return;
            }
            unk5361 = true;
        }
        for (i = 0; i < 4; i++) {
            if (!unk535C[i] && unk5364[i].m_request) {
                if (!unk5364[i].isReady()) {
                    return;
                }
                unk535C[i] = true;
            }
        }
        if (!muMenu::isLoadFinishMenuSound()) {
            return;
        }
        unk52D4 = nw4r::g3d::ResFile(unk5364[0].getBuffer());
        nw4r::g3d::ResFile::Init(&unk52D4);
        unk5358 = nw4r::g3d::ResFile(unk5364[1].getBuffer());
        nw4r::g3d::ResFile::Init(&unk5358);
        unk52D4.Bind(unk5358);
        unk52C8->setMsgData(unk5364[3].getBuffer());
        unk52D0->setMsgData(unk5364[2].getBuffer());
        unk44 = 1;
        initMdlData();
        g_gfApplication->unkD0.endKeepScreen();
        g_sndSystem->playBGM(0x270C, 0, true);
        lbl_805A01D8->m_category = 45;
        break;
    case 1:
        if (unk5170[8]->m_modelAnim->getFrame() == 9.0f) {
            unk44 = 2;
            unk516C->getRect3D(&unk5134, names + 0x340, names + 0x348);
            unk516C->getRect3D(&unk5144, names + 0x350, names + 0x358);
            Vec3f pos;
            unk516C->getPos(&pos, names + 0x340);
            unk5154 = pos.m_z;
            unk5158 = unk5134.m_right - unk5134.m_left;
            unk515C = unk5134.m_up - unk5134.m_down;
        }
        break;
    case 2:
        calcSort();
        break;
    case 3:
        if (unk5170[8]->m_modelAnim->getFrame() == 19.0f) {
            unk44 = 11;
            g_gfApplication->unkD0.startKeepScreen();
        }
        break;
    case 4:
        if (unk516C->m_modelAnim->getFrame() == 19.0f) {
            unk44 = 5;
        }
        break;
    case 5:
        for (i = 0; i < 32; i++) {
            if (!unk5374[i] && unk5394[i].m_request) {
                if (!unk5394[i].isReady()) {
                    return;
                }
                unk5374[i] = true;
                u32 index = i;
                unk52D8[i] = nw4r::g3d::ResFile(unk5394[i].getBuffer());
                nw4r::g3d::ResFile::Init(&unk52D8[i]);
                unk5394[i].release();
                Vec3f scale(unk10C[i]->unk54 / 10.0f, unk10C[i]->unk56 / 10.0f, 1.0f);
                unk51BC[i]->setObjScale(&scale);
                if (!unk52D8[i].IsValid()) {
                    index = 0;
                } else {
                    unk51BC[i]->changeMaterialTex(names + 0x360, 0, &unk52D8[i]);
                    unk51BC[i]->changeMaterialTex(names + 0x36C, 0, &unk52D8[i]);
                }
                unk5374[index] = true;
            }
        }
        unk44 = 6;
        drawSealData();
        drawSealPage();
        break;
    case 6: {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(unk5C, &pad);
        MuObject* object = unk516C;
        float frame;
        if (pad.m_error) {
            frame = -1.0f;
        } else {
            switch (pad.m_controllerType) {
            case gfPadType::GCC: frame = 0.0f; break;
            case gfPadType::WII_CLASSIC: frame = 1.0f; break;
            case gfPadType::WIIMOTE: frame = 2.0f; break;
            case gfPadType::NUNCHUK: frame = 3.0f; break;
            default: frame = 4.0f; break;
            }
        }
        if (frame >= 0.0f) {
            object->setFrameFlg(frame, 4);
        }
        if (isSkipOff() == 1) {
            unk5164 = false;
            loadPage();
            if (unk44 == 6) {
                unk44 = 5;
            }
        } else {
            calcSeal();
        }
        break;
    }
    case 7:
        if (unk516C->m_modelAnim->getFrame() == 30.0f) {
            unk5170[8]->setAnimName((MuAnimNameData*)(names + 0x18), false);
        } else if (unk516C->m_modelAnim->getFrame() == 39.0f) {
            unk44 = 2;
        }
        break;
    case 8:
        if (isSkipOff() == 1) {
            unk5164 = false;
            loadPage();
            if (unk44 == 6) {
                unk44 = 5;
            }
        }
        if (unk5170[0]->m_modelAnim->getFrame() == 9.0f) {
            if (unk5164) {
                unk44 = 6;
            } else {
                unk44 = 5;
            }
            OSReport(names + 0x378, unk5164);
            unk40->scene->Remove(unk5170[0]->m_scnMdl);
        }
        break;
    case 9:
        if (isSkipOff() == 1) {
            unk5164 = false;
            loadPage();
            if (unk44 == 6) {
                unk44 = 5;
            }
        }
        if (unk5170[1]->m_modelAnim->getFrame() == 9.0f) {
            if (unk5164) {
                unk44 = 6;
            } else {
                unk44 = 5;
            }
            OSReport(names + 0x38C, unk5164);
            unk40->scene->Remove(unk5170[1]->m_scnMdl);
        }
        break;
    }
}

extern "C" MuAnimNameData lbl_2_data_13B0[];
extern "C" MuAnimNameData lbl_2_data_1438[];
extern "C" MuAnimNameData lbl_2_data_14D0[];

void tySealListTask::calcSort() {
    gfPadStatus pad;
    int modes[6] = {6, 1, 2, 7, 4, 5};
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    jj_12C6C::ctrlSetup__14tySealListTaskFv((jj_12C6C::MenuMain*)this, &pad);
    if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) ||
        (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_START)) {
        if (modes[unk58] != 5) {
            unk5160 = unk4C->unk2EFC;
            unk4C->sortData(modes[unk58], 0);
        } else {
            unk5160 = unk4C->unk2F04;
            if (unk5160) {
                unk4C->sortNew();
            } else {
                g_sndSystem->playSE((SndID)3, -1, 0, 0, -1);
            }
        }
        if (unk5160) {
            unk310 = false;
            unk108 = 0;
            unk30C = 0;
            unk54 = 0;
            for (u32 i = 0; i < 1000; i++) {
                unk4194[i] = 0;
            }
            calcSetPage();
            loadPage();
            if (unk310 && unk30C <= 2) {
                unk516C->setFrameVisible(0.0f);
            } else if (unk108 == 0) {
                unk516C->setFrameVisible(3.0f);
            } else if (unk310 && unk30C <= unk108 + 2) {
                unk516C->setFrameVisible(2.0f);
            } else {
                unk516C->setFrameVisible(1.0f);
            }
            unk5170[8]->setAnimName(&lbl_2_data_13B0[1], false);
            unk516C->setAnimName(lbl_2_data_1438, false);
            unk44 = 4;
            g_sndSystem->playSE((SndID)1, -1, 0, 0, -1);
            for (u32 i = 0; i < 8; i++) {
                g_gfPadSystem->getSysPadStatus((u16)i, &pad);
                if ((pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_A) ||
                    (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_START)) {
                    unk516C->setFrameTex(pad.m_controllerType);
                    unk5C = i;
                    break;
                }
            }
        }
    } else if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        unk44 = 11;
        g_gfApplication->unkD0.startKeepScreen();
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
        if (unk58) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            unk5170[9]->setFrameNode(--unk58);
        }
    } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
        if (unk58 < 5) {
            g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            unk5170[9]->setFrameNode(++unk58);
        }
    }
}

void tySealListTask::calcSeal() {
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(0xF0, &pad);
    jj_12C6C::ctrlSetup__14tySealListTaskFv((jj_12C6C::MenuMain*)this, &pad);
    if (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_B) {
        g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
        unk516C->setAnimName(&lbl_2_data_1438[1], false);
        clearSealPage();
        unk44 = 7;
        return;
    }

    if ((pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_R) ||
        (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_X)) {
        if (!(unk310 && unk30C <= unk108 + 2) && !(unk310 && unk30C <= 2)) {
            clearSealPage();
            unk54 = 0;
            unk108 += 2;
            if (!unk310) {
                calcSetPage();
            }
            unk5164 = true;
            unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5170[0]->m_scnMdl);
            unk5170[0]->setAnimName(&lbl_2_data_14D0[0], false);
            unk44 = 8;
            g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
        }
    } else if ((pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_L) ||
               (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_Y)) {
        if ((u32)unk108 >= 2) {
            clearSealPage();
            unk108 -= 2;
            u32 best = 0;
            u32 i;
            float right = unk314[unk31F4[unk108]].m_x;
            for (i = 1; i < unk4194[unk108] + unk4194[unk108 + 1]; i++) {
                if (right < unk314[unk31F4[unk108] + i].m_x) {
                    right = unk314[unk31F4[unk108] + i].m_x;
                    best = i;
                }
            }
            unk54 = best;
            unk5164 = true;
            unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5170[1]->m_scnMdl);
            unk5170[1]->setAnimName(&lbl_2_data_14D0[1], false);
            unk44 = 9;
            g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
        }
    }

    if (!((pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_L) ||
        (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_Y) ||
        (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_R) ||
        (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_X))) {
        if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_UP) {
            selectSeal(0);
        } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
            selectSeal(1);
        } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
            if (!selectSeal(2) && (u32)unk108 >= 2) {
                clearSealPage();
                unk108 -= 2;
                u32 best = 0;
                u32 i;
                float right = unk314[unk31F4[unk108]].m_x;
                for (i = 1; i < unk4194[unk108] + unk4194[unk108 + 1]; i++) {
                    if (right < unk314[unk31F4[unk108] + i].m_x) {
                        right = unk314[unk31F4[unk108] + i].m_x;
                        best = i;
                    }
                }
                unk54 = best;
                loadPage();
                unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5170[1]->m_scnMdl);
                unk5170[1]->setAnimName(&lbl_2_data_14D0[1], false);
                unk44 = 9;
                g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
            }
        } else if (pad.m_buttonsPressedThisFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
            if (!selectSeal(3) && !(unk310 && unk30C <= unk108 + 2) && !(unk310 && unk30C <= 2)) {
                clearSealPage();
                unk54 = 0;
                unk108 += 2;
                if (!unk310) {
                    calcSetPage();
                }
                loadPage();
                unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5170[0]->m_scnMdl);
                unk5170[0]->setAnimName(&lbl_2_data_14D0[0], false);
                unk44 = 8;
                g_sndSystem->playSE((SndID)0x1EE8, -1, 0, 0, -1);
            }
        }
    }
}

bool tySealListTask::selectSeal(int direction) {
    u32 best = 0;
    Vec2f axis, delta, origin;
    u32 count = unk4194[unk108] + unk4194[unk108 + 1];
    bool first = true;
    float bestScore;
    origin.m_y = unk314[unk54 + unk31F4[unk108]].m_y;
    origin.m_x = unk314[unk54 + unk31F4[unk108]].m_x;
    for (u32 i = 0; i < count; i++) {
        if (i == unk54) {
            continue;
        }
        const Vec3f& pos = unk314[i + unk31F4[unk108]];
        pos.xy()->sub(&origin, &delta);
        float distance = 0.5f * delta.length();
        delta.normalize();
        switch (direction) {
        case 0:
            axis.m_x = 0.0f;
            axis.m_y = 1.0f;
            if (first) {
                bestScore = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (bestScore >= 0.03535f) {
                    best = i;
                    first = false;
                }
            } else {
                float score = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (score > bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
            break;
        case 1:
            axis.m_x = 0.0f;
            axis.m_y = -1.0f;
            if (first) {
                bestScore = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (bestScore >= 0.03535f) {
                    best = i;
                    first = false;
                }
            } else {
                float score = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (score > bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
            break;
        case 2:
            axis.m_x = -1.0f;
            axis.m_y = 0.0f;
            if (first) {
                bestScore = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (bestScore >= 0.03535f) {
                    best = i;
                    first = false;
                }
            } else {
                float score = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (score > bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
            break;
        case 3:
            axis.m_x = 1.0f;
            axis.m_y = 0.0f;
            if (first) {
                bestScore = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (bestScore >= 0.03535f) {
                    best = i;
                    first = false;
                }
            } else {
                float score = (delta.m_x * axis.m_x + delta.m_y * axis.m_y) / distance;
                if (score > bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
            break;
        }
    }
    if (!first) {
        MuObject* selected = unk51BC[unk54];
        selected->m_scnMdl->SetPriorityDrawOpa(19);
        selected->m_scnMdl->SetPriorityDrawXlu(19);
        unk54 = best;
        drawSealData();
        g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
        return true;
    }
    return false;
}

void tySealListTask::drawSealPage() {
    if (unk310 && unk30C <= 2) {
        unk516C->setFrameVisible(0.0f);
    } else if (unk108 == 0) {
        unk516C->setFrameVisible(3.0f);
    } else if (unk310 && unk30C <= unk108 + 2) {
        unk516C->setFrameVisible(2.0f);
    } else {
        unk516C->setFrameVisible(1.0f);
    }

    u32 page, j, index;
    page = 0;
    index = 0;
    for (; page < 2; page++) {
        for (j = 0; j < unk4194[unk108 + page]; j++) {
            unk40->scene->Insert(unk40->scene->sceneItemsCount, unk51BC[index]->m_scnMdl);
            unk51BC[index]->setTrans(&unk314[index + unk31F4[unk108]]);
            if (unk4C->unk2724[unk4C->unk7E4[index + unk31F4[unk108]]]) {
                unk40->scene->Insert(unk40->scene->sceneItemsCount, unk523C[index]->m_scnMdl);
                unk523C[index]->setFrameVisible(1.0f);
                Vec3f pos;
                pos = unk314[index + unk31F4[unk108]];
                pos.m_y += unk10C[index]->unk52 / 10.0f;
                unk523C[index]->setTrans(&pos);
            }
            index++;
        }
    }
    for (u32 i = 0; i < 8; i++) {
        unk40->scene->Insert(unk40->scene->sceneItemsCount, unk519C[i]->m_scnMdl);
        unk519C[i]->setAnimName(&lbl_2_data_154C, false);
    }
    unk40->scene->Insert(unk40->scene->sceneItemsCount, unk5198->m_scnMdl);
    unk5198->setAnimName(&lbl_2_data_15F4, true);
}

void tySealListTask::setLineMdl() {
    float offsets[8][3] = {
        {0.0f, 0.4f, 0.0f}, {0.4f, 0.4f, 0.0f}, {0.4f, 0.0f, 0.0f}, {0.4f, -0.4f, 0.0f},
        {0.0f, -0.4f, 0.0f}, {-0.4f, -0.4f, 0.0f}, {-0.4f, 0.0f, 0.0f}, {-0.4f, 0.4f, 0.0f}
    };
    Vec3f pos;
    for (u32 i = 0; i < 8; i++) {
        unk519C[i]->changeMaterialTex(lbl_2_data_17B0, 0, &unk52D8[unk54]);
        pos.set(unk10C[unk54]->unk54 / 10.0f, unk10C[unk54]->unk56 / 10.0f, 1.0f);
        unk519C[i]->setObjScale(&pos);
        pos.set(offsets[i][0], offsets[i][1], offsets[i][2]);
        Vec3fAdd(&pos, &pos, &unk314[unk54 + unk31F4[unk108]]);
        unk519C[i]->setTrans(&pos);
    }
    pos = unk314[unk54 + unk31F4[unk108]];
    pos.m_y += unk10C[unk54]->unk52 / 10.0f;
    unk5198->setTrans(&pos);
    MuObject* selected = unk51BC[unk54];
    selected->m_scnMdl->SetPriorityDrawOpa(21);
    selected->m_scnMdl->SetPriorityDrawXlu(21);
}
