#define HK_ARRAY_ASSIGN_TEST_IN_PLACE
#define HK_VECTOR4_XYZ_CTOR
#define CS_FIGURE_RESMDL_GETRESMAT_INT
#define SORA_MINIGAME_HK_RIGID_BODY_VIRTUAL_CLONE
#define SORA_MINIGAME_HK_WORLD_CINFO_NO_DTOR

#include <types.h>
#include <ft/ft_status_uniq_process_tag.h>
#include <gf/gf_heap_manager.h>
#include <havok/hkConvexShape.h>
#include <havok/hkPhysicsSystem.h>
#include <havok/hkRigidBody.h>
#include <havok/hkString.h>
#include <it/it_figure_manager.h>
#include <mt/mt_matrix.h>
#include <mt/mt_vector.h>
#include <ph/ph_actor.h>
#include <ph/ph_shape.h>
#include <sr/sr_common.h>
#include <gf/gf_archive.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_system.h>
#include <gf/gf_slow_manager.h>
#include <gf/gf_3d_scene.h>
#include <gf/gf_model.h>
#include <cm/cm_camera_controller.h>
#include <gm/gm_global.h>
#include <it/it_manager.h>
#include <if/if_figure_loader.h>
#include <if/if_minigame_coin_shooter.h>
#include <snd/snd_system.h>
#include <havok/hkArray.h>
#include <havok/hkWorld.h>
#include <havok/hkWorldCinfo.h>
#include <havok/hkGroupFilter.h>
#include <ph/ph_world.h>
#include <ph/ph_container.h>

extern "C" void fn_802CB484(hkCollisionDispatcher*);
extern "C" void fn_800151FC(gfArchive* archive, const char* path, Heaps::HeapType heap, int offset, int size, u32 id);
extern "C" void fn_8009DEE8();
extern IfCoinShooter* lbl_805A0310;

class csElementInterface {
public:
    virtual ~csElementInterface() { }
};

class csElement : public csElementInterface {
public:
    u8 m_isActive; // 0x04

    csElement();
    csElement(int group);
    virtual ~csElement();
    virtual void beginOperation() = 0;
    virtual void afterOperation() = 0;
    virtual void debugDraw() = 0;
};

class csArticle;

class csWorld : public csElement, public phWorld {
public:
    void addArticle(csArticle* article);
    void createPhysicsWorld(const hkWorldCinfo& cinfo);
};

struct hkContactPointAddedEvent;
struct hkContactPointConfirmedEvent;
struct hkContactPointRemovedEvent;
struct hkContactProcessEvent;

class hkCollisionListener {
public:
    virtual void contactPointAddedCallback(hkContactPointAddedEvent& event) = 0;
    virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent& event) = 0;
    virtual void contactPointRemovedCallback(hkContactPointRemovedEvent& event) = 0;
    virtual void contactProcessCallback(hkContactProcessEvent& event) = 0;
    virtual ~hkCollisionListener() { }
};

class hkEntityListener {
public:
    virtual ~hkEntityListener() { }
    virtual void entityAddedCallback(hkEntity* entity);
    virtual void entityRemovedCallback(hkEntity* entity);
    virtual void entityShapeSetCallback(hkEntity* entity);
    virtual void entityDeletedCallback(hkEntity* entity);
};

class phCollisionEvent : public hkCollisionListener, public hkEntityListener {
public:
    virtual void contactPointAddedCallback(hkContactPointAddedEvent& event);
    virtual void contactPointConfirmedCallback(hkContactPointConfirmedEvent& event);
    virtual void contactPointRemovedCallback(hkContactPointRemovedEvent& event);
    virtual void contactProcessCallback(hkContactProcessEvent& event);
    virtual ~phCollisionEvent() { }
};

class csArticle : public csElement, public phActor, public phCollisionEvent {
public:
    u8 m_unk20; // 0x20

    csArticle();
    virtual ~csArticle();
    virtual void beginOperation();
    virtual void afterOperation();
    virtual void debugDraw();
    virtual void applyDestroy();
};

class csCoin : public csArticle {
public:
    nw4r::g3d::ScnMdl* m_scnMdl; // 0x24
    hkRigidBody* m_rigidBody;    // 0x28
    u8 m_unk2C[0x3C - 0x2C];
    u8 m_unk3C;                  // 0x3C
    u8 m_unk3D;                  // 0x3D
    u8 m_unk3E;                  // 0x3E
    u8 m_unk3F;                  // 0x3F

    csCoin();
    virtual ~csCoin();
};

class csFigure : public csArticle {
public:
    hkRigidBody* m_rigidBody; // 0x24
    u8 m_unk28[0x48 - 0x28];
    s32 m_unk48;              // 0x48
    u8 m_unk4C[0x68 - 0x4C];
    s32 m_index;              // 0x68
    s32 m_unk6C;              // 0x6C

    csFigure();
    virtual ~csFigure();
};

class csEnemy : public csArticle {
public:
    hkRigidBody* m_rigidBody; // 0x24
    u8 m_unk28[0x50 - 0x28];
    s32 m_kind;               // 0x50
    u8 m_unk54[0x8C - 0x54];

    csEnemy();
    virtual ~csEnemy();
    void setEnemyModel();
    void makeNewEnemy();
};

class csMissile : public csArticle {
public:
    hkRigidBody* m_rigidBody;      // 0x24
    nw4r::g3d::ScnMdl* m_scnMdl28; // 0x28
    gfModelAnimation* m_modelAnim; // 0x2C
    u8 m_unk30[0x78 - 0x30];

    csMissile();
    virtual ~csMissile();
    void makeNewMissile();
};

class csMotionPath : public csArticle {
public:
    u8 m_unk21[0x78 - 0x21];

    csMotionPath();
    virtual ~csMotionPath();
    void loadPathData(nw4r::g3d::ResFileData* resFileData, int index);
    // BYTES: both callers pass the file in r4, but symbols.txt has the function as createAttachMotionPath__12csMotionPathFv
    // (the map only gives the name without parameters).
    void createAttachMotionPath(nw4r::g3d::ResFileData* resFileData);
};

struct csCoinParamFile {
    u8 m_unk00[0x10];
    s32 m_paramOffset; // 0x10
};
struct csCoinParam;
class csModule;

class csCoinshooter {
public:
    u8 m_unk00[0x40];
    u8 m_unk40; // 0x40
    u8 m_unk41; // 0x41
    u8 m_unk42; // 0x42
    u8 m_unk43[2];
    u8 m_unk45; // 0x45
    u8 m_unk46; // 0x46
    u8 m_unk47[0x54 - 0x47];
    s32 m_unk54; // 0x54
    u8 m_unk58[4];
    u8 m_unk5C; // 0x5C
    s32 m_padNo; // 0x60
    s32 m_unk64; // 0x64
    s32 m_coinCount; // 0x68
    s32 m_unk6C; // 0x6C
    s32 m_unk70; // 0x70
    s32 m_unk74; // 0x74
    s32 m_unk78; // 0x78
    s32 m_unk7C; // 0x7C
    float m_unk80; // 0x80
    float m_unk84; // 0x84
    float m_unk88; // 0x88
    s32 m_unk8C; // 0x8C
    s32 m_unk90; // 0x90
    s32 m_unk94; // 0x94
    s32 m_unk98; // 0x98
    s32 m_unk9C; // 0x9C
    s32 m_unkA0; // 0xA0
    s32 m_unkA4; // 0xA4
    u8 m_unkA8[0xBC - 0xA8];
    s32 m_unkBC; // 0xBC
    s32 m_unkC0; // 0xC0
    float m_unkC4; // 0xC4
    float m_unkC8; // 0xC8
    s32 m_unkCC; // 0xCC
    s32 m_unkD0; // 0xD0
    s32 m_unkD4; // 0xD4
    s32 m_unkD8; // 0xD8
    s32 m_unkDC; // 0xDC
    s32 m_unkE0; // 0xE0
    s32 m_unkE4; // 0xE4
    s32 m_unkE8; // 0xE8
    s32 m_unkEC; // 0xEC
    s32 m_unkF0; // 0xF0
    s32 m_unkF4; // 0xF4
    s32 m_unkF8; // 0xF8
    s32 m_unkFC; // 0xFC
    float m_unk100; // 0x100
    float m_unk104; // 0x104
    u8 m_unk108; // 0x108
    u8 m_unk109; // 0x109
    u8 m_unk10A; // 0x10A
    u8 m_unk10B; // 0x10B
    u8 m_unk10C; // 0x10C
    u8 m_unk10D; // 0x10D
    u8 m_unk10E; // 0x10E
    u8 m_unk10F; // 0x10F
    u8 m_unk110; // 0x110
    u8 m_unk111; // 0x111
    u8 m_unk112[2];
    s32 m_unk114; // 0x114
    s32 m_unk118; // 0x118
    s32 m_unk11C; // 0x11C
    s32 m_unk120; // 0x120
    s32 m_unk124; // 0x124
    s32 m_unk128; // 0x128
    u8 m_unk12C; // 0x12C
    u8 m_unk12D; // 0x12D
    u8 m_unk12E; // 0x12E
    u8 m_unk12F; // 0x12F
    u8 m_unk130; // 0x130
    u8 m_unk131; // 0x131
    u8 m_unk132; // 0x132
    u8 m_unk133; // 0x133
    u8 m_unk134; // 0x134
    u8 m_unk135; // 0x135
    u8 m_unk136; // 0x136
    u8 m_unk137; // 0x137
    u8 m_unk138; // 0x138
    u8 m_unk139; // 0x139
    u8 m_unk13A; // 0x13A
    u8 m_unk13B; // 0x13B
    s32 m_unk13C; // 0x13C
    s32 m_unk140; // 0x140
    s32 m_unk144; // 0x144
    s32 m_unk148; // 0x148
    s32 m_unk14C; // 0x14C
    s32 m_unk150; // 0x150
    s32 m_unk154; // 0x154
    s32 m_unk158; // 0x158
    s32 m_unk15C; // 0x15C
    s32 m_unk160; // 0x160
    s32 m_unk164; // 0x164
    s32 m_unk168; // 0x168
    s32 m_unk16C; // 0x16C
    s32 m_unk170; // 0x170
    s32 m_unk174; // 0x174
    s32 m_unk178; // 0x178
    u8 m_unk17C; // 0x17C
    u8 m_unk17D; // 0x17D
    u8 m_unk17E; // 0x17E
    u8 m_unk17F; // 0x17F
    u8 m_unk180; // 0x180
    u8 m_unk181; // 0x181
    u8 m_unk182; // 0x182
    u8 m_unk183; // 0x183
    u8 m_unk184[8];
    u8 m_unk18C; // 0x18C
    u8 m_unk18D; // 0x18D
    u8 m_unk18E; // 0x18E
    u8 m_unk18F;
    CameraController* m_cameraController; // 0x190
    void* m_quake; // 0x194
    nw4r::g3d::ResMdl m_unk198; // 0x198
    nw4r::g3d::ResMdl m_unk19C; // 0x19C
    hkGroupFilter m_groupFilter; // 0x1A0
    float m_unk23C; // 0x23C
    u32 m_unk240;
    csMotionPath* m_paths[5][7]; // 0x244
    csMotionPath* m_path2D0;     // 0x2D0
    u8 m_unk2D4[0x2DC - 0x2D4];
    hkRigidBody* m_unk2DC; // 0x2DC
    hkRigidBody* m_unk2E0; // 0x2E0
    hkRigidBody* m_unk2E4; // 0x2E4
    hkRigidBody* m_unk2E8; // 0x2E8
    nw4r::g3d::ScnMdl* m_bgMdl; // 0x2EC
    nw4r::g3d::ResNode m_unk2F0; // 0x2F0
    nw4r::g3d::ResNode m_unk2F4[4]; // 0x2F4
    csCoinParamFile* m_unk304; // 0x304
    s32 m_sndGroup; // 0x308
    u32 m_unk30C;
    gfArchive* m_archive; // 0x310
    void* m_unk314; // 0x314
    nw4r::g3d::ResFileData* m_unk318; // 0x318
    nw4r::g3d::ResFile m_resFile31C; // 0x31C
    nw4r::g3d::ResFileData* m_unk320[5]; // 0x320
    nw4r::g3d::ResFile m_resFile334; // 0x334
    void* m_unk338; // 0x338
    u8 m_unk33C[3]; // 0x33C
    u8 m_unk33F[0x35B - 0x33F];
    u8 m_unk35B; // 0x35B
    u8 m_unk35C; // 0x35C
    u8 m_unk35D[0x370 - 0x35D];
    u8 m_unk370; // 0x370
    u8 m_unk371[0x37C - 0x371];
    s32 m_unk37C; // 0x37C
    u8 m_unk380[0x390 - 0x380];
    float m_unk390; // 0x390
    float m_unk394; // 0x394
    float m_unk398; // 0x398
    nw4r::g3d::ResMdl m_unk39C[5]; // 0x39C
    nw4r::g3d::ScnMdl* m_enemyMdls[5][6]; // 0x3B0
    u8 m_enemyFlags[5][6]; // 0x428
    gfModelAnimation* m_enemyAnims[5][6]; // 0x448
    csModule* m_module; // 0x4C0
    hkArray<csCoin*> m_coins; // 0x4C4
    hkArray<csFigure*> m_figures; // 0x4D0
    hkArray<csEnemy*> m_enemies; // 0x4DC
    hkArray<csMissile*> m_missiles; // 0x4E8
    hkArray<csArticle*> m_destroyList; // 0x4F4

    // HYPOTHESIS: the inlines down to makeEnemy are in the original (initLoadParam's register allocation and stack show the
    // inline boundaries); newFigure and entryDestroyList as in coinshooter.cpp. Inlines have no name in the maps.
    csCoin* newCoin() {
        if (m_coins.getSize() < 20) {
            csCoin* coin = new (Heaps::MenuInstance) csCoin();
            coin->m_scnMdl = NULL;
            m_coins.pushBack(coin);
            return m_coins[m_coins.getSize() - 1];
        }
        return NULL;
    }
    csEnemy* newEnemy() {
        if (m_enemies.getSize() < 6) {
            csEnemy* enemy = new (Heaps::MenuInstance) csEnemy();
            m_enemies.pushBack(enemy);
            return m_enemies[m_enemies.getSize() - 1];
        }
        return NULL;
    }
    csFigure* newFigure() {
        if (m_figures.getSize() < 3) {
            csFigure* fig = new (Heaps::MenuInstance) csFigure();
            m_figures.pushBack(fig);
            int idx = m_figures.getSize() - 1;
            fig->m_index = idx;
            fig->m_unk48 = 0;
            return m_figures[idx];
        }
        return NULL;
    }
    csMissile* newMissile() {
        if (m_missiles.getSize() < 20) {
            csMissile* missile = new (Heaps::MenuInstance) csMissile();
            m_missiles.pushBack(missile);
            return m_missiles[m_missiles.getSize() - 1];
        }
        return NULL;
    }
    void makeMissile() {
        if (m_missiles.getSize() < 20) {
            csMissile* missile = new (Heaps::MenuInstance) csMissile();
            missile->makeNewMissile();
            m_missiles.pushBack(missile);
        }
    }
    void makeEnemy() {
        if (m_enemies.getSize() < 6) {
            csEnemy* enemy = new (Heaps::MenuInstance) csEnemy();
            enemy->makeNewEnemy();
            m_enemies.pushBack(enemy);
        }
    }
    const hkArray<csFigure*>& getFigures() const {
        return m_figures;
    }
    void setEnemy1stParam(csEnemy* enemy);
    void setMissile1stParam(csMissile* missile);
    void entryDestroyList(csArticle* article) {
        m_destroyList.pushBack(article);
    }
    void removeCoinAll();
    void removeFigureAll();
    void removeEnemyAll();
    void removeMissileAll();
};

extern csCoinshooter* lbl_20_bss_8;
extern int lbl_20_data_438[5];
extern int lbl_20_data_44C[5];

struct csElementEntry {
    csElement* m_element;
    int m_group;
};

class csModuleInterface {
public:
    virtual ~csModuleInterface() { }
};

class csModule : public csModuleInterface {
public:
    hkArray<csElementEntry> m_elements; // 0x04
    csWorld* m_world;                   // 0x10

    csModule();
    virtual ~csModule();
    virtual void initLoadParam();
    virtual void removeWork();
};

struct csCoinParam {
    s32 m_00;
    s32 m_04;
    s32 m_08;
    s32 m_0C;
    float m_10;
    s32 m_14;
    float m_18;
    float m_1C;
    s32 m_20;
    s32 m_24;
    s32 m_28;
    s32 m_2C;
    s32 m_30;
    s32 m_34;
    s32 m_38;
    s32 m_3C;
    s32 m_40;
    float m_44;
    float m_48;
    s32 m_4C;
    s32 m_50;
    s32 m_54;
    s32 m_58;
    s32 m_5C;
    s32 m_60;
    s32 m_64;
    s32 m_68;
    s32 m_6C;
    s32 m_70;
    s32 m_74;
    s32 m_78;
    s32 m_7C;
    s32 m_80;
    s32 m_84;
    s32 m_88;
    float m_8C;
    float m_90;
    s32 m_94;
    s32 m_98;
    s32 m_9C;
    s32 m_A0;
    s32 m_A4;
    s32 m_A8;
    s32 m_AC;
    s32 m_B0;
    s32 m_B4;
    s32 m_B8;
    s32 m_BC;
    s32 m_C0;
    s32 m_C4;
    s32 m_C8;
    s32 m_CC;
    s32 m_D0;
    s32 m_D4;
    s32 m_D8;
    s32 m_DC;
    s32 m_E0;
    s32 m_E4;
    s32 m_E8;
    s32 m_EC;
    s32 m_F0;
    s32 m_F4;
    s32 m_F8;
    s32 m_FC;
    s32 m_100;
    s32 m_104;
    s32 m_108;
    s32 m_10C;
    s32 m_110;
    s32 m_114;
    s32 m_118;
    s32 m_11C;
    s32 m_120;
    s32 m_124;
    s32 m_128;
    s32 m_12C;
    s32 m_130;
    s32 m_134;
    s32 m_138;
    s32 m_13C;
    s32 m_140;
    s32 m_144;
    s32 m_148;
    s32 m_14C;
    s32 m_150;
    s32 m_154;
    s32 m_158;
    s32 m_15C;
    s32 m_160;
    s32 m_164;
    s32 m_168;
    s32 m_16C;
    s32 m_170;
    float m_174;
    float m_178;
    float m_17C;
};

class csSampleModule : public csModule {
public:
    csCoinshooter* m_shooter;     // 0x14
    hkPhysicsSystem* m_physSys18; // 0x18
    hkPhysicsSystem* m_physSys1C; // 0x1C
    phContainer* m_container20;   // 0x20
    phContainer* m_container24;   // 0x24

    csSampleModule();
    virtual ~csSampleModule();
    virtual void initLoadParam();
    virtual void removeWork();
    void setCoinParam(csCoinParam* param);
};

// NEAR: same size; three saved registers rotate (target: this r31, zero r30, .rodata base r29; here the base takes r31)
// and with them the arguments around the quake pointer and four instructions change places.
csSampleModule::csSampleModule() {
    m_shooter = lbl_20_bss_8;
    gfSlowManager::reset();
    gfSlowManager::requestSlow(1);
    m_shooter->m_cameraController = CameraController::create();
    m_shooter->m_cameraController->changeInput(CameraController::Default);
    gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
    camera->m_transformFlag.m_mask = 0xE1;
    camera->unkD0 = 0.87266463f;
    camera->m_targetPos = Vec3f(0.0f, 0.0f, -70.0f);
    camera->unkFA.m_mask |= 0x2;
    camera->unkCC = 233.0f;
    camera->unkFA.m_mask |= 0x80;
    Vec2f rot(-0.9250245f, 0.0f);
    camera->m_rot.m_x = rot.m_x;
    camera->m_rot.m_y = rot.m_y;
    camera->m_rot.m_z = 0.0f;
    camera->unkFA.m_mask |= 0x40;
    camera->calc();
    m_shooter->m_quake = m_shooter->m_cameraController->m_quake;
    gmSetRule* setRule = g_GameGlobal->m_setRule;
    m_shooter->m_unk5C = setRule->unk20;
    m_shooter->m_padNo = setRule->m_ctrlNamePlayerNo;
    hkWorldCinfo cinfo;
    cinfo.setupSolverInfo(hkWorldCinfo::SOLVER_TYPE_4ITERS_MEDIUM);
    cinfo.m_enableDeactivation = false;
    cinfo.m_gravity = hkVector4(0.0f, -98.0f, 0.0f, 0.0f);
    cinfo.setBroadPhaseWorldSize(2000.0f);
    cinfo.m_broadPhaseBorderBehaviour = hkWorldCinfo::BROADPHASE_BORDER_DO_NOTHING;
    cinfo.m_collisionTolerance = 1.0f;
    m_world->createPhysicsWorld(cinfo);
    fn_802CB484(m_world->m_hkWorld->m_collisionDispatcher);
    hkGroupFilter& filter = m_shooter->m_groupFilter;
    filter.enableCollisionsUsingBitfield(0xFE, 0xFE);
    filter.enableCollisionsUsingBitfield(1, 0xFFFFFFFF);
    filter.enableCollisionsUsingBitfield(0xFFFFFFFF, 1);
    filter.disableCollisionsBetween(5, 5);
    filter.disableCollisionsBetween(5, 1);
    filter.disableCollisionsBetween(7, 7);
    m_shooter->m_groupFilter.disableCollisionsBetween(1, 2);
    IfFigureLoader::create(static_cast<itFigureManager*>(itManager::getInstance()->m_figureManager)->m_figList, 4);
    IfCoinShooter::create();
    lbl_805A0310->setCoinCount(m_shooter->m_coinCount, false);
    m_shooter->m_unk45 = 0;
    m_shooter->m_sndGroup = g_sndSystem->loadSoundGroup(static_cast<SndGroupID>(0x71), 0x1B, false);
    m_shooter->m_unk46 = 0;
    m_shooter->m_archive = new (static_cast<Heaps::HeapType>(0x2B)) gfArchive();
    fn_800151FC(m_shooter->m_archive, "/minigame/coinshooter/cs_pack.pac", static_cast<Heaps::HeapType>(0x2A), 0, 0, 0xFF);
    m_shooter->m_unk40 = 0;
    m_shooter->m_unk42 = 0;
}

static ftStatusUniqProcessTag lbl_20_bss_20(0xFF, 0);
static ftStatusUniqProcessTag lbl_20_bss_28(0xFF, 1);

// Body parameters of a capsule (same layout as in ph_actor.cpp).
struct phCapsuleParam {
    int m_motionType;
    Vec3f m_position;
    float m_mass;
    float m_friction;
    float m_linearDamping;
    float m_angularDamping;

    // HYPOTHESIS: the constructor takes a vector by value and does not use it (a dead copy of it stays on the stack).
    phCapsuleParam(Vec3f) {
        m_motionType = 6;
        m_mass = 1.0f;
        m_friction = 1.0f;
        m_linearDamping = 4.0f;
        m_angularDamping = 1.0f;
    }
};

extern "C" u32 fn_80099B74(phActor* actor, const Vec3f* a, const Vec3f* b, const float* radius, const phCapsuleParam* param);
extern "C" void fn_8003F074(Matrix* mtx, float x, float y, float z);
extern "C" nw4r::g3d::ScnMdl* fn_801B0A28(u8*, MEMAllocator*, nw4r::g3d::ResMdl, nw4r::math::MTX34*, u32*, nw4r::math::MTX34*,
                                         nw4r::math::MTX33*, nw4r::math::MTX34*, int, int,
                                         nw4r::g3d::DrawResMdlReplacement*, u32*, int);
void ScnMdl_SetNodeMtx(nw4r::g3d::ScnMdl* scnMdl, u32 node, const Matrix* mtx);
void ResNode_SetScale(nw4r::g3d::ResNode* node, float x, float y, float z);
extern "C" void fn_802EFD3C(hkWorld* world, hkGroupFilter* filter, const hkBool& update, u8 updateMode, u8 updateShapeCollections);

// HYPOTHESIS: an inline in the original; it builds the animation word by word like grPalutenaNewModelAnim (st_palutena).
static inline gfModelAnimation* newModelAnim(nw4r::g3d::ResFile* resFile) {
    gfModelAnimation* anim = static_cast<gfModelAnimation*>(operator new(sizeof(gfModelAnimation), Heaps::MenuInstance));
    if (anim != NULL) {
        anim->m_resFile = *resFile;
        anim->_spacer[0] = 1;
        anim->m_anmObjVisRes = NULL;
        anim->m_anmObjChrRes = NULL;
        anim->m_anmObjTexPatRes = NULL;
        anim->m_anmObjTexSrtRes = NULL;
        anim->m_anmObjMatClrRes = NULL;
        anim->m_anmObjShpRes = NULL;
    }
    return anim;
}

// MATCH-ONLY: the texture SRT animation is also written to a stack word that is never read (null first, then the resource);
// the helpers in gf_model.h do not have it, so this unit has its own overloads. Neither the declaration of that word nor
// the split into two functions is known.
inline void setTexSortAnim(u32 animId, nw4r::g3d::ResMdl model, gfModelAnimation* modelAnim, Heaps::HeapType heap,
                           nw4r::g3d::ResAnmTexSrtData* volatile& animData) {
    int instanceSize;
    nw4r::g3d::ResAnmTexSrt anim = modelAnim->m_resFile.GetResAnmTexSrt(animId);
    animData = anim.ptr();
    if (anim.IsValid()) {
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(heap);
        nw4r::g3d::AnmObjTexSrtRes* anmObj = nw4r::g3d::AnmObjTexSrtRes::Construct(allocator, &instanceSize, anim, model, false);
        if (anmObj != NULL) {
            anmObj->Bind(model);
            if (modelAnim->m_anmObjTexSrtRes != NULL) {
                modelAnim->m_anmObjTexSrtRes->Destroy();
            }
            modelAnim->m_anmObjTexSrtRes = anmObj;
        }
    }
}

inline void setTexSortAnim2(u32 animId, nw4r::g3d::ResMdl model, gfModelAnimation* modelAnim, Heaps::HeapType heap) {
    nw4r::g3d::ResAnmTexSrtData* volatile animData = NULL;
    if (animId < modelAnim->m_resFile.GetResAnmTexSrtNumEntries()) {
        setTexSortAnim(animId, model, modelAnim, heap, animData);
    }
}

// BYTES: the zero indices lie between the radii in .data, not in .bss.
#pragma explicit_zero_data on
static float lbl_20_data_914 = 10.0f;
static s32 lbl_20_data_918 = 0;
static float lbl_20_data_91C = 8.7f;
static s32 lbl_20_data_920 = 0;
static float lbl_20_data_924 = 12.0f;
static s32 lbl_20_data_928 = 0;
#pragma explicit_zero_data reset

// NEAR: the size and every instruction agree except the place of one store (the null of setTexSortAnim2, two instructions
// early); the address of lbl_20_data_438 is coloured after the constants 0 and 1 and fn_801B0A28 (r28 instead of r31)
// and two registers are swapped (r16/r17) in the colour animation block.
void csSampleModule::initLoadParam() {
    m_shooter = lbl_20_bss_8;
    m_container20 = NULL;
    m_container24 = NULL;
    m_shooter->m_unk304 = static_cast<csCoinParamFile*>(m_shooter->m_archive->getData(static_cast<ARCNodeType>(1), 0, 0xFFFE));
    setCoinParam(static_cast<csCoinParam*>(static_cast<void*>(static_cast<u8*>(static_cast<void*>(m_shooter->m_unk304)) + m_shooter->m_unk304->m_paramOffset)));
    m_shooter->m_unk314 = m_shooter->m_archive->getData(static_cast<ARCNodeType>(1), 1, 0xFFFE);
    m_container20 = new (Heaps::MenuInstance) phContainer();
    m_container20->applyData(m_shooter->m_unk314);
    m_physSys18 = static_cast<hkPhysicsSystem**>(m_container20->m_arrayA.m_data)[0];
    for (int i = 0; i < m_container20->m_arrayB.m_size; i++) {
        hkRigidBody* body = static_cast<hkRigidBody**>(m_container20->m_arrayB.m_data)[i];
        hkRigidBodyCinfo info;
        body->getCinfo(info);
        const char* name = body->m_name;
        if (hkString::strCmp(name, "ragdoll_Hole01") == 0) {
            m_shooter->m_unk2DC = body;
        } else if (hkString::strCmp(name, "ragdoll_Hole02") == 0) {
            m_shooter->m_unk2E0 = body;
        } else if (hkString::strCmp(name, "ragdoll_Hole03") == 0) {
            m_shooter->m_unk2E4 = body;
        } else if (hkString::strCmp(name, "ragdoll_Hole04") == 0) {
            m_shooter->m_unk2E8 = body;
        } else if (hkString::strCmp(name, "ragdoll_wallF") == 0) {
            body->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 2;
            body->m_material.m_restitution = 0.0f;
        } else if (hkString::strCmp(name, "ragdoll_wallA") == 0 || hkString::strCmp(name, "ragdoll_wallB") == 0
                   || hkString::strCmp(name, "ragdoll_wallC") == 0 || hkString::strCmp(name, "ragdoll_wallD") == 0
                   || hkString::strCmp(name, "ragdoll_wallE") == 0) {
            body->m_material.m_restitution = 0.2f;
        } else {
            body->m_material.m_restitution = 0.0f;
        }
        hkVector4 position = body->getMotion()->getTransform().m_translation;
        info.m_shape->getType();
        hkVector4 vertex;
        static_cast<hkConvexShape*>(info.m_shape)->getFirstVertex(vertex);
    }
    m_world->m_hkWorld->addPhysicsSystem(m_physSys18);
    csCoin* coin = m_shooter->newCoin();
    m_shooter->m_resFile31C = nw4r::g3d::ResFile(m_shooter->m_archive->getData(static_cast<ARCNodeType>(1), 2, 0xFFFE));
    nw4r::g3d::ResFile::Init(&m_shooter->m_resFile31C);
    m_shooter->m_resFile31C.Bind();
    gfSceneRoot* sceneRoot = g_gfSceneRoot;
    nw4r::g3d::ResMdl resMdl = m_shooter->m_resFile31C.GetResMdl(1);
    u32 size;
    MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
    m_shooter->m_bgMdl = nw4r::g3d::ScnMdl::Construct(allocator, &size, resMdl, 0, 1, fn_801B0A28);
    nw4r::g3d::ResMat resMat = resMdl.GetResMat(1);
    resMat.Bind(m_shooter->m_resFile31C);
    if (m_shooter->m_resFile31C.HasResAnmScn()) {
        nw4r::g3d::ResAnmScn anmScn = m_shooter->m_resFile31C.GetResAnmScn(0);
        anmScn.Bind();
        sceneRoot->setResAnmScn(&anmScn, Heaps::MenuInstance);
    }
    {
        Matrix mtx(true);
        mtx.setIdentity();
        Vec3f vec(0.0f, 0.0f, 0.0f);
        fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
        vec.set(0.0f, 0.0f, 0.0f);
        mtx.rot(&vec);
        ScnMdl_SetNodeMtx(m_shooter->m_bgMdl, 0, &mtx);
    }
    sceneRoot->add(gfSceneRoot::Layer_Ground, m_shooter->m_bgMdl);
    m_shooter->m_unk2F0 = resMdl.GetResNode("Shooter");
    bool isValid;
    if (m_shooter->m_unk2F0.IsValid()) {
        isValid = true; // MATCH-ONLY: keeps the test, the result is never read
    }
    ResNode_SetScale(&m_shooter->m_unk2F0, 0.0f, 0.0f, 0.0f);
    int i;
    char* nodeName = "Hole01";
    for (i = 0; i < 4; i++) {
        nodeName[5] = i + '1';
        m_shooter->m_unk2F4[i] = resMdl.GetResNode(nodeName);
    }
    m_shooter->m_unk198 = m_shooter->m_resFile31C.GetResMdl(0);
    coin->m_scnMdl = nw4r::g3d::ScnMdl::Construct(allocator, &size, m_shooter->m_unk198, 0, 1, fn_801B0A28);
    resMat = m_shooter->m_unk198.GetResMat(0);
    resMat.Bind(m_shooter->m_resFile31C);
    sceneRoot->add(gfSceneRoot::Layer_Ground, coin->m_scnMdl);
    csEnemy* enemy = m_shooter->newEnemy();
    {
        phCapsuleParam param(Vec3f(0.0f, 0.0f, 0.0f));
        param.m_position = Vec3f(90.0f, -100.0f, -130.0f);
        fn_80099B74(&static_cast<phActor&>(*enemy), &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 10.0f, 0.0f), &lbl_20_data_914, &param);
        m_world->addArticle(enemy);
        hkRigidBody* body = enemy->m_entries[lbl_20_data_918].m_shape->m_rigidBody;
        body->m_collidable.m_broadPhaseHandle.m_objectQualityType = 2;
        enemy->m_rigidBody = body;
        body->m_material.m_restitution = 0.0f;
        hkRigidBody* rigidBody = enemy->m_rigidBody;
        rigidBody->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 2;
        enemy->m_kind = 4;
        m_shooter->setEnemy1stParam(enemy);
    }
    {
        csFigure* figure = m_shooter->newFigure();
        phCapsuleParam param(Vec3f(0.0f, 0.0f, 0.0f));
        param.m_position = Vec3f(90.0f, 5.0f, -170.0f);
        fn_80099B74(&static_cast<phActor&>(*figure), &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 10.0f, 0.0f), &lbl_20_data_91C, &param);
        m_world->addArticle(figure);
        hkRigidBody* body = figure->m_entries[lbl_20_data_920].m_shape->m_rigidBody;
        body->m_collidable.m_broadPhaseHandle.m_objectQualityType = 2;
        figure->m_rigidBody = body;
        body->m_material.m_restitution = 0.0f;
        hkRigidBody* rigidBody = figure->m_rigidBody;
        rigidBody->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 2;
    }
    m_shooter->m_unk35B = 3;
    m_shooter->m_unk35C = 1;
    m_shooter->m_unk33C[0] = 0;
    for (int i = 1; i < m_shooter->m_unk35B; i++) {
        csFigure* fig = m_shooter->newFigure();
        m_shooter->m_unk33C[i] = 0;
        hkArray<csFigure*> figures;
        figures = m_shooter->getFigures();
        fig->m_rigidBody = figures[0]->m_rigidBody->clone();
        figures[0]->m_rigidBody->m_world->addEntity(fig->m_rigidBody, 1);
    }
    csMissile* missile = m_shooter->newMissile();
    {
        phCapsuleParam param(Vec3f(0.0f, 0.0f, 0.0f));
        param.m_position = Vec3f(20.0f, -100.0f, -190.0f);
        fn_80099B74(&static_cast<phActor&>(*missile), &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(0.0f, 10.0f, 0.0f), &lbl_20_data_924, &param);
        m_world->addArticle(missile);
        hkRigidBody* body = missile->m_entries[lbl_20_data_928].m_shape->m_rigidBody;
        body->m_collidable.m_broadPhaseHandle.m_objectQualityType = 2;
        missile->m_rigidBody = body;
        body->m_material.m_restitution = 0.0f;
        hkRigidBody* rigidBody = missile->m_rigidBody;
        rigidBody->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 2;
        m_shooter->setMissile1stParam(missile);
    }
    for (int i = 0; i < 5; i++) {
        const int* num = &lbl_20_data_438[i];
        m_shooter->m_unk320[i] = static_cast<nw4r::g3d::ResFileData*>(m_shooter->m_archive->getData(static_cast<ARCNodeType>(1), i + 3, 0xFFFE));
        nw4r::g3d::ResFile resFile(m_shooter->m_unk320[i]);
        nw4r::g3d::ResFile::Init(&resFile);
        resFile.Bind();
        m_shooter->m_unk39C[i] = resFile.GetResMdl(0);
        nw4r::g3d::ResMat mat = m_shooter->m_unk39C[i].GetResMat(0);
        mat.Bind(resFile);
        for (int j = 0; j < *num; j++) {
            u32 mdlSize;
            MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
            m_shooter->m_enemyMdls[i][j] = nw4r::g3d::ScnMdl::Construct(allocator, &mdlSize, m_shooter->m_unk39C[i], 0x34C, 1, fn_801B0A28);
            m_shooter->m_enemyAnims[i][j] = newModelAnim(&resFile);
            if (m_shooter->m_enemyAnims[i][j]->m_resFile.GetResAnmChrNumEntries() != 0 ? true : false) {
                nw4r::g3d::ResMdl mdl = resFile.GetResMdl(0);
                setChrAnim2(0, mdl, m_shooter->m_enemyAnims[i][j], Heaps::MenuInstance);
            }
            if (m_shooter->m_enemyAnims[i][j]->m_resFile.GetResAnmVisNumEntries() != 0 ? true : false) {
                nw4r::g3d::ResMdl mdl = resFile.GetResMdl(0);
                setVisibilityAnim2(0, mdl, m_shooter->m_enemyAnims[i][j], Heaps::MenuInstance);
            }
            if (m_shooter->m_enemyAnims[i][j]->m_resFile.GetResAnmTexSrtNumEntries() != 0 ? true : false) {
                nw4r::g3d::ResMdl mdl = resFile.GetResMdl(0);
                setTexSortAnim2(static_cast<u32>(0), mdl, m_shooter->m_enemyAnims[i][j], Heaps::MenuInstance);
            }
            if (m_shooter->m_enemyAnims[i][j]->m_resFile.GetResAnmClrNumEntries() != 0 ? true : false) {
                nw4r::g3d::ResMdl mdl = resFile.GetResMdl(0);
                setColorAnim2(0, mdl, m_shooter->m_enemyAnims[i][j], Heaps::MenuInstance);
            }
            m_shooter->m_enemyAnims[i][j]->_spacer[0] = 0;
            gfModelAnimation::bind(m_shooter->m_enemyMdls[i][j], m_shooter->m_enemyAnims[i][j]);
            m_shooter->m_enemyAnims[i][j]->setFrame(0.0f);
            m_shooter->m_enemyAnims[i][j]->setUpdateRate(1.0f);
        }
    }
    m_shooter->m_resFile334 = nw4r::g3d::ResFile(m_shooter->m_archive->getData(static_cast<ARCNodeType>(1), 8, 0xFFFE));
    nw4r::g3d::ResFile::Init(&m_shooter->m_resFile334);
    m_shooter->m_resFile334.Bind();
    {
        gfSceneRoot* sceneRoot = g_gfSceneRoot;
        u32 size;
        m_shooter->m_unk19C = m_shooter->m_resFile334.GetResMdl(0);
        MEMAllocator* allocator = gfHeapManager::getMEMAllocator(Heaps::MenuInstance);
        missile->m_scnMdl28 = nw4r::g3d::ScnMdl::Construct(allocator, &size, m_shooter->m_unk19C, 0, 1, fn_801B0A28);
        nw4r::g3d::ResMat mat = m_shooter->m_unk19C.GetResMat(0);
        mat.Bind(m_shooter->m_resFile334);
        missile->m_modelAnim = new (Heaps::MenuInstance) gfModelAnimation(&nw4r::g3d::ResFile(m_shooter->m_resFile334), &nw4r::g3d::ResMdl(m_shooter->m_unk19C), true, static_cast<u32>(0), Heaps::MenuInstance);
        missile->m_modelAnim->_spacer[0] = 0;
        gfModelAnimation::bind(missile->m_scnMdl28, missile->m_modelAnim);
        missile->m_modelAnim->setFrame(0.0f);
        missile->m_modelAnim->setUpdateRate(1.0f);
        Matrix mtx(true);
        mtx.setIdentity();
        Vec3f vec(0.0f, -100.0f, 0.0f);
        fn_8003F074(&mtx, vec.m_x, vec.m_y, vec.m_z);
        vec.set(0.0f, 0.0f, 0.0f);
        mtx.rot(&vec);
        ScnMdl_SetNodeMtx(missile->m_scnMdl28, 0, &mtx);
        sceneRoot->add(gfSceneRoot::Layer_Ground, missile->m_scnMdl28);
    }
    for (int i = 0; i < m_shooter->m_unk370 - 1; i++) {
        m_shooter->makeMissile();
    }
    m_shooter->m_unk338 = m_shooter->m_archive->getData(static_cast<ARCNodeType>(1), 9, 0xFFFE);
    m_container24 = new (Heaps::MenuInstance) phContainer();
    m_container24->applyData(m_shooter->m_unk338);
    hkPhysicsSystem** systems = static_cast<hkPhysicsSystem**>(m_container24->m_arrayA.m_data);
    m_physSys1C = systems[0];
    hkRigidBody** bodies = static_cast<hkRigidBody**>(m_container24->m_arrayB.m_data);
    coin->m_rigidBody = bodies[0];
    hkRigidBodyCinfo info;
    coin->m_rigidBody->getCinfo(info);
    // BYTES: a value of an aligned type switches the copy propagation of the whole function off.
    hkSimdReal positionX = 0.0f;
    hkVector4 position(positionX, 4.2f, 100.0f);
    coin->m_rigidBody->setPosition(position);
    info.m_shape->getType();
    coin->m_rigidBody->setMass(0.4f);
    hkMaterial& material = coin->m_rigidBody->m_material;
    material.m_friction = 0.02f;
    coin->m_rigidBody->getMotion()->m_motionState.m_linearDamping = 0.001f;
    coin->m_rigidBody->getMotion()->m_motionState.m_angularDamping = 0.001f;
    coin->m_rigidBody->getMotion()->m_motionState.m_maxLinearVelocity = 10000.0f;
    hkVector4 velocity;
    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
    coin->m_rigidBody->setLinearVelocity(velocity);
    velocity.set(0.0f, 0.0f, 0.0f, 1.0f);
    coin->m_rigidBody->setAngularVelocity(velocity);
    m_world->m_hkWorld->addPhysicsSystem(m_physSys1C);
    hkMaterial& coinMaterial = coin->m_rigidBody->m_material;
    coinMaterial.m_restitution = 0.4f;
    coin->m_rigidBody->m_collidable.m_broadPhaseHandle.m_collisionFilterInfo = 1;
    m_shooter->m_groupFilter.disableCollisionsBetween(1, 2);
    fn_802EFD3C(coin->m_rigidBody->m_world, &m_shooter->m_groupFilter, hkBool(true), 0, 1);
    coin->m_unk3C = 0;
    coin->m_unk3D = 0;
    m_shooter->m_unk318 = static_cast<nw4r::g3d::ResFileData*>(m_shooter->m_archive->getData(static_cast<ARCNodeType>(1), 10, 0xFFFE));
    m_shooter->m_path2D0 = new (Heaps::MenuInstance) csMotionPath();
    m_shooter->m_path2D0->loadPathData(m_shooter->m_unk318, 0);
    m_shooter->m_path2D0->createAttachMotionPath(m_shooter->m_unk318);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < lbl_20_data_44C[i]; j++) {
            m_shooter->m_paths[i][j] = new (Heaps::MenuInstance) csMotionPath();
            if (i == 1 && j >= 2) {
                m_shooter->m_paths[i][j]->loadPathData(m_shooter->m_unk320[i], j + 11);
            } else {
                m_shooter->m_paths[i][j]->loadPathData(m_shooter->m_unk320[i], j + 1);
            }
            m_shooter->m_paths[i][j]->createAttachMotionPath(m_shooter->m_unk320[i]);
        }
    }
    m_shooter->m_unk23C = 0.0f;
    enemy->setEnemyModel();
    int count = lbl_20_data_438[enemy->m_kind];
    for (int i = 1; i < count; i++) {
        m_shooter->makeEnemy();
    }
    m_shooter->m_unk41 = 1;
}

void csSampleModule::setCoinParam(csCoinParam* param) {
    m_shooter->m_unk6C = param->m_00;
    m_shooter->m_unk70 = param->m_04;
    m_shooter->m_unk74 = param->m_08;
    m_shooter->m_unk78 = param->m_0C;
    m_shooter->m_unk80 = param->m_10;
    m_shooter->m_unk54 = param->m_14;
    m_shooter->m_unk84 = param->m_18;
    m_shooter->m_unk88 = param->m_1C;
    m_shooter->m_unk8C = param->m_20;
    m_shooter->m_unk90 = param->m_24;
    m_shooter->m_unk94 = param->m_28;
    m_shooter->m_unk98 = param->m_2C;
    m_shooter->m_unk9C = param->m_30;
    m_shooter->m_unkA0 = param->m_34;
    m_shooter->m_unkA4 = param->m_38;
    m_shooter->m_unkBC = param->m_3C;
    m_shooter->m_unkC0 = param->m_40;
    m_shooter->m_unkC4 = param->m_44;
    m_shooter->m_unkC8 = param->m_48;
    m_shooter->m_unkCC = param->m_4C;
    m_shooter->m_unkD0 = param->m_50;
    m_shooter->m_unk18C = param->m_54;
    m_shooter->m_unk18D = param->m_58;
    m_shooter->m_unk18E = param->m_5C;
    m_shooter->m_unkD4 = param->m_60;
    m_shooter->m_unkD8 = param->m_64;
    m_shooter->m_unkDC = param->m_68;
    m_shooter->m_unkE0 = param->m_6C;
    m_shooter->m_unkE4 = param->m_70;
    m_shooter->m_unkE8 = param->m_74;
    m_shooter->m_unkEC = param->m_78;
    m_shooter->m_unkF0 = param->m_7C;
    m_shooter->m_unkF4 = param->m_80;
    m_shooter->m_unkF8 = param->m_84;
    m_shooter->m_unkFC = param->m_88;
    m_shooter->m_unk100 = param->m_8C;
    m_shooter->m_unk104 = param->m_90;
    m_shooter->m_unk108 = param->m_94;
    m_shooter->m_unk109 = param->m_98;
    m_shooter->m_unk10A = param->m_9C;
    m_shooter->m_unk10B = param->m_A0;
    m_shooter->m_unk10C = param->m_A4;
    m_shooter->m_unk10D = param->m_A8;
    m_shooter->m_unk10E = param->m_AC;
    m_shooter->m_unk10F = param->m_B0;
    m_shooter->m_unk110 = param->m_B4;
    m_shooter->m_unk111 = param->m_B8;
    m_shooter->m_unk114 = param->m_BC;
    m_shooter->m_unk118 = param->m_C0;
    m_shooter->m_unk11C = param->m_C4;
    m_shooter->m_unk120 = param->m_C8;
    m_shooter->m_unk128 = param->m_CC;
    m_shooter->m_unk12C = param->m_D0;
    m_shooter->m_unk12D = param->m_D4;
    m_shooter->m_unk12E = param->m_D8;
    m_shooter->m_unk12F = param->m_DC;
    m_shooter->m_unk130 = param->m_E0;
    m_shooter->m_unk131 = param->m_E4;
    m_shooter->m_unk132 = param->m_E8;
    m_shooter->m_unk133 = param->m_EC;
    m_shooter->m_unk134 = param->m_F0;
    m_shooter->m_unk135 = param->m_F4;
    m_shooter->m_unk136 = param->m_F8;
    m_shooter->m_unk137 = param->m_FC;
    m_shooter->m_unk138 = param->m_100;
    m_shooter->m_unk139 = param->m_104;
    m_shooter->m_unk13A = param->m_108;
    m_shooter->m_unk13B = param->m_10C;
    m_shooter->m_unk13C = param->m_110;
    m_shooter->m_unk140 = param->m_114;
    m_shooter->m_unk144 = param->m_118;
    m_shooter->m_unk148 = param->m_11C;
    m_shooter->m_unk14C = param->m_120;
    m_shooter->m_unk150 = param->m_124;
    m_shooter->m_unk154 = param->m_128;
    m_shooter->m_unk158 = param->m_12C;
    m_shooter->m_unk15C = param->m_130;
    m_shooter->m_unk160 = param->m_134;
    m_shooter->m_unk164 = param->m_138;
    m_shooter->m_unk168 = param->m_13C;
    m_shooter->m_unk16C = param->m_140;
    m_shooter->m_unk170 = param->m_144;
    m_shooter->m_unk174 = param->m_148;
    m_shooter->m_unk178 = param->m_14C;
    m_shooter->m_unk17C = param->m_150;
    m_shooter->m_unk17D = param->m_154;
    m_shooter->m_unk17E = param->m_158;
    m_shooter->m_unk17F = param->m_15C;
    m_shooter->m_unk180 = param->m_160;
    m_shooter->m_unk181 = param->m_164;
    m_shooter->m_unk182 = param->m_168;
    m_shooter->m_unk183 = param->m_16C;
    m_shooter->m_unk37C = param->m_170;
    m_shooter->m_unk390 = param->m_174;
    m_shooter->m_unk394 = param->m_178;
    m_shooter->m_unk398 = param->m_17C;
}

csSampleModule::~csSampleModule() {
}

// HYPOTHESIS: an inline in the original (the scene root pointer is coloured like an inline's parameter); no map names it.
static inline void unbindBgMdl(gfSceneRoot* sceneRoot, nw4r::g3d::ScnMdl* scnMdl) {
    gfModelAnimation::unbind(scnMdl);
    sceneRoot->removeResAnmScn();
}

void csSampleModule::removeWork() {
    g_sndSystem->freeGroup(m_shooter->m_sndGroup, 0);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 7; j++) {
            if (m_shooter->m_paths[i][j] != NULL) {
                m_shooter->m_paths[i][j]->m_unk20 = 1;
                m_shooter->entryDestroyList(m_shooter->m_paths[i][j]);
            }
        }
    }
    m_shooter->m_path2D0->m_unk20 = 1;
    m_shooter->entryDestroyList(m_shooter->m_path2D0);
    if (m_physSys1C != NULL) {
        m_world->m_hkWorld->removePhysicsSystem(m_physSys1C);
    }
    if (m_physSys18 != NULL) {
        m_world->m_hkWorld->removePhysicsSystem(m_physSys18);
    }
    if (m_container24 != NULL) {
        m_container24->relAll();
        delete m_container24;
    }
    if (m_container20 != NULL) {
        m_container20->relAll();
        delete m_container20;
    }
    if (m_shooter->m_bgMdl != NULL) {
        unbindBgMdl(g_gfSceneRoot, m_shooter->m_bgMdl);
        m_shooter->m_bgMdl->Destroy();
    }
    if (m_shooter != NULL) {
        m_shooter->removeCoinAll();
        m_shooter->removeFigureAll();
        m_shooter->removeEnemyAll();
        m_shooter->removeMissileAll();
    }
    delete m_shooter->m_archive;
    m_shooter->m_resFile334.Release();
    m_shooter->m_resFile31C.Release();
    fn_8009DEE8();
    g_gfPadSystem->stopMotor(m_shooter->m_padNo);
}
