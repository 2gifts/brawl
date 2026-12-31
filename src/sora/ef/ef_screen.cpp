#define EF_SCREEN_UNIT // the fill and flash requests return efScreenHandle by value
#include <math.h>
#include <revolution/GX/GXTypes.h>
#include <mt/mt_matrix.h>
#include <gf/gf_camera.h>
#include <revolution/GX/GXHardware.h>
#include <types.h>
#include <ef/ef_screen.h>
#include <ef/ef_screen_handle.h>
#include <sr/sr_common.h>
// BYTES: fn_8005DA68 takes its minimum in the difference register.
#define MT_PSMINMAX_IN_PLACE
#include <mt/mt_ps_minmax.h>
#include <nw4r/math/math_arithmetic.h>
#include <revolution/OS/OSFastCast.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
efScreen* g_efScreen = 0;

void efScreen::create() {
    if (!g_efScreen) {
        g_efScreen = new (Heaps::System) efScreen();
    }
}

void efScreen::destroy() {
    if (g_efScreen) {
        delete g_efScreen;
    }
}

void efScreen::cancelFill(efScreenHandle* handle, float frames) {
    efScreenFillSlot& slot = m_fills[handle->unk0];
    slot.m_active = 1;
    slot.m_progress = 0.0f;
    slot.m_frames = frames;
    slot.m_current[0] = slot.m_to[0];
    slot.m_current[1] = slot.m_to[1];
    slot.m_current[2] = slot.m_to[2];
    slot.m_current[3] = slot.m_to[3];
    slot.m_from[0] = slot.m_to[0];
    slot.m_from[1] = slot.m_to[1];
    slot.m_from[2] = slot.m_to[2];
    slot.m_from[3] = 0;
}

// TODO: clean up, give variables real names
namespace jj_8005DC24 {
struct Entry { unsigned char pad0, active, pad2[2], priority, pad5[27]; };
struct Group { signed char pad, ids[16]; };
struct Object { Group groups[9]; char pad[3]; Entry entries[1]; };
extern "C" void fn_8005DCF8(Object*, Entry*);
// TODO: clean up, give variables real names
extern "C" void fn_8005DC24(Object* obj, int group) {
    Group* g = &obj->groups[group];
    int max = -1;
    int best = -1;
    for (int i = 0; i < 16; i++) {
        Entry* entry;
        signed char* p = &g->ids[i];
        int id = *p;
        if (id != -1) {
            entry = &obj->entries[id];
            if (entry->active) {
                int priority = entry->priority;
                if (priority >= max) {
                    max = priority;
                    best = id;
                }
            } else {
                *p = -1;
            }
        }
    }
    if (best >= 0) fn_8005DCF8(obj, &obj->entries[best]);
}
}

namespace jj_8005DCF8 {

struct Input {
    u8 pad[5];
    u8 mode;
    u8 pad2[10];
    float time;
    float period;
    GXColor color;
    GXColor other;
};

extern "C" void fn_8005E438(int, GXColor*);

// TODO: clean up, give variables real names
extern "C" void fn_8005DCF8(int arg0, Input* arg1) {
    switch (arg1->mode) {
    case 0: {
        float alpha;
        if (arg1->color.a == 0)
            alpha = 1.0f;
        else
            alpha = (float)arg1->color.a / 255.0f;
        float t = arg1->time;
        float s = (float)sin((6.2831854820251465f / arg1->period) * t - 1.5707963705062866f);
        GXColor color;
        color.r = arg1->color.r;
        color.g = arg1->color.g;
        color.b = arg1->color.b;
        color.a = (u8)(int)(alpha * (128.0f + 127.0f * s));
        GXColor copy = color;
        fn_8005E438(arg0, &copy);
        break;
    }
    case 2: {
        GXColor color = arg1->other;
        fn_8005E438(arg0, &color);
        break;
    }
    }
}
}

namespace jj_8005DE38 {
inline void shift(s32 i, u8* base) {
    for (; i < 15; ++i) base[i + 1] = base[i + 2];
}
inline void remove(u8* base, s32 value) {
    s32 i = 0;
    u32 count = *base;
    for (; i < count; ++i) {
        if ((s8)base[i + 1] == value) {
            shift(i, base);
            ((s8*)base)[16] = -1;
            --base[0];
            return;
        }
    }
}
// TODO: clean up, give variables real names
extern "C" void fn_8005DE38(u8* base, s32 index, s32 value) {
    base += index * 17;
    remove(base, value);
}
}

namespace jj_8005E438 {


extern "C" {

void GXSetCurrentMtx(int);
void GXLoadPosMtxImm(Matrix*, unsigned int);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int, int);
void GXSetVtxAttrFmt(int, int, int, int, int);
void GXSetZMode(int, int, int);
void GXSetBlendMode(int, int, int, int);
void GXBegin(int, int, int);
void gfDrawSetVtxPosColorPrimEnvironment__Fv(void);

extern "C" const float lbl_805A1948;
extern "C" const float lbl_805A194C;
extern "C" const float lbl_805A1950;

}

// TODO: clean up, give variables real names
extern "C" void fn_8005E438(int unused, u32* arg1) {
    Matrix sp8(true);
    sp8.setIdentity();

    float hx = lbl_805A1948;
    float hy = lbl_805A194C;
    float hz = hx;

    gfDrawSetVtxPosColorPrimEnvironment__Fv();
    gfCameraManager* mgr = gfCameraManager::getManager();
    mgr->getCamera(0)->setGX();
    float dist = mgr->getCamera(0)->m_near;
    if (dist >= hx) {
        hz = lbl_805A1950 + dist;
        float k = hz / hx;
        hx = hx * k;
        hy = hy * k;
    }

    GXSetCurrentMtx(0);
    GXLoadPosMtxImm(&sp8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(1, 9, 1, 4, 0);
    GXSetVtxAttrFmt(1, 0xB, 1, 5, 0);
    GXSetZMode(0, 7, 0);
    u32 color = *arg1;
    GXSetBlendMode(1, 4, 5, 0);
    GXBegin(0x98, 1, 4);

    WGPIPE.f = -hx;
    WGPIPE.f = hy;
    WGPIPE.f = -hz;
    WGPIPE.ui = color;
    WGPIPE.f = hx;
    WGPIPE.f = hy;
    WGPIPE.f = -hz;
    WGPIPE.ui = color;
    WGPIPE.f = -hx;
    WGPIPE.f = -hy;
    WGPIPE.f = -hz;
    WGPIPE.ui = color;
    WGPIPE.f = hx;
    WGPIPE.f = -hy;
    WGPIPE.f = -hz;
    WGPIPE.ui = color;
}
}

// TODO: clean up, give variables real names
namespace jj_8005D7D8 {
struct Color {
    unsigned char r, g, b, a;
    Color() {}
    Color(const Color& other) : r(other.r), g(other.g), b(other.b), a(other.a) {}
    Color& operator=(const Color& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }
};
struct gfCameraController_base { unsigned char id; char pad[3]; };
class gfCameraController : public gfCameraController_base {
public:
    virtual void slot0(int, Color);
};
struct Group { unsigned char count; signed char slots[16]; };
struct Data {
    unsigned char flag : 8;
    char pad[3];
    float duration;
    float time;
    Color start; // HYPOTHESIS: fills fade the drawn color from start to target (fn_8005DA68)
    Color target;
    Color color;
};
// HYPOTHESIS: a flash (type 0) uses the same words as a fill's Data for its cycle count, its period and one color
// (requestFlash).
struct FlashData {
    unsigned short cycles;
    char pad[2];
    float duration;
    float time;
    float period;
    Color color;
};
struct Entry {
    unsigned char unk0; unsigned char active : 8; unsigned char unk2 : 8; unsigned char group, unk4, type;
    char pad[2];
    union {
        Data data;
        FlashData flash;
    };
};
struct Self {
    Group groups[9];
    char pad[3];
    Entry entries[10];
    gfCameraController* controller;
    unsigned char counts[256];
};
// HYPOTHESIS: the entry number through a getter.
static inline int getIndex(Self* self, Entry* entry) { return entry - self->entries; }
// Takes the first idle entry for the layer and adds it to the layer's slot list; NULL when every entry is busy.
static inline Entry* claimEntry(Self* self, int layer) {
    Entry* found = NULL;
    Entry* entry = self->entries;
    for (int i = 0; i < 10; entry++, i++) {
        if (entry->active == 0) {
            entry->group = layer;
            Group* entryGroup = &self->groups[layer];
            for (int j = 0; j < 16; j++) {
                if (entryGroup->slots[j] == -1) {
                    entryGroup->slots[j] = i;
                    entryGroup->count++;
                    break;
                }
            }
            found = entry;
            break;
        }
    }
    return found;
}
static inline void initFlashEntry(Entry* found, u8 alpha, float frames, u32 cycles, const Color& c) {
    found->type = 0;
    found->unk4 = alpha;
    found->active = 1;
    FlashData* flash = &found->flash;
    flash->cycles = cycles;
    flash->time = 0.0f;
    flash->duration = frames;
    flash->period = frames / cycles;
    flash->color = c;
}
extern "C" void fn_8005DA68(Self*, Data*);

extern "C" void fn_8005DE38(Self*, unsigned char, int);
extern "C" float lbl_805A1918;

// HYPOTHESIS: an fsel clamp like the other units' (st_mansion's mansionClamp).
static inline float colorClamp(float value, float lo, float hi) {
    float diff = value - lo;
    value = nw4r::math::FSelect(diff, value, lo);
    diff = value - hi;
    return nw4r::math::FSelect(diff, hi, value);
}

// Sets the drawn color of a fill to its fade from start to target at time / duration.
#pragma push
#pragma opt_lifetimes off // MATCH-ONLY: the two differences of the clamp share one register
extern "C" void fn_8005DA68(Self* self, Data* data) {
    Color color;
    float duration = data->duration;
    float time = data->time;
    if (duration > 0.0f) {
        float rate = time / duration;
        rate = psMin(rate, 1.0f);
        float r = data->start.r + rate * (data->target.r - data->start.r);
        float g = data->start.g + rate * (data->target.g - data->start.g);
        float b = data->start.b + rate * (data->target.b - data->start.b);
        float a = data->start.a + rate * (data->target.a - data->start.a);
        r = colorClamp(r, 0.0f, 255.0f);
        g = colorClamp(g, 0.0f, 255.0f);
        b = colorClamp(b, 0.0f, 255.0f);
        a = colorClamp(a, 0.0f, 255.0f);
        OSf32tou8(&r, &color.r);
        OSf32tou8(&g, &color.g);
        OSf32tou8(&b, &color.b);
        OSf32tou8(&a, &color.a);
    } else {
        color = data->target;
    }
    data->color = color;
}
#pragma pop

// TODO: clean up, give variables real names
extern "C" void fn_8005D7D8(Self* self, float delta) {
    if (!(delta <= lbl_805A1918)) {
        for (int i = 0; i < 10; i++) {
            Entry* entry = &self->entries[i];
            if (entry->active) {
                int keep = 1;
                switch (entry->type) {
                case 0:
                    entry->data.time += delta;
                    if (entry->data.time > entry->data.duration)
                        keep = 0;
                case 1:
                    entry->data.time += delta;
                    if (entry->data.time > entry->data.duration)
                        keep = 0;
                    break;
                case 2:
                    Data* data = &entry->data;
                    if (data->time > data->duration) {
                        if (data->flag)
                            keep = 0;
                        else
                            data->time = data->duration;
                    }
                    fn_8005DA68(self, data);
                    if (!keep) {
                        if (--self->counts[entry->group] == 0) {
                            if (self->controller && entry->group == self->controller->id) {
                                self->controller->slot0(2, data->color);
                            }
                        }
                    }
                    data->time += delta;
                    break;
                }
                if (!keep) {
                    entry->active = 0;
                    fn_8005DE38(self, entry->group, i);
                }
            }
        }
        if (self->controller) {
            unsigned char group = self->controller->id;
            if (self->counts[group]) {
                Group* g = &self->groups[group];
                Color value;
                value.r = 0; value.g = 0; value.b = 0; value.a = 0;
                for (int i = 0; i < g->count; i++) {
                    int index = g->slots[i];
                    if (index >= 0 && self->entries[index].active && self->entries[index].type == 2) {
                        *(unsigned int*)&value = *(unsigned int*)&self->entries[index].data.color;
                    }
                }
                self->controller->slot0(1, value);
            }
        }
    }
}
}

// TODO: clean up, give variables real names
namespace jj_8005D5C8 {
struct Slot {
    u8 flag;
    s8 ids[16];
};

struct Entry {
    u8 b0;
    u8 f : 8;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 rest[25];
};

struct Screen {
    Slot slots[9];
    u8 pad[3];
    Entry entries[10];
    s32 x1DC;
    u8 b1E0[9];
};

extern "C" void reset__8efScreenFv(Screen* self) {
    int i;
    int j;
    self->x1DC = 0;
    for (i = 0; i < 9; i++) {
        self->b1E0[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        self->slots[i].flag = 0;
        for (j = 0; j < 16; j++) {
            self->slots[i].ids[j] = -1;
        }
    }
    for (i = 0; i < 10; i++) {
        self->entries[i].f = 0;
        self->entries[i].b3 = 0;
        self->entries[i].b4 = 0;
        self->entries[i].b6 = 0;
    }
}
}

// Starts a flash of the layer: cycles pulses of the color over frames; returns the slot handle in the top byte (-1
// when every slot is busy).
efScreenHandle efScreen::requestFlash(float frames, int layer, u8 alpha, u32 cycles, GXColor* __restrict color) {
    using namespace jj_8005D7D8;
    Self* self = reinterpret_cast<Self*>(this);
    const Color* flashColor = reinterpret_cast<const Color*>(color);
    Entry* found = claimEntry(self, layer);
    efScreenHandle handle;
    if (found != NULL) {
        initFlashEntry(found, alpha, frames, cycles, *flashColor);
        int j;
        Group* flashGroup;
        s8 slotId;
        slotId = getIndex(self, found);
        handle.unk0 = slotId;
        flashGroup = &self->groups[layer];
        for (j = 0; j < 16; j++) {
            if (flashGroup->slots[j] == -1) {
                flashGroup->slots[j] = slotId;
                flashGroup->count++;
                break;
            }
        }
    }
    return handle;
}

// Starts a fill of the layer that fades in to the color over frames; returns the slot handle in the top byte (-1 when
// every slot is busy). The layer's camera controller is told the color when this is the layer's first fill.
efScreenHandle efScreen::requestFill(float frames, int layer, int priority, GXColor* __restrict color) {
    using namespace jj_8005D7D8;
    Data* data;
    Self* self = reinterpret_cast<Self*>(this);
    const Color& fillColor = *reinterpret_cast<const Color*>(color);
    Entry* found = claimEntry(self, layer);
    efScreenHandle handle;
    if (found != NULL) {
        found->type = 2;
        found->unk2 = 0;
        found->active = 1;
        found->unk4 = priority;
        data = &found->data;
        data->flag = 0;
        data->time = 0.0f;
        data->duration = frames;
        data->start = fillColor;
        data->color = fillColor;
        data->start.a = 0;
        data->target = fillColor;
        int j;
        s8 slotId = getIndex(self, found);
        handle.unk0 = slotId;
        Group* fillGroup = &self->groups[layer];
        for (j = 0; j < 16; j++) {
            if (fillGroup->slots[j] == -1) {
                fillGroup->slots[j] = slotId;
                fillGroup->count++;
                break;
            }
        }
        u8 group = found->group;
        if (self->counts[group] == 0 && self->controller != NULL && group == self->controller->id) {
            self->controller->slot0(0, data->color);
        }
        self->counts[group]++;
        fn_8005DA68(self, data);
    }
    return handle;
}

// TODO: clean up, give variables real names
namespace jj_8005E344 {
extern "C" float lbl_805A1918;
struct Col { unsigned char r, g, b, a; };
struct Ent {
    unsigned char pad[0x9D]; unsigned char k; unsigned char pad2[3]; unsigned char m;
    unsigned char pad3[2]; unsigned char flags; unsigned char pad5[3]; float a8; float ac; Col c0; Col c1; Col c2;
};
struct Base { unsigned char b[0x20]; };

extern "C" {
void requestFill__8efScreenF14efScreenHandlefP8_GXColor(Base *base, signed char *idx, Col src, float farg0) {
    Ent *p = (Ent *)(base + *idx);
    if (p->k == 1 && p->m == 2) {
        float f = lbl_805A1918;
        p->flags &= 0xFFFFFF00;
        p->ac = f;
        p->a8 = farg0;
        p->c0 = p->c2;
        p->c1 = src;
    }
}
}
}

