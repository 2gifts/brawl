// Local BrawlHeaders shadow: ecMgr with typed trace storage and the effect-group calls.
#pragma once

#include <StaticAssert.h>
#include <gr/collision/gr_collision_handle.h>
#include <ec/ec_trace_mgr.h>
#include <ef/ef_id.h>
#include <gf/gf_task.h>
#include <mt/mt_vector.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/g3d/g3d_scnobjcallback.h>
#ifdef GR_UNIT_CLASS_FIRST
class soGroundModule;
class grCollisionLineWork;
#else
#include <so/ground/so_ground_module_impl.h>
#endif
#include <types.h>

class ecMgr;
struct grCollisionLine;
class grCollisionJoint;
class ecScnObjCallback;
class efEffect;
class gfArchive;
class gfModelAnimation;
namespace nw4r { namespace g3d { class ScnGroup; class ResFile; } }
class ecScnObjCallback : public nw4r::g3d::IScnObjCallback {
public:
    // Takes over obj's scene callback slot and turns its callbacks off (the same steps as the destructor).
    ecScnObjCallback(nw4r::g3d::ScnObj* obj);
    virtual ~ecScnObjCallback();
    virtual void ExecCallback_CALC_VIEW(nw4r::g3d::ScnObj::Timing timing, nw4r::g3d::ScnObj* obj, u32 param, void* info);
    void SetCallbackCondition(bool);

    nw4r::g3d::ScnObj* unk4;
};
class ecResource {
public:
    // HYPOTHESIS: resource storage types follow word accesses and null checks.
    gfArchive* unk0;
    nw4r::g3d::ResFile* unk4; // the model files, one per model slot (regist)
    nw4r::g3d::ResFile* unk8; // the texture file the model files are bound to (regist)
    // HYPOTHESIS: rows of effect data begin 0x10 bytes into this table.
    struct {
        u8 unk0[4];
        u16 m_rowCount;      // rows walked by regist
        u16 m_modelFileCount; // model slots allocated by regist
        u8 unk8[8];
        struct {
            s16 unk0; // model archive file index, -1 for none (regist)
            s16 unk2; // model slot (regist)
            u32 unk4; // offset of the particle set name in this table, 0 for none (ecEffectWork::start)
            u32 unk8; // offset of the model record in this table, 0 for none (ecEffectWork::start)
            u8 m_flags; // bit 0x80: start sets work flag 0x4000
            u8 unkD[3];
        } unk10[1];
    }* unkC;
    u32 unk10;
    u8 unk14;
    u8 unk15[3];

    ecResource();
    ~ecResource();
    void release(bool);
    void set_file_img(void*, int, u32);
    void regist(u32);
    // HYPOTHESIS: parameter types from the tail call in ecEffectWork::change_mdl_tex.
    void change_tex(nw4r::g3d::ScnMdl*, u32, const char*, const char*, nw4r::g3d::ResFile*, int);
};

class ecEffectWork {
public:
    // HYPOTHESIS: translation, rotation and scale stored for Matrix::setSRT.
    Vec3f m_pos;
    Vec3f m_rot;
    Vec3f m_scale;
    u32 unk24;
    s32 unk28;
    u32 unk2C;
    ecResource* unk30;
    union {
        u8 unk34[0x28];
        struct {
            efEffect** unk34_;
            u32 unk38;
            s32 unk3C;
            nw4r::g3d::ScnGroup* unk40;
            nw4r::g3d::ScnMdl* unk44;
            gfModelAnimation* unk48;
            ecScnObjCallback* unk4C;
            nw4r::g3d::ScnMdl* unk50;
            u16 unk54;
            u16 unk56;
            u8 unk58;
            u8 unk59;
            u8 unk5A;
            u8 unk5B;
        };
    };
    // HYPOTHESIS: handle of the collision the effect is attached to.
    grCollisionHandle m_groundHandle;
    // HYPOTHESIS: ground line; non-null skips the free model matrix.
    grCollisionLine* unk64;
    grCollisionJoint* unk68;
    // HYPOTHESIS: position along the ground line (0 at point 0, 1 at point 1).
    float unk6C;
    // HYPOTHESIS: optional model-matrix callback and its argument.
    void (*unk70)(nw4r::g3d::ScnMdl*, void*);
    void* unk74;
    u32 unk78;
    u32 unk7C;
    // HYPOTHESIS: the nesting depth of an effect parented to another effect's model (ecMgr::setParent copies the
    // parent's and adds one, saturating at 255).
    u8 unk80;
    u8 unk81[3];

    ecEffectWork();
    // HYPOTHESIS: parameter types from the stores (ecMgr's setEffect caller passes them through).
    void start(u32 handle, u32 mask, ecResource* resource, u32 index, const Vec3f* pos, const Vec3f* rot,
               const Vec3f* scale, nw4r::g3d::ScnGroup* group, nw4r::g3d::ScnMdl* model,
               gfModelAnimation* animation, ecScnObjCallback* callback, s32 delay, bool flat, bool screen,
               bool noFog);
    void update_odd(float frames);
    void renew_attach();
    void render();
    void release(bool);
    void pause();
    void play();
    void end(bool, bool);
    // HYPOTHESIS: parameter types from ecMgr::setParent forwarding.
    void set_parent(nw4r::g3d::ScnMdl*, const char*, bool);
    void set_parent(nw4r::g3d::ScnMdl*, u32, bool);
    void init_attach();
    void set_delay(int);
    void set_slow_rate(u32);
    void set_mdl_enable_update(bool, int);
    // kinds is a bit mask (bit 0 chr ... bit 5 shape), -1 for all. int throughout: ecMgr::setMdlAnmIdx, setMdlEnableUpdate
    // and setMdlFrame pass it on without a sign extension.
    void set_mdl_anm_idx(u32 index, int kinds);
    void set_visible(bool);
    void set_pos(const Vec3f*);
    void set_rot(const Vec3f*);
    void set_scl(const Vec3f*);
    void set_mdl_texpat(u32);
    void set_mdl_frame(float, int);
    void set_mdl_calc_mtx(void (*)(nw4r::g3d::ScnMdl*, void*), void*);
    void set_ground_attach(grCollisionLineWork* lineWork);
    void change_mdl_tex(const char*, const char*, nw4r::g3d::ResFile*, int);
};
static_assert(sizeof(ecEffectWork) == 0x84, "ecEffectWork size");

extern ecMgr* g_ecMgr;
class ecMgr : public gfTask {
public:
    union {
        u8 unk40[0x50];
        struct {
            u8 unk40_;
            u8 unk41;
            u8 unk42;
            u8 unk43;
            u32 unk44;
            u32 unk48;
            nw4r::g3d::ScnGroup* unk4C;
            nw4r::g3d::ScnGroup* unk50;
            nw4r::g3d::ScnGroup* unk54;
            ecResource* unk58;
            u32 unk5C;
            ecEffectWork* unk60;
            u32 unk64;
            u32 unk68;
            u32 unk6C;
            u32 unk70;
            u32 unk74;
            u32 unk78;
            u32 unk7C;
            u8 unk80;
            u8 unk81;
            u8 unk82[2];
            u32 unk84;
            u8 unk88[8];
        };
    };
    u32 unk90;
    u32 unk94;
    ecTraceMgr m_traceMgr;

    ecMgr();
    // HYPOTHESIS: counts are unsigned, as shown by allocation and bounds checks.
    ecMgr(u32, u32, u32);
    static void create(u32, u32, u32);
    void registResource(char*, void*, int, int);
    void render();
    void setHeapInstance(int);
    void setMdlPriority(u32, int);
    bool isExistEffectResource(u32);
    bool isExistEffect(u32);
    void setMdlCalcMtx(u32, void (*)(nw4r::g3d::ScnMdl*, void*), void*);
    void releaseResource(char*);
    void setDelay(u32 handleId, int frames);
    void killEffectGroup(u32 group, u32 mask, bool immediate, bool release, int effectKind);
    void setDrawPrio(int prio);
    u32 setEffect(EfID effectID);
    u32 setEffect(EfID effectID, Vec3f* pos);
    // HYPOTHESIS: unnamed overload at 0x8005F7CC (position + rotation, no scale); constness of the vectors unknown.
    u32 setEffect(EfID effectID, Vec3f* pos, Vec3f* rot);
    u32 setEffect(EfID effectID, const Vec3f* pos);
    u32 setEffect(EfID effectID, u32 resourceId, const Vec3f* pos, const Vec3f* rot, const Vec3f* scale);
    u32 setEffect(EfID effectID, const Vec3f* pos, const Vec3f* rot, const Vec3f* scale);
    void endEffect(u32);
    void killEffect(u32, u32, u32);
    void setParent(u32 handleId, nw4r::g3d::ScnMdl*, const char*, bool);
    void setParent(u32 handleId, nw4r::g3d::ScnMdl*, u32, bool);
    void setParent(u32 handleId1, u32 handleId2, const char*, bool);
    void pushsetCurrentGroup(u32 p1);
    // HYPOTHESIS: parameter types from register use at call sites.
    void endEffectGroup(u32, u32);
    void setFlatMode(bool);
    void popCurrentGroup();
    // HYPOTHESIS: parameter types from argument registers and effect call sites.
    void preSet2dScene(bool);
    void pauseEffectGroup(u32, u32);
    void playEffectGroup(u32, u32);
    void preSetAnmIdx(int chrIndex, int visIndex, int patIndex, int srtIndex, int clrIndex, int shpIndex);
    void setGroundAttach(u32, soGroundModule* groundModule);
    void setGroundAttach(u32, grCollisionLineWork* lineWork);
    void setVisible(u32, bool isVisible);
    // MATCH-ONLY: static. The map's name takes (u32, bool, u32, u32), but the body reads this, the flag and two masks
    // (r3..r6); Captain Falcon's Final Smash passes g_ecMgr as the first argument (no other caller in the tree).
    void setVisibleGroup(bool isVisible, u32 group, u32 mask);
    void setPos(u32, Vec3f* pos);
    void setRot(u32, Vec3f* rot);
    void setScl(u32, Vec3f* scale);
    void setMdlTexpat(u32, u32);
    void setMdlAnmIdx(u32, u32, int);
    void setMdlEnableUpdate(u32, bool, int);
    void setMdlFrame(u32, float, int);
    void setSlowRate(u32 effectHandleID, u32 slowMagnitude);
    u32 searchResourceID(char* resourceName);
    virtual void processEffect();
    virtual void renderPre();
    virtual void renderXlu();
    virtual void renderDebug();
    virtual ~ecMgr();

#ifdef EC_MGR_GET_INST_IN_UNIT
    // The effect module has its own global (not weak) copy, defined between getNode and reqPause.
    static ecMgr* getInst() __attribute__((never_inline));
#else
    inline static ecMgr* getInst() __attribute__((never_inline));
#endif
    inline static ecMgr* getInstance() { return g_ecMgr; }

};
static_assert(sizeof(ecMgr) == 0xa8, "Class is wrong size!");


#ifndef EC_MGR_GET_INST_IN_UNIT
inline ecMgr* ecMgr::getInst() { return g_ecMgr; }
#endif
