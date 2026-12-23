#pragma once

// Local BrawlHeaders shadow (supersedes include/Brawl/Include/st/st_positions.h): adds the creation, update and
// position queries Stage calls (sora_melee 0x225910-0x227BEC, map names; parameter order from Stage's calls).

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <nw4r/g3d/g3d_scnmdlsmpl.h>
#ifdef ST_POSITIONS_IMPL
#include <nw4r/g3d/g3d_anmchr.h>
#endif

class stPositions {
public:
#ifdef ST_POSITIONS_IMPL
    // The members the unit's own definitions touch, with their real widths (layout identical to the placeholders).
    // HYPOTHESIS: the heap block of position records (0xEC bytes) the constructor fills from a const default.
    struct Block {
        struct Pos {
            float m_x, m_y, m_z;
        };
        struct FourPos {
            Pos m_pos[4];
        };
        struct KirifudaPos {
            Pos m_pos[5];
        };
        struct Ranges {
            Rect2D m_camera; // 0x00
            Rect2D m_dead;   // 0x10
        } m_ranges;              // 0x00
        FourPos m_playerStart;   // 0x20
        FourPos m_playerReStart; // 0x50
        FourPos m_trainerStart;  // 0x80
        KirifudaPos m_kirifuda;  // 0xB0
    };
    Block* unk0;
    u8 unk4;    // HYPOTHESIS: 1 when a resource file is loaded
    char _0x5[3];
#else
    char _0x8[8];
#endif
    nw4r::g3d::ResFileData* m_resFile;
    nw4r::g3d::ScnMdlSimple* m_scnMdl;
#ifdef ST_POSITIONS_IMPL
    nw4r::g3d::AnmObjChrRes* unk10;
#else
    char _0x10[4];
#endif
    Vec3f m_centerPos;
    Vec3f m_offsetPos;
#ifdef ST_POSITIONS_IMPL
    u16 m_0x2c;
    u16 unk2E[2];
    u16 unk32[2];
    u16 unk36[4];
    u16 unk3E[4];
    u16 unk46[4];
    char _0x4E[2];
    u16* unk50;
    u8 m_itemPosCount;
    char _0x55[1];
    u16 unk56[5];
    u8 unk60;
    u8 unk61;
    u8 unk62;
    char _0x63[1];
#else
    short m_0x2c;
    char _0x30[38];
    u8 m_itemPosCount;
#endif
#ifdef ST_POSITIONS_IMPL
#elif defined(ST_ADVENTURE2_IMPL)
    char _0x55[12];
    u8 unk61;
    u8 unk62;
    char _0x63[1];
#else
    char _0x55[15];
#endif

    static stPositions* create(nw4r::g3d::ResFile resFile);
    static stPositions* create();
    ~stPositions();
    void update();
    void getCameraCenter(Vec3f* pos);
    void loadPositionData(nw4r::g3d::ResFile* resFile);
#ifdef ST_POSITIONS_IMPL
    void fn_27_225A14();
    void getDeadRange(Rect2D* range);
    void getCameraRange(Rect2D* range);
    void getKirifudaPos(u32 index, Vec3f* pos);
#else
    float* getDeadRange(Rect2D* range);
    float* getCameraRange(Rect2D* range);
    float* getKirifudaPos(u32, Vec3f* pos);
#endif
    void initAdv(bool flag); // HYPOTHESIS: parameter (map name stPositions::initAdv)
    void getCollisionRange(Rect2D* range); // HYPOTHESIS: parameter (map name), the result is not used
    void getItemPos(u32 index, Vec3f* pos, Vec3f* safePos);
    void getRandItemPos(Vec3f* pos);
    void getPlayerStartPos(int index, Vec3f* pos);
    void getPlayerReStartPos(int index, Vec3f* pos);
    void getTrainerStartPos(u32 index, Vec3f* pos);
};
static_assert(sizeof(stPositions) == 100, "Class is wrong size!");
