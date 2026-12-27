// Local BrawlHeaders shadow: stShadow shadow-object pool (sizes from the stShadow pool loops)
#pragma once

#include <StaticAssert.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_task.h>
#include <types.h>
#include <ut/ut_list.h>

class Vec3f;
class Vec2f;
class grCollisionLineWork;
namespace nw4r { namespace g3d { class ScnProc; class ScnMdl; } }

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
    // Element layouts known only from the fields the constructor clears.
    struct Unk9cEntry {
        u8 _0_80 : 1;
        u8 unk0_40 : 1;
        u8 _0_rest : 6;
        char _1[3];
        u8 unk4;
        char _5[3];
        u32 unk8;
    };
    struct Unk24cEntry {
        u8 unk0;
        char _1[3];
        u32 unk4;
        char _8[5];
        u8 unkD;
        u8 unkE;
        char _f[1];

        Unk24cEntry() : unk4(0) { }
    };

    u16 unk44; // number of layers
    u16 unk46; // number of shadow objects
    gfSceneRoot::ShadowTexture* unk48; // one shadow texture per layer, handed to the scene root
    u32 unk4c;
    char _0x50[4];
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    s32 unk6c;
    char _0x70[4];
    nw4r::g3d::ScnProc* unk74; // runs advDrawShadowProc, added to scene layer 0
    nw4r::g3d::ScnProc* unk78; // runs advDrawShadowProc_gr2, added to scene layer 3
    u32 unk7c;
    ShadowObject* unk80;
    utList unk84;
    utList unk90;
    Unk9cEntry unk9c[36];
    Unk24cEntry unk24c[4];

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
