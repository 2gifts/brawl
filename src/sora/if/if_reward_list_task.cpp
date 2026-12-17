#define MT_VEC3F_MUL_INLINE
#include <gf/gf_file_io_handle.h>
#include <gf/gf_task.h>
#include <ut/ut_list.h>
#include <gf/gf_pad_status.h>
#include <mu/mu_object.h>
#include <snd/snd_system.h>
#include <nw4r/math/math_arithmetic.h>
#include <types.h>
#include <if/if_reward_list_task.h>
#include <if/if_utility.h>
#include <mu/mu_msg.h>
#include <ty/ty_seal_listmng.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <snd/snd_bgm.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_model.h>
#include <nw4r/g3d/g3d_scnmdlexpand.h>

// Function bodies below are taken from https://github.com/jj-link/brawl.

// TODO: clean up, give variables real names
extern "C" void fn_800F851C(int* p) {
    *p = 0;
}

IfRewardListTask::Panel::Panel() {
}

IfRewardListTask::Panel::~Panel() {
}

void IfRewardListTask::detachDialogMsg() {
    if (unk340.get() != NULL) {
        for (int message = 0; message < 2; ++message) {
            unk340->detachMuObject(unk268.get());
        }
    }
}

// muMenuController::main (the map name); include/mu/mu_menu_controller.h calls it by this stand-in name.
extern "C" void fn_800B9984(muMenuController* controller);

void IfRewardListTask::processDefault() {
    if (!unk101) {
        if (!utility::Loader::isLoadFinish()) {
            return;
        }
        createModel();
        initMsg();
        unk101 = true;
    }
    fn_800B9984(&unk48);
    controllProc();
    if (unk100) {
        updateScroll();
    }
}

char lbl_8045BF8C[21] = "MenCollDisply01.%03d";
char lbl_8045BFA4[17] = "Figure_Dammy_Mat";
char lbl_8045BFB8[15] = "Seal_Sammy_Mat";
char lbl_8059E468[6] = "pos00";
char lbl_8059E470[8] = "";
extern const float lbl_805A26A0;

// TODO: clean up, give variables real names
namespace jj_800F8680 {
extern "C" {
void __dt__5MuMsgFv(void*, int);
void __dl__FPv(void*);
}

// TODO: clean up, give variables real names
extern "C" void* fn_800F8680(void** p, int n) {
    if (p) {
        __dt__5MuMsgFv(*p, 1);
        if (n > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}
}

namespace jj_800F7CCC {
extern "C" void* __nw__FUlQ25Heaps8HeapType(unsigned long, int);
extern "C" void* fn_800F7D30(void*, int, int, int);

// TODO: clean up, give variables real names
extern "C" void* fn_800F7CCC(int a, int b, int c) {
    void* p = __nw__FUlQ25Heaps8HeapType(0x27ac, 0x2a);
    if (p != 0) {
        p = fn_800F7D30(p, a, b, c);
    }
    return p;
}
}

// TODO: clean up, give variables real names
namespace jj_800F86DC {

extern "C" {

void __dt__5MuMsgFv(void*, int);
void detachMuObject__5MuMsgFP8MuObject(void*, void*);
void clear__Q27utility8AutoFileFv(void*, void*);
void __dt__Q216IfRewardListTask5PanelFv(void*);
void fn_800F8680(void*);
void Destroy__Q34nw4r3g3d6G3dObjFv(void*);
void __destroy_arr(void*, void*, int, int);
void release__14gfFileIOHandleFv(void*);
void __dt__14gfFileIOHandleFv(void*, int);
void __dt__6gfTaskFv(void*, int);
void __dl__FPv(void*);
void removeExist__6utListFP10utListNode(void*, void*);

extern char lbl_8045BFC8[];
extern char lbl_8045B4B8[];
extern char lbl_8049E550[];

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

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void* fn_800F86DC(void* self, int arg1) {
    char* s = (char*)self;

    if (self != 0) {
        unsigned int j;
        unsigned int i;
        char* p;
        char* q;

        *(void**)(s + 0x3C) = lbl_8045BFC8;
        p = s;
        i = 0;
        do {
            q = s;
            j = 0;
            do {
                detachMuObject__5MuMsgFP8MuObject(*(void**)(p + 0x334), *(void**)(q + 0x274));
                j++;
                q += 0x18;
            } while (j < 8);
            i++;
            p += 4;
        } while (i < 3);

        if ((void*)(s + 0x378) != 0) {
            *(void**)(s + 0x384) = lbl_8045B4B8;
            clear__Q27utility8AutoFileFv(s + 0x378, lbl_8045B4B8);
            release__14gfFileIOHandleFv(s + 0x388);
            __dt__14gfFileIOHandleFv(s + 0x388, -1);
            if ((void*)(s + 0x378) != 0) {
                if ((void*)(s + 0x378) != 0) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x378);
                    *(void**)(s + 0x380) = 0;
                    if ((void*)(s + 0x378) != 0) {
                        if (*(void**)(s + 0x380) != 0) {
                            removeExist__6utListFP10utListNode(0, s + 0x378);
                            *(void**)(s + 0x380) = 0;
                        }
                    }
                }
            }
        }

        if ((void*)(s + 0x360) != 0) {
            *(void**)(s + 0x36C) = lbl_8045B4B8;
            clear__Q27utility8AutoFileFv(s + 0x360, lbl_8045B4B8);
            release__14gfFileIOHandleFv(s + 0x370);
            __dt__14gfFileIOHandleFv(s + 0x370, -1);
            if ((void*)(s + 0x360) != 0) {
                if ((void*)(s + 0x360) != 0) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x360);
                    *(void**)(s + 0x368) = 0;
                    if ((void*)(s + 0x360) != 0) {
                        if (*(void**)(s + 0x368) != 0) {
                            removeExist__6utListFP10utListNode(0, s + 0x360);
                            *(void**)(s + 0x368) = 0;
                        }
                    }
                }
            }
        }

        if ((void*)(s + 0x348) != 0) {
            *(void**)(s + 0x354) = lbl_8045B4B8;
            clear__Q27utility8AutoFileFv(s + 0x348, lbl_8045B4B8);
            release__14gfFileIOHandleFv(s + 0x358);
            __dt__14gfFileIOHandleFv(s + 0x358, -1);
            if ((void*)(s + 0x348) != 0) {
                if ((void*)(s + 0x348) != 0) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x348);
                    *(void**)(s + 0x350) = 0;
                    if ((void*)(s + 0x348) != 0) {
                        if (*(void**)(s + 0x350) != 0) {
                            removeExist__6utListFP10utListNode(0, s + 0x348);
                            *(void**)(s + 0x350) = 0;
                        }
                    }
                }
            }
        }

        if ((void*)(s + 0x340) != 0) {
            __dt__5MuMsgFv(*(void**)(s + 0x340), 1);
        }

        __destroy_arr(s + 0x334, fn_800F8680, 4, 3);
        __destroy_arr(s + 0x274, __dt__Q216IfRewardListTask5PanelFv, 0x18, 8);

        if ((void*)(s + 0x270) != 0) {
            void* o = *(void**)(s + 0x270);
            if (o != 0) {
                Destroy__Q34nw4r3g3d6G3dObjFv(o);
            }
            *(void**)(s + 0x270) = 0;
        }

        if ((void*)(s + 0x26C) != 0) {
            void* o = *(void**)(s + 0x26C);
            if (o != 0) {
                ((gfVCallProbe*)o)->f(1);
            }
        }

        if ((void*)(s + 0x268) != 0) {
            void* o = *(void**)(s + 0x268);
            if (o != 0) {
                ((gfVCallProbe*)o)->f(1);
            }
        }

        if ((void*)(s + 0x264) != 0) {
            void* o = *(void**)(s + 0x264);
            if (o != 0) {
                Destroy__Q34nw4r3g3d6G3dObjFv(o);
            }
            *(void**)(s + 0x264) = 0;
        }

        if ((void*)(s + 0x24C) != 0) {
            *(void**)(s + 0x258) = lbl_8045B4B8;
            clear__Q27utility8AutoFileFv(s + 0x24C, lbl_8045B4B8);
            release__14gfFileIOHandleFv(s + 0x25C);
            __dt__14gfFileIOHandleFv(s + 0x25C, -1);
            if ((void*)(s + 0x24C) != 0) {
                if ((void*)(s + 0x24C) != 0) {
                    removeExist__6utListFP10utListNode(lbl_8049E550, s + 0x24C);
                    *(void**)(s + 0x254) = 0;
                    if ((void*)(s + 0x24C) != 0) {
                        if (*(void**)(s + 0x254) != 0) {
                            removeExist__6utListFP10utListNode(0, s + 0x24C);
                            *(void**)(s + 0x254) = 0;
                        }
                    }
                }
            }
        }

        __dt__6gfTaskFv(s, 0);
        if (arg1 > 0) {
            __dl__FPv(s);
        }
    }

    return self;
}

}
}

void IfRewardListTask::initMsg() {
    GXColor colors[3] = {
        {0x00, 0x74, 0x62, 0x00},
        {0x99, 0x18, 0x00, 0x00},
        {0x29, 0x24, 0x87, 0x00},
    };
    for (int i = 0; i < sizeof(colors) / sizeof(colors[0]); i++) {
        muAutoPtr<MuMsg>& msg = unk334[i];
        msg.reset(MuMsg::create(5, Heaps::MenuInstance, Heaps::MenuResource));
        msg->allocMsgBuf(0x100, 8);
        switch (i) {
        case 0:
            msg->setMsgData(unk390[0] != NULL ? unk390[0] : unk348.m_handle.getBuffer());
            break;
        case 1:
            msg->setMsgData(unk390[1] != NULL ? unk390[1] : unk360.m_handle.getBuffer());
            break;
        case 2:
            msg->setMsgData(unk390[2] != NULL ? unk390[2] : unk378.m_handle.getBuffer());
            break;
        }
        for (u32 j = 0; j < 8; j++) {
            msg->attachScnMdlSimple(j, unk274[j].unk0->m_sceneModel, 0, 0.0625f);
            msg->setFontColor(j, colors[i].r, colors[i].g, colors[i].b, 0xFF);
            msg->setAlignMode(j, MuMsg::Align_Left);
        }
    }
    if (unkF8 != 0) {
        unk340.reset(MuMsg::create(1, Heaps::MenuInstance, Heaps::MenuResource));
        unk340->allocMsgBuf(0x100, 8);
        unk340->setMsgData(unk344);
        int msgs[3][2] = {{0, 0}, {0, 1}, {3, 0}};
        int nums[3] = {0, 2, 1};
        for (int i = 0; i < nums[unkF8]; i++) {
            unk340->attachScnMdlSimple(i, unk268->m_sceneModel, i, 0.0625f);
            unk340->setFontColor(i, 0, 0, 0, 0xFF);
            unk340->setAlignMode(i, MuMsg::Align_Center);
            unk340->printIndex(i, msgs[unkF8][i], NULL);
        }
    }
}

namespace jj_800F9A14 {

extern "C" {
gfPadStatus fn_800B9F90(void* a, int flag);
}

extern const f32 lbl_805A2678;
extern const f32 lbl_805A2680;
extern const f32 lbl_805A2684;
extern const f32 lbl_805A2688;
extern const f32 lbl_805A268C;
extern const f32 lbl_805A2690;

struct Self {
    char _0x0[0x48];
    char m_input[0x8];
    int m_50;
    char _0x54[0x4];
    int m_58;
    char _0x5c[0x9c];
    int m_state;
    f32 m_fc;
    u8 m_flags;
    char _0x101[0x167];
    MuObject* m_mu;
    char _0x26c[0x1138];
    u16 m_13a4;
    char _0x13a6[0x1404];
    u16 m_27aa;
};

static inline f32 lowerClamp(f32 value, f32 lo) {
    return nw4r::math::FSelect(value - lo, value, lo);
}

// TODO: clean up, give variables real names
extern "C" int fn_800F9A14(Self* self) {
    gfPadStatus in = fn_800B9F90(self->m_input, 0);

    if (self->m_state != 0) {
        if (in.m_buttonsPressedThisFrame.bits & 0x100) {
            g_sndSystem->playSE((SndID)(((self->m_flags >> 6) & 1) ? 0x13 : 1), -1, 0, 0, -1);
            return 1;
        }
        if (in.m_buttonsPressedThisFrame.bits & 0x200) {
            g_sndSystem->playSE((SndID)2, -1, 0, 0, -1);
            g_sndSystem->playSE((SndID)6, -1, 0, 0, -1);
            switch (self->m_state) {
            case 0:
                break;
            case 1:
                if ((self->m_flags >> 6) & 1) {
                    g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                }
                /* fallthrough */
            case 2:
                self->m_flags = (u8)(self->m_flags & ~0x40);
                self->m_mu->setFrameMatCol(lbl_805A2680);
                break;
            }
            return 1;
        }
    }

    if (self->m_58 & 1) {
        switch (self->m_state) {
        case 0:
            break;
        case 1:
            if (((u32)((self->m_flags >> 6) & 1)) != 1) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            }
            /* fallthrough */
        case 2:
            self->m_flags = (u8)(self->m_flags | 0x40);
            self->m_mu->setFrameMatCol(lbl_805A2678);
            break;
        }
    } else if (self->m_58 & 2) {
        switch (self->m_state) {
        case 0:
            break;
        case 1:
            if ((self->m_flags >> 6) & 1) {
                g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
            }
            /* fallthrough */
        case 2:
            self->m_flags = (u8)(self->m_flags & ~0x40);
            self->m_mu->setFrameMatCol(lbl_805A2680);
            break;
        }
    } else if (!(self->m_50 & 3)) {
        f32 speed;
        if (in.m_buttonsCurrentFrame2.bits & 8) {
            speed = lbl_805A2684;
        } else if (in.m_buttonsCurrentFrame2.bits & 4) {
            speed = lbl_805A2688;
        } else {
            speed = utility::adjustStick(in.m_stickY, lbl_805A2678, lbl_805A2680);
        }
        f32 old = self->m_fc;
        f32 next = old + lbl_805A268C * speed;
        f32 limit = (f32)self->m_27aa - lbl_805A2690;
        self->m_fc = nw4r::math::FSelect(next - limit, limit, next);

        f32 lo = (self->m_13a4 != 0) ? lbl_805A2684 : lbl_805A2678;
        self->m_fc = lowerClamp(self->m_fc, lo);
        if ((s32)old != (s32)self->m_fc) {
            g_sndSystem->playSE((SndID)7, -1, 0, 0, -1);
        }
    }
    return 0;
}
}

#include <gf/gf_3d_scene.h>
#include <stdio.h>
// TODO: clean up, give variables real names
namespace jj_800F96AC {

extern "C" {
void fn_800B9F90(void* out, void* arg, int flag);
int isNodeAnimFinished__8MuObjectFv(void* obj);
int fn_800F9A14(void* self);
extern char lbl_8059E480[3];
extern char lbl_8059E484[3];
extern const f32 lbl_805A2680;
}

struct Name {
    char s[65];
};

struct Self {
    char pad0[0x48];
    char pad48[0xA8];
    int state;
    char padF4[4];
    int sub;
    char padFC[4];
    union {
        u8 flags;
        struct {
            u8 bit7 : 1;
            u8 bit6 : 1;
            u8 rest : 6;
        } bits;
    };
    char pad101[0x264 - 0x101];
    nw4r::g3d::ScnMdl* scn;
    MuObject* obj;
};

extern "C" void controllProc__16IfRewardListTaskFv(Self* self) {
    char padBuf[0x40];
    fn_800B9F90(padBuf, (char*)self + 0x48, 0);
    switch (self->state) {
    case 0x0:
        self->state = 0x12E;
        /* fallthrough */
    case 0x12E:
        self->state = 0x12F;
        break;
    case 0x12F:
        if ((self->flags >> 7) & 1) {
            g_gfSceneRoot->add(gfSceneRoot::Layer_Info, self->scn);
            MuObject* obj = self->obj;
            char* mdl = *(char**)((char*)obj + 8);
            int off = *(int*)(mdl + 0x3c);
            const char* src = off ? mdl + off : 0;
            Name n4;
            Name n3;
            Name n2;
            Name n1;
            n1.s[0] = 0;
            strcat(n1.s, src);
            n2 = n1;
            strcat(n2.s, lbl_8059E484);
            n3 = n2;
            sprintf(n3.s + strlen(n3.s), lbl_8059E480, 0);
            n4 = n3;
            obj->changeNodeAnimNIf(n4.s);
            switch (self->sub) {
            case 0:
                break;
            case 1:
                if ((self->flags >> 6) & 1) {
                    g_sndSystem->playSE((SndID)0, -1, 0, 0, -1);
                }
                /* fallthrough */
            case 2:
                self->flags &= ~0x40;
                self->obj->setFrameMatCol(lbl_805A2680);
                break;
            }
            self->state = 0x137;
        }
        break;
    case 0x137:
        if (isNodeAnimFinished__8MuObjectFv(self->obj)) {
            self->state = 0x13D;
        }
        break;
    case 0x13D:
        if (fn_800F9A14(self)) {
            MuObject* obj = self->obj;
            char* mdl = *(char**)((char*)obj + 8);
            int off = *(int*)(mdl + 0x3c);
            const char* src = off ? mdl + off : 0;
            Name n4;
            Name n3;
            Name n2;
            Name n1;
            n1.s[0] = 0;
            strcat(n1.s, src);
            n2 = n1;
            strcat(n2.s, lbl_8059E484);
            n3 = n2;
            sprintf(n3.s + strlen(n3.s), lbl_8059E480, 1);
            n4 = n3;
            obj->changeNodeAnimNIf(n4.s);
            self->state = 0x144;
        }
        break;
    case 0x144:
        if (isNodeAnimFinished__8MuObjectFv(self->obj)) {
            self->bits.bit7 = 0;
            g_gfSceneRoot->remove(self->scn);
            self->state = 0x12F;
        }
        break;
    }
}
}


#include <ty/ty_fig_listmng.h>

// Shows the picture and the name of a figure on a panel of the list (or takes them off it).
void IfRewardListTask::dispFigure(u32 index, u32 id, bool disp) {
    Panel& panel = unk274[index];
    if (disp) {
        tyFigListData* data = unk39C->getFigDataId(id);
        unk334[0]->printIndex(index, data->unk14, NULL);
        int texIdx = data->bilTexIdx;
        u32 file = texIdx / 10;
        if (file < 0x40) {
            nw4r::g3d::ResFile res = unk14C[file];
            if (res.ptr() != NULL) {
                char name[0x40];
                sprintf(name, lbl_8045BF8C, texIdx);
                const nw4r::g3d::ResTexData* tex = res.GetResTex(name).ptr();
                if (tex != NULL) {
                    Vec3f scale = Vec3f(tex->m_width, tex->m_height, 10.0f) * 0.1f;
                    panel.unk8->setObjScale(&scale);
                    MuObject* obj = panel.unk8.get();
                    obj->changeMaterialTex(obj->m_resMdl.GetResMat(lbl_8045BFA4)->m_id, name, &res);
                    panel.unk14->PushBack(panel.unk8->m_sceneModel, lbl_8059E468);
                    panel.unk14->PushBack(panel.unk4->m_sceneModel, lbl_8059E468);
                }
            }
        }
    } else {
        panel.unk8->m_sceneModel->DetachFromParent();
        panel.unk4->m_sceneModel->DetachFromParent();
        unk334[0]->printf(index, lbl_8059E470);
    }
}

// Shows the picture and the name of a seal on a panel of the list (or takes them off it).
void IfRewardListTask::dispSeal(u32 index, u32 id, bool disp) {
    Panel& panel = unk274[index];
    if (disp) {
        if (id <= unk3A0->unk2EF4) {
            char* data = static_cast<char*>(unk3A0->getSealDataId(id));
            if (data != NULL) {
                char name[0x40];
                strcpy(name, *reinterpret_cast<const char**>(data + 8));
                name[strlen(name) - 6] = '\0';
                const nw4r::g3d::ResTexData* tex = unk148.GetResTex(name).ptr();
                if (tex != NULL) {
                    Vec3f scale = Vec3f(tex->m_width, tex->m_height, 10.0f) * 0.1f;
                    panel.unkC->setObjScale(&scale);
                    MuObject* obj = panel.unkC.get();
                    obj->changeMaterialTex(obj->m_resMdl.GetResMat(lbl_8045BFB8)->m_id, name, &unk148);
                    panel.unk14->PushBack(panel.unkC->m_sceneModel, lbl_8059E468);
                    unk334[1]->printIndex(index, *reinterpret_cast<u32*>(data + 0xC), NULL);
                }
            }
        }
    } else {
        panel.unkC->m_sceneModel->DetachFromParent();
        unk334[1]->printf(index, lbl_8059E470);
    }
}

// HYPOTHESIS: the scroll position does not go below the first line of the list.
static inline f32 clampLower(f32 value, f32 lo) {
    return nw4r::math::FSelect(value - lo, value, lo);
}

// Opens the list at its top.
void IfRewardListTask::show() {
    if (!unk100) {
        unk100 = true;
        f32 limit = (f32)unk27AA - 6.0f;
        f32 scroll = 0.0f;
        unkFC = nw4r::math::FSelect(scroll - limit, limit, scroll);
        f32 lo = 0.0f;
        if (unk13A4 != 0) {
            lo = 0.5f;
        }
        unkFC = clampLower(unkFC, lo);
    }
}

// HYPOTHESIS: how many things a list holds.
bool IfRewardListTask::isLoadFinish() {
    bool sealLoaded = false;
    if (unk101 && unk3A0->isLoadFinish()) {
        sealLoaded = true;
    }
    bool figureLoaded = false;
    if (sealLoaded && unk39C->isLoadFinish()) {
        figureLoaded = true;
    }
    return figureLoaded;
}

static inline int getNum(const IfRewardListTask::Entry* list, const u16* count) {
    int num = 0;
    for (u32 i = 0; i < *count; i++) {
        num += list[i].m_num;
    }
    return num;
}

// Adds what was got to one of the lists and counts the lines of the list again.
void IfRewardListTask::add(u32 id, int num, Entry* list, u32 max, u16* count, const char* title) {
    if (max == *count) {
        return;
    }
    u32 i;
    for (i = 0; i < *count; i++) {
        if (id == list[i].m_id) {
            break;
        }
    }
    if (i >= *count) {
        list[*count].m_id = id;
        list[*count].m_num = 0;
        (*count)++;
    }
    list[i].m_num += num;

    unk27AA = 0;
    if (unk13A4 != 0) {
        unk27AA = 1;
        unk27AA += getNum(unk3A4, &unk13A4);
    }
    if (unk23A6 != 0) {
        if (unk27AA != 0) {
            unk27AA++;
        }
        unk27AA += getNum(unk13A6, &unk23A6);
    }
    if (unk27A8 != 0) {
        if (unk27AA != 0) {
            unk27AA++;
        }
        unk27AA += getNum(unk23A8, &unk27A8);
    }
}

// Shows the title of a song on a panel of the list.
// HYPOTHESIS: an inline of the original (the index and the id are evaluated before the panel is used).
static inline void dispBgm(IfRewardListTask* task, u32 index, u32 id) {
    IfRewardListTask::Panel& panel = task->unk274[index];
    panel.unk14->PushBack(panel.unk10->m_sceneModel, "pos00");
    sndBgmTitleData* data = lbl_805A01D8->getBgmTitleDataPlayId(id);
    if (data != NULL) {
        task->unk334[2]->printIndex(index, data->m_msgIndex, NULL);
    }
}

// Puts the lines of the list that the scroll position shows on the panels.
void IfRewardListTask::updateScroll() {
    f64 top;
    f32 frac = modf(unkFC, &top);
    int line = (f32)top;
    u32 row;
    int arrows = 0;
    f32 lo = (unk13A4 != 0) ? 0.5f : 0.0f;
    if (unkFC > lo) {
        arrows |= 2;
    }
    f32 limit = (f32)unk27AA - 6.0f;
    if (unkFC < limit) {
        arrows |= 1;
    }
    unk26C->setFrameVisible(arrows);

    for (int i = 0; i < sizeof(unk274) / sizeof(unk274[0]); i++) {
        f32 y = 4.0f * frac;
        Vec3f pos(0.0f, y - 4.0f * i, 0.0f);
        unk274[i].unk0->setTrans(&pos);
    }
    for (int i = 0; i < sizeof(unk274) / sizeof(unk274[0]); i++) {
        dispFigure(i, 0, false);
        dispSeal(i, 0, false);
        unk274[i].unk10->m_sceneModel->DetachFromParent();
        unk334[2]->printf(i, "");
    }

    row = 0;
    if (getNum(unk3A4, &unk13A4) != 0) {
        for (line--; line < 0; line++) {
            row++;
        }
    }
    for (int i = 0; i < unk13A4; i++) {
        for (line -= unk3A4[i].m_num; line < 0; line++) {
            if (row >= 8) {
                return;
            }
            dispFigure(row++, unk3A4[i].m_id, true);
        }
    }
    if (getNum(unk3A4, &unk13A4) != 0) {
        for (line--; line < 0; line++) {
            row++;
        }
    }
    for (int i = 0; i < unk23A6; i++) {
        for (line -= unk13A6[i].m_num; line < 0; line++) {
            if (row >= 8) {
                return;
            }
            dispSeal(row++, unk13A6[i].m_id, true);
        }
    }
    if (getNum(unk13A6, &unk23A6) != 0) {
        for (line--; line < 0; line++) {
            row++;
        }
    }
    for (int i = 0; i < unk27A8; i++) {
        for (line -= unk23A8[i].m_num; line < 0; line++) {
            if (row >= 8) {
                return;
            }
            dispBgm(this, row++, unk23A8[i].m_id);
        }
    }
}
