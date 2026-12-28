// Local BrawlHeaders shadow: stShadow shadow-object pool (sizes from the stShadow pool loops)
#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <types.h>
#include <ut/ut_list.h>

class Vec3f;
class Vec2f;
class grCollisionLineWork;
namespace nw4r { namespace g3d { class ScnProc; class ScnMdl; } }

#ifdef ST_SHADOW_UNIT
#include <gf/gf_3d_scene.h>
#include <nw4r/g3d/g3d_restex.h>
#include <sora_adv_stage/msl_vector.h>
class Stage;

namespace jj_228FD8 {
struct Ref {
    u8 active;
    u8 pad[3];
    union {
        u32 id;
        nw4r::g3d::ResTexData* unk4;
    };
    GXTexObj* unk8;
    u8 count;
    u8 unkD;
    u8 unkE;
    u8 unkF;

    Ref() : unk4(NULL) { }
};
}
#endif

class stShadow : public gfTask {
public:
    // HYPOTHESIS: the pool entries are list nodes (stShadow links them into its two lists).
    struct ShadowObject : public utListNode {
        union {
            char _0x8[0x14];
            struct {
                u32 unk8;
                float unkC;
                float unk10;
                float unk14;
                float unk18;
            };
        };
        u32 unk1c;
        union {
            char _0x20[0x14];
            struct {
                void* unk20;
                u16 unk24;
                u16 unk26;
                u32 unk28;
                float unk2C;
                u32 unk30;
            };
        };

        ShadowObject();
    };

    union {
        char _0x40[4];
        struct {
            // BYTES: the constructor writes these bytes as 8-bit bit-fields (lbz/rlwimi/stb).
            u8 unk40 : 8;
            u8 unk41 : 8;
            u8 unk42 : 8;
            u8 unk43 : 8;
        };
        struct {
            signed int : 24;
            signed int unk43_0 : 8;
        };
    };
    u16 unk44;
    u16 unk46;
#ifdef ST_SHADOW_UNIT
    gfSceneRoot::ShadowTexture* unk48;
    gfSceneRoot::ShadowInfo unk4C;
    Stage* unk70;
    nw4r::g3d::ScnProc* unk74;
    nw4r::g3d::ScnProc* unk78;
#else
    char _0x48[0x34];
#endif
    u32 unk7c;
    ShadowObject* unk80;
    utList unk84;
    utList unk90;
#ifdef ST_SHADOW_UNIT
    // Element layout known only from the fields the constructor clears.
    struct Unk9cEntry {
        u8 unk0_80 : 1; // set: only the shadow object of model unk8 and node unk1 matches
        u8 unk0_40 : 1;
        u8 _0_rest : 6;
        u8 unk1;
        char _2[2];
        u8 unk4; // shadow texture index
        char _5[3];
        void* unk8;
    };
    Unk9cEntry unk9c[36];
    jj_228FD8::Ref unk24C[4];

    // HYPOTHESIS: each of the four registered shadow textures has a list of scene objects.
    void registShadowObj(std::vector<nw4r::g3d::ScnObj*>*);
#else
    char _0x9c[0x1f0];
#endif

    stShadow(int numLayers, int numObjects);

    virtual void renderPre();
    void calcAdvShadowPoints(grCollisionLineWork*, float, float, Vec2f*, u32*);
    virtual ~stShadow();

    int fn_27_229644(ShadowObject*);
    void clearShadowObject();
    void eraseShadowObject(nw4r::g3d::ScnMdl*);
    // HYPOTHESIS: the integer payloads identify and configure the shadow object.
    void addShadowObject(u32, const Vec3f*, float, u32, float, u32);
    static void advDrawShadowProc(nw4r::g3d::ScnProc*, bool);
    static void advDrawShadowProc_gr2(nw4r::g3d::ScnProc*, bool);
    void drawADVShadow(u32);
    static stShadow* create(int numObjects, int unk2); // HYPOTHESIS: parameter roles (Stage passes 0x10, 0x18)
};
static_assert(sizeof(stShadow::ShadowObject) == 0x34, "Class is wrong size!");
static_assert(sizeof(stShadow) == 0x28c, "Class is wrong size!");
