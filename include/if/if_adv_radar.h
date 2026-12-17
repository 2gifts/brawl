#pragma once

#include <types.h>
#include <mu/mu_vc_trial.h>
#include <std/auto_ptr.h>

#include <mt/mt_vector.h>

class MuObject;
namespace nw4r { namespace g3d { class ScnGroup; } }

class IfAdvRadarData {
public:
    IfAdvRadarData(void* arg1, void* arg2, void* arg3, void* arg4);

    void* unk0;
    void* unk4;
};

// HYPOTHESIS: the scale the map positions get and the depth of the markers.
struct IfAdvRadarScale {
    u8 unk0[4];
    u32 m_color;
    u8 m_lineWidth;
    u8 unk9[3];
    float m_scale;
    float m_depth;
};

// HYPOTHESIS: one point of the radar map lines (the table at IfAdvRadar::unk3E8 has a size per point in unk3EC, so the
// points are reached through that stride): the id, the position and flags (draw joins points that have the flags).
struct IfAdvRadarPoint {
    u16 m_id;
    u8 unk2[6];
    Vec2f m_pos;         // 0x08
    u8 unk10[4];
    u8 m_flag80 : 1; // 0x14
    u8 m_flag40 : 1;
    u8 m_flags : 6;
};

class IfAdvRadar {
public:
    IfAdvRadar(IfAdvRadarData* data, int mode);
    ~IfAdvRadar();
    static IfAdvRadar* create(IfAdvRadarData* data, int mode);
    static void destroy();
    void refresh();
    void setPlayerNum(int count);
    static int getStepType();
    void show();
    void hide();
    void setPlayerPos(int player, Vec3f* pos);
    // HYPOTHESIS: the name is from the map (IfAdvRadar::draw); it draws the map lines with GX.
    void draw();

    // HYPOTHESIS: fields follow constructor stores and player-model accesses.
    void* unk0;
    muG3dObjHolder<nw4r::g3d::ScnGroup> unk4;
    muG3dObjHolder<nw4r::g3d::G3dObj> unk8;
    std::auto_ptr<MuObject> unkC[40];
    std::auto_ptr<MuObject> unkAC[2];
    std::auto_ptr<MuObject> unkB4[40];
    std::auto_ptr<MuObject> unk154[160];
    u32 unk3D4;
    IfAdvRadarScale* unk3D8;
    u32 unk3DC;
    u32 unk3E0;
    u32 unk3E4;
    u8* unk3E8;
    u32 unk3EC;
    u32 unk3F0;
    u32 unk3F4;
    u32 unk3F8;
    u32 unk3FC;
    float unk400;
    float unk404;
    u8 unk408_7 : 1;
    u8 unk408_6 : 1;
    u8 unk408_0 : 6;
};
