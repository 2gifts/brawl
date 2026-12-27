#pragma once

// HYPOTHESIS: layout from the constructor, init, destroyModel and the state functions; names from the map (if_center.o).

#include <StaticAssert.h>
#include <types.h>

class MuObject;
class MuMsg;
namespace nw4r { namespace g3d { class ScnGroup; class ResFile; } }

class IfCenter {
public:
    // HYPOTHESIS: an entry of the model tables of createModel: the models m_models[m_first..m_last) (one when m_last is
    // not past m_first) are made from the model m_name with the draw priority m_prio.
    struct ModelNamePrioTbl {
        const char* m_name;
        u8 m_first;
        u8 m_last;
        u8 m_prio;
    };

    u8 m_timeDisp : 1;  // 0x00 HYPOTHESIS: set by startMelee with a time mode
    u8 unk0_40 : 1;  // 0x00
    u8 unk0_20 : 1; // 0x00
    u8 unk0 : 5;
    u8 unk1[3];
    s32 m_state;                      // 0x04
    nw4r::g3d::ScnGroup* m_group;     // 0x08
    nw4r::g3d::ScnGroup* unkC; // 0x0C HYPOTHESIS: a second scene group
    MuObject* m_models[81];           // 0x10
    nw4r::g3d::ScnGroup* m_expands[4]; // 0x154 HYPOTHESIS: ScnMdlExpand objects (destroyed with G3dObj::Destroy)
    MuMsg* m_msg;                     // 0x164
    s32 unk168;                       // 0x168 HYPOTHESIS: BGM id of the title shown with Ready, -1 for none
    u8 unk16C;                        // 0x16C
    u8 unk16D[3];
    float m_updateRate;               // 0x170
    u8 unk174;                        // 0x174
    u8 unk175[3];
    s32 unk178;                       // 0x178
    s32 unk17C;                       // 0x17C
    union {
        u8 unk180[0x60];
        struct {
            // HYPOTHESIS: each displayed digit caches its node ID and animation frame.
            u8 _180[0x20];
            s32 unk1A0Digits[8][2];
        };
        struct {
            u32 unk180Nodes[4][2];
            s32 unk1A0[4][2];
            s32 unk1C0[4][2];
        };
    };

    IfCenter();
    void init();
    void startMelee(nw4r::g3d::ScnGroup* group, int mode, bool flag, int time, nw4r::g3d::ScnGroup* timeGroup);
    void main();
    void dispKumiteKills(int kills);
    // HYPOTHESIS: one stock icon of the corps (the Subspace Emissary fighters that remain): fighter kind and costume.
    struct CorpsEntry {
        s32 m_kind;
        u8 m_costume;
        u8 unk5[3];
    };
    void dispCorps(const CorpsEntry* corps, int count, nw4r::g3d::ResFile* res);
    virtual ~IfCenter();
    void createModel(nw4r::g3d::ResFile* resFile, nw4r::g3d::ResFile* modeResFile, void* msgData, int mode);
    void setTimePos(int index);
    void removeCenterTime();
    void updateTimeInit();
    void updateTimeFast(u32 time);
    void destroyModel();
    void setCenterState(int state);
    void removeAllCenterObj();

    // HYPOTHESIS: the state functions are static members that take the object (the state table holds plain
    // function pointers and main passes the object as the only argument); a main function returns the next state.
    static void centerReadyInit(IfCenter* center);
    static s32 centerReadyMain(IfCenter* center);
    static void centerCountReadyInit(IfCenter* center);
    static s32 centerCountReadyMain(IfCenter* center);
    static void centerGoInit(IfCenter* center);
    static s32 centerGoMain(IfCenter* center);
    static void centerTimeUpInit(IfCenter* center);
    static s32 centerTimeUpMain(IfCenter* center);
    static void centerCompleteInit(IfCenter* center);
    static s32 centerCompleteMain(IfCenter* center);
    static void centerSuddenDeathInit(IfCenter* center);
    static s32 centerSuddenDeathMain(IfCenter* center);
    static void centerGameSetInit(IfCenter* center);
    static s32 centerGameSetMain(IfCenter* center);
    static void centerFailureInit(IfCenter* center);
    static s32 centerFailureMain(IfCenter* center);
    static void centerSuccessInit(IfCenter* center);
    static s32 centerSuccessMain(IfCenter* center);
    static void centerGameStartInit(IfCenter* center);
    static s32 centerGameStartMain(IfCenter* center);
    static void centerGoalInit(IfCenter* center);
    static s32 centerGoalMain(IfCenter* center);

    void eraseCorps();
    void setVisibleReplaySave(bool visible, int controller, bool enabled, bool alternate);
};
static_assert(sizeof(IfCenter) == 0x1E4, "Class is wrong size!");
