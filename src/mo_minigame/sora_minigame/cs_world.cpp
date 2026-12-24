#define EF_SCREEN_REQUEST_FLASH_BY_VALUE
#define HK_ARRAY_ASSIGN_TEST_IN_PLACE
#include <types.h>
#include <cm/cm_quake.h>
#include <ec/ec_mgr.h>
#include <ef/ef_screen.h>
#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_camera.h>
#include <gf/gf_pad_status.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <gm/gm_lib.h>
#include <gm/gm_syssave_task.h>
#include <havok/hkArray.h>
#include <havok/hkBase.h>
#include <havok/hkMemory.h>
#include <havok/hkWorld.h>
#include <havok/hkWorldCinfo.h>
#include <havok/hkEntity.h>
#include <havok/hkRigidBody.h>
#include <if/if_minigame_coin_shooter.h>
#include <math.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <ph/ph_world.h>
#include <ph/ph_actor.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <sr/sr_common.h>

extern "C" u32 fn_8005F7FC(ecMgr* mgr, EfID effectId, u32 resourceId, const Vec3f* pos, const Vec3f* rot, const Vec3f* scale);
extern "C" u32 fn_80051844(u32 level);
extern "C" void fn_80052AC0(u16 id, int num);
extern "C" void fn_80051440(u32 num);
u32 gmGetCoinNum();
void ResNode_SetScale(nw4r::g3d::ResNode* node, float x, float y, float z);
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

struct phShape {
    hkEntity* m_entity; // 0x00
};

class csArticle : public csElement, public phActor {
public:
    virtual ~csArticle();
    virtual void beginOperation();
    virtual void afterOperation();
    virtual void debugDraw();
    virtual void applyDestroy();
};

class csFigure : public csArticle {
public:
    u8 m_unk18[0x48 - 0x18];
    s32 m_unk48; // 0x48
};

class csEnemy : public csArticle {
public:
    u8 m_unk18[0x44 - 0x18];
    s32 m_state; // 0x44
    u8 m_unk48[0x50 - 0x48];
    s32 m_kind; // 0x50
};

class csMissile : public csArticle {
public:
    u8 m_unk18[0x5C - 0x18];
    s32 m_unk5C; // 0x5C
};

class csCoin : public csArticle {
public:
    u8 m_unk18[0x2C - 0x18];
    float m_unk2C; // 0x2C
    float m_unk30; // 0x30
    u32 m_unk34;   // 0x34
    s32 m_unk38;   // 0x38
    u8 m_unk3C;    // 0x3C
    u8 m_unk3D;    // 0x3D

    csCoin();
};

class csPathArticle {
public:
    static void checkBonusFire(const Vec3f* pos, bool hit);
};

class csModuleInterface {
public:
    virtual ~csModuleInterface() { }
};

struct csElementEntry {
    csElement* m_element;
    int m_group;
};

class csWorld;

class csModule : public csModuleInterface {
public:
    hkArray<csElementEntry> m_elements; // 0x04
    csWorld* m_world;                   // 0x10

    virtual ~csModule();
    virtual void initLoadParam();
    virtual void removeWork();
};

extern "C" void fn_20_D34C(csCoin* coin);

class csWorld : public csElement, public phWorld {
public:
    u32 m_unk10; // 0x10
    u32 m_unk14; // 0x14
    u8 m_unk18;  // 0x18
    u32 m_unk1C; // 0x1C
    u32 m_unk20; // 0x20
    s32 m_unk24; // 0x24
    s32 m_unk28; // 0x28
    u32 m_unk2C; // 0x2C

    virtual ~csWorld();
    void createPhysicsWorld(const hkWorldCinfo& cinfo);
    void addArticle(csArticle* article);
    virtual void beginOperation();
    virtual void afterOperation();
    void enemyGroupBonus();
    int getEnemyKillCount();
    virtual void debugDraw();
};

class csCoinshooter {
public:
    u8 m_unk0[0x40];
    u8 m_unk40;                        // 0x40
    u8 m_unk41;                        // 0x41
    u8 m_unk42;                        // 0x42
    u8 m_unk43;                        // 0x43
    u8 m_unk44;                        // 0x44
    u8 m_unk45;                        // 0x45
    u8 m_unk46;                        // 0x46
    s32 m_unk48;                       // 0x48
    u32 m_unk4C;                       // 0x4C
    u32 m_unk50;                       // 0x50
    u32 m_unk54;                       // 0x54
    float m_unk58;                     // 0x58
    u8 m_unk5C;                        // 0x5C
    s32 m_unk60;                       // 0x60
    u8 m_unk64;                        // 0x64
    u32 m_unk68;                       // 0x68
    u8 m_unk6C[0x74 - 0x6C];
    s32 m_unk74;                       // 0x74
    s32 m_unk78;                       // 0x78
    u8 m_unk7C;                        // 0x7C
    float m_unk80;                     // 0x80
    float m_unk84;                     // 0x84
    u8 m_unk88[0x94 - 0x88];
    s32 m_unk94;                       // 0x94
    s32 m_unk98;                       // 0x98
    u32 m_unk9C;                       // 0x9C
    s32 m_unkA0;                       // 0xA0
    s32 m_unkA4;                       // 0xA4
    u8 m_unkA8;                        // 0xA8
    u8 m_unkA9;                        // 0xA9
    u8 m_unkAA[0xB0 - 0xAA];
    s32 m_unkB0;                       // 0xB0
    s32 m_unkB4;                       // 0xB4
    u8 m_unkB8;                        // 0xB8
    u8 m_unkB9[0x124 - 0xB9];
    s32 m_unk124;                      // 0x124
    u8 m_unk128[0x13C - 0x128];
    s32 m_unk13C;                      // 0x13C
    s32 m_unk140;                      // 0x140
    s32 m_unk144;                      // 0x144
    s32 m_unk148;                      // 0x148
    u8 m_unk14C[0x17C - 0x14C];
    u8 m_unk17C;                       // 0x17C
    u8 m_unk17D;                       // 0x17D
    u8 m_unk17E;                       // 0x17E
    u8 m_unk17F;                       // 0x17F
    u8 m_unk180;                       // 0x180
    u8 m_unk181;                       // 0x181
    u8 m_unk182;                       // 0x182
    u8 m_unk183;                       // 0x183
    u8 m_unk184;                       // 0x184
    float m_unk188;                    // 0x188
    u8 m_unk18C;                       // 0x18C
    u8 m_unk18D;                       // 0x18D
    u8 m_unk18E;                       // 0x18E
    void* m_unk190;                    // 0x190
    cmQuake* m_unk194;                 // 0x194
    u8 m_unk198[0x2DC - 0x198];
    hkRigidBody* m_unk2DC[4];          // 0x2DC
    nw4r::g3d::ScnMdl* m_unk2EC;       // 0x2EC
    nw4r::g3d::ResNode m_unk2F0;       // 0x2F0
    nw4r::g3d::ResNode m_unk2F4[4];    // 0x2F4
    u8 m_unk304[0x310 - 0x304];
    gfArchive* m_unk310;               // 0x310
    u8 m_unk314[0x33C - 0x314];
    u8 m_unk33C[3];                    // 0x33C
    u8 m_unk33F[0x35C - 0x33F];
    u8 m_unk35C;                       // 0x35C
    u8 m_unk35D;                       // 0x35D
    u32 m_unk360;                      // 0x360
    Vec3f m_unk364;                    // 0x364
    u8 m_unk370;                       // 0x370
    u8 m_unk371;                       // 0x371
    IfCoinShooterLabel m_unk374;       // 0x374
    u32 m_unk378;                      // 0x378
    u32 m_unk37C;                      // 0x37C
    u32 m_unk380;                      // 0x380
    s32 m_unk384;                      // 0x384
    u8 m_unk388;                       // 0x388
    float m_unk38C;                    // 0x38C
    Vec3f m_unk390;                    // 0x390
    u8 m_unk39C[0x4C0 - 0x39C];
    csModule* m_module;                // 0x4C0
    hkArray<csCoin*> m_coins;          // 0x4C4
    hkArray<csFigure*> m_figures;      // 0x4D0
    hkArray<csEnemy*> m_enemies;       // 0x4DC
    hkArray<csMissile*> m_missiles;    // 0x4E8

    void restartFigure();
    void restartEnemy();
    void restartMissile();
    bool drawReleaseCheck();
};

extern csCoinshooter* lbl_20_bss_8;


csWorld::~csWorld() {
    m_hkWorld->removeReference();
    m_hkWorld = NULL;
}

void csWorld::createPhysicsWorld(const hkWorldCinfo& cinfo) {
    m_hkWorld = new hkWorld(cinfo, 40000);
}

void csWorld::addArticle(csArticle* article) {
    for (int i = 0; i < article->m_count; i++) {
        m_hkWorld->addEntity(article->m_entries[i].m_shape->m_entity, 1);
    }
}

static char lbl_20_data_98 = 0x1E;
static char lbl_20_data_99 = 0x64;
static u8 lbl_20_data_9A = 1;
static float lbl_20_data_9C = 2.5f;

void csWorld::beginOperation() {
    csCoinshooter* shooter = lbl_20_bss_8;
    if (shooter->m_unk40 == 0 && shooter->m_unk310->unk9 && shooter->m_unk310->getReturnStatus() == 0) {
        shooter->m_unk40 = 1;
        shooter->m_module->initLoadParam();
    }
    if (shooter->m_unk45 == 0 && lbl_805A0310->isLoadFinish()) {
        shooter->m_unk45 = 1;
    }
    if (shooter->m_unk46 == 0 && g_sndSystem->isFinishLoad1(0x71)) {
        shooter->m_unk46 = 1;
    }
    if (shooter->m_unk42 == 0) {
        if (shooter->m_unk40 != 0 && shooter->m_unk45 != 0 && shooter->m_unk46 != 0) {
            lbl_805A0310->start();
            g_sndSystem->playBGM(0x270D, 0, true);
            lbl_805A01D8->m_category = 45;
            g_gfApplication->unkD0.endKeepScreen();
            shooter->m_unk48 = 0;
            shooter->m_unk4C = 0;
            shooter->m_unk42 = 1;
        } else {
            return;
        }
    }
    if (shooter->m_unk48 == 0) {
        if (++shooter->m_unk4C >= 1800) {
            gmSysSaveTask::create(0x2E);
            shooter->m_unk48 = 1;
            shooter->m_unk4C = 0;
        }
    } else {
        if (++shooter->m_unk4C >= 3600) {
            gmSysSaveTask::create(0x2E);
            shooter->m_unk48 = 1;
            shooter->m_unk4C = 0;
        }
    }
    if (shooter->m_unk45 != 0 && lbl_805A0310->isQuit()) {
        if (shooter->m_unk43 == 0) {
            g_gfApplication->unkD0.startKeepScreen();
            if (m_unk28 != -1) {
                shooter->m_unk68 += m_unk2C;
                m_unk2C = 0;
                m_unk28 = -1;
            }
            g_sndSystem->stopBGM(60);
            g_sndSystem->resumeClear();
            shooter->m_module->removeWork();
            shooter->m_unk43 = 1;
        } else if (shooter->drawReleaseCheck()) {
            shooter->m_unk44 = 1;
        }
    }
    int diff = shooter->m_unk68 * 10 - gmGetCoinNum() / 10 * 10;
    if (diff > 0) {
        fn_80051440(diff);
    } else if (diff < 0) {
        gmSubCoin(-diff);
    }
    if (shooter->m_unk43 != 0 || shooter->m_unk44 != 0) {
        return;
    }
    if (shooter->m_unk64 != 0) {
        if (shooter->m_unk378 != 0) {
            shooter->m_unk378--;
        } else {
            s32 handle = shooter->m_unk384;
            if (shooter->m_unk46 != 0) {
                g_sndSystem->stopSE(handle, 0);
            }
            shooter->m_unk64 = 0;
            shooter->m_unk374.reset();
        }
    }
    if (m_unk24 == 0) {
        if (shooter->m_unk46 != 0) {
            g_sndSystem->playSE((SndID)0x1ECB, -1, 0, 0, -1);
        }
        m_unk24 = -1;
    } else if (m_unk24 > 0) {
        m_unk24--;
    }
    if (m_unk28 == 0) {
        if (shooter->m_unk46 != 0) {
            g_sndSystem->playSE((SndID)0x1ECA, -1, 0, 0, -1);
        }
        shooter->m_unk68 += m_unk2C;
        m_unk2C = 0;
        m_unk28 = -1;
    } else if (m_unk28 > 0) {
        m_unk28--;
    }
    if (shooter->m_unk41 != 0) {
        hkArray<csFigure*> figures;
        figures = shooter->m_figures;
        int figureNum = shooter->m_figures.getSize();
        hkArray<csMissile*> missiles;
        missiles = shooter->m_missiles;
        int missileNum = shooter->m_missiles.getSize();
        if (figureNum != 0) {
            int num = 0;
            for (int i = 0; i < figureNum; i++) {
                if (figures[i]->m_unk48 == 3) {
                    num++;
                }
            }
            if (num >= shooter->m_unk35C) {
                shooter->restartFigure();
            } else if (num == figureNum) {
                shooter->restartFigure();
            } else if (figures[0]->m_unk48 == 0 && (shooter->m_unk64 != 0 || shooter->m_unk370 >= 4) && shooter->m_unk35C == 1 && shooter->m_unk35D < 2) {
                bool hit = false;
                if (shooter->m_unk64 != 0 && shooter->m_unk378 < shooter->m_unk37C - 30) {
                    hit = true;
                } else if (missileNum != 0 && shooter->m_unk370 >= 4 && missiles[0]->m_unk5C != 0 && randi(100) < shooter->m_unk18E) {
                    hit = true;
                }
                if (hit) {
                    if (randi(100) < shooter->m_unk18C) {
                        shooter->m_unk35C = 2;
                    } else {
                        shooter->m_unk35C = 3;
                    }
                    for (int i = 0; i < figureNum; i++) {
                        shooter->m_unk33C[i] = 0;
                    }
                }
            }
        }
    }
    if (shooter->m_unk41 != 0) {
        hkArray<csEnemy*> enemies;
        enemies = shooter->m_enemies;
        int enemyNum = shooter->m_enemies.getSize();
        if (enemyNum != 0) {
            int num4 = 0;
            int num3 = 0;
            for (int i = 0; i < enemyNum; i++) {
                if (enemies[i]->m_state == 4) {
                    num4++;
                } else if (enemies[i]->m_state == 3) {
                    num3++;
                }
            }
            if (enemyNum == num4 + num3) {
                if (num3 == enemyNum) {
                    if (shooter->m_unk46 != 0) {
                        g_sndSystem->playSE((SndID)0x1EC6, -1, 0, 0, -1);
                    }
                    GXColor color = { 0x00, 0x80, 0xFF, 0x30 };
                    g_efScreen->requestFlash(20.0f, 8, 0x80, 1, color);
                    Vec3f rot(0.0f, 0.0f, 0.0f);
                    Vec3f scale(1.0f, 1.0f, 1.0f);
                    Vec3f pos = shooter->m_unk364;
                    const Vec3f* p = &pos;
                    fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_hentai_zenmetu, 0x131, p, &rot, &scale);
                    enemyGroupBonus();
                }
                shooter->restartEnemy();
            }
        }
    }
    if (shooter->m_unk41 != 0) {
        hkArray<csMissile*> missiles;
        missiles = shooter->m_missiles;
        int missileNum = shooter->m_missiles.getSize();
        if (missileNum != 0) {
            int num = 0;
            for (int i = 0; i < missileNum; i++) {
                if (missiles[i]->m_unk5C == 3) {
                    num++;
                }
            }
            if (num == missileNum) {
                shooter->restartMissile();
            }
        }
    }
    if (shooter->m_unk7C != 0) {
        shooter->m_unk7C--;
    }
    int coinNum = shooter->m_coins.getSize();
    hkArray<csCoin*> coins;
    coins = shooter->m_coins;
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(shooter->m_unk60, &pad);
    bool shoot = false;
    if (lbl_20_data_9A == 0) {
        shooter->m_unk58 = shooter->m_unk84;
        if ((pad.m_buttonsPressedThisFrame.bits >> 8) & 1) {
            shoot = true;
        }
    } else if ((pad.m_buttonsCurrentFrame2.bits >> 8) & 1) {
        if (shooter->m_unk7C == 0) {
            shooter->m_unk50++;
            if (shooter->m_unk50 > shooter->m_unk54) {
                shooter->m_unk50 = shooter->m_unk54;
            }
        }
    } else if (shooter->m_unk50 != 0) {
        float range;
        if (shooter->m_unk84 < lbl_20_data_9C) {
            range = 0.0f;
        } else {
            range = shooter->m_unk84 - lbl_20_data_9C;
        }
        shooter->m_unk58 = (float)shooter->m_unk50 * range / (float)shooter->m_unk54;
        shooter->m_unk58 += lbl_20_data_9C;
        shooter->m_unk50 = 0;
        shoot = true;
    }
    if (shoot) {
        if (shooter->m_unk68 == 0) {
            if (shooter->m_unk46 != 0) {
                g_sndSystem->playSE((SndID)0x1EBA, -1, 0, 0, -1);
            }
        } else if (shooter->m_unk7C == 0) {
            int i;
            for (i = 0; i < coinNum; i++) {
                if (coins[i]->m_unk3D >= 1 && coins[i]->m_unk3D < 3) {
                    break;
                }
            }
            if (i == coinNum) {
                for (i = 0; i < coinNum; i++) {
                    if (coins[i]->m_unk3D == 0) {
                        break;
                    }
                }
                if (i != coinNum) {
                    if (coins[i]->m_unk3C == 0) {
                        coins[i]->m_unk3C = 1;
                        shooter->m_unk68--;
                        shooter->m_unk184++;
                        lbl_805A0310->setCoinCount(-1, false);
                        if (shooter->m_unk184 >= shooter->m_unk183) {
                            shooter->m_unk184 -= shooter->m_unk183;
                            if (shooter->m_unk188 >= 2.5f) {
                                shooter->m_unk188 -= 1.0f;
                            } else {
                                shooter->m_unk188 = 1.5f;
                            }
                        }
                        if (shooter->m_unk64 != 0) {
                            shooter->m_unk7C = shooter->m_unk78;
                        } else {
                            shooter->m_unk7C = shooter->m_unk74;
                        }
                    }
                } else {
                    csCoin* coin = NULL;
                    if (shooter->m_coins.getSize() < 20) {
                        csCoin* newCoin = new (Heaps::MenuInstance) csCoin();
                        fn_20_D34C(newCoin);
                        shooter->m_coins.pushBack(newCoin);
                        coin = shooter->m_coins[shooter->m_coins.getSize() - 1];
                    }
                    if (coin != NULL) {
                        coin->m_unk3C = 1;
                        shooter->m_unk68--;
                        shooter->m_unk184++;
                        lbl_805A0310->setCoinCount(-1, false);
                        if (shooter->m_unk184 >= shooter->m_unk183) {
                            shooter->m_unk184 -= shooter->m_unk183;
                            if (shooter->m_unk188 >= 2.5f) {
                                shooter->m_unk188 -= 1.0f;
                            } else {
                                shooter->m_unk188 = 1.5f;
                            }
                        }
                        if (shooter->m_unk64 != 0) {
                            shooter->m_unk7C = shooter->m_unk78;
                        } else {
                            shooter->m_unk7C = shooter->m_unk74;
                        }
                    }
                }
            }
        }
    }
    float prevAim = shooter->m_unk38C;
    if (pad.m_controllerType == gfPadType::WIIMOTE) {
        if (pad.m_buttonsCurrentFrame2.bits & 1) {
            shooter->m_unk38C += 2.0f;
        }
        if ((pad.m_buttonsCurrentFrame2.bits >> 1) & 1) {
            shooter->m_unk38C -= 2.0f;
        }
        u32 left = pad.m_buttonsPressedThisFrame.bits & 1;
        bool pressed = left || ((pad.m_buttonsPressedThisFrame.bits >> 1) & 1);
    } else {
        char stick = pad.m_stickX;
        if (stick >= -16 && stick <= 16) {
            stick = 0;
        } else if (stick < 0) {
            stick += 16;
        } else {
            stick -= 16;
        }
        shooter->m_unk38C = (int)((float)(-stick * 100) / 130.0f);
    }
    if ((float)fabs(shooter->m_unk38C) > shooter->m_unk80) {
        if (shooter->m_unk38C < 0.0f) {
            shooter->m_unk38C = -shooter->m_unk80;
        } else {
            shooter->m_unk38C = shooter->m_unk80;
        }
    }
    if ((int)shooter->m_unk38C != (int)prevAim) {
        float absAim = (float)fabs(shooter->m_unk38C);
        if (shooter->m_unk80 == absAim) {
        if (shooter->m_unk46 != 0) {
            g_sndSystem->playSE((SndID)0x1EB6, -1, 0, 0, -1);
        }
        }
    }
    ResNode_SetScale(&shooter->m_unk2F0, 0.0f, shooter->m_unk38C, 0.0f);
    hkWorld* world = lbl_20_bss_8->m_module->m_world->m_hkWorld;
    hkSimdReal gravity = -98.0f * shooter->m_unk390.m_x;
    world->setGravity(hkVector4(0.0f, gravity, 0.0f, 0.0f));
    if (coinNum != 0) {
        coins[0]->m_unk2C = shooter->m_unk390.m_y;
        coins[0]->m_unk30 = shooter->m_unk390.m_z;
    }
    if (shooter->m_unkB0 != 0) {
        shooter->m_unkB0--;
    } else if (shooter->m_unkB4 != 0) {
        shooter->m_unkB4--;
        if (shooter->m_unkB4 == 0) {
            if (shooter->m_unk46 != 0) {
                g_sndSystem->playSE((SndID)0x1EBD, -1, 0, 0, -1);
            }
            if (shooter->m_unkA9 == 0) {
                for (int i = 0; i < 4; i++) {
                    Vec3f trans;
                    trans = shooter->m_unk2F4[i].ptr()->m_translation;
                    shooter->m_unk2F4[i].SetTranslate(trans.m_x, 0.0f, trans.m_z);
                    hkVector4 position = shooter->m_unk2DC[i]->getMotion()->m_motionState.m_transform.m_translation;
                    position.y = 0.0f;
                    shooter->m_unk2DC[i]->setPosition(position);
                }
            } else {
                Vec3f trans;
                trans = shooter->m_unk2F4[shooter->m_unkB8].ptr()->m_translation;
                shooter->m_unk2F4[shooter->m_unkB8].SetTranslate(trans.m_x, 0.0f, trans.m_z);
                hkVector4 position = shooter->m_unk2DC[shooter->m_unkB8]->getMotion()->m_motionState.m_transform.m_translation;
                position.y = 0.0f;
                shooter->m_unk2DC[shooter->m_unkB8]->setPosition(position);
            }
            shooter->m_unkB0 = shooter->m_unk94 + randi(shooter->m_unk98 - shooter->m_unk94);
        }
    } else {
        u32 lot;
        if (shooter->m_unk64 != 0) {
            lot = randi(300);
            hkArray<csEnemy*> enemies;
            enemies = shooter->m_enemies;
            if (shooter->m_enemies.getSize() != 0 && enemies[0]->m_kind == 4) {
                lot = shooter->m_unk9C;
            }
        } else {
            lot = randi(100);
        }
        if (lot < shooter->m_unk9C) {
            if (shooter->m_unk46 != 0) {
                g_sndSystem->playSE((SndID)0x1EBC, -1, 0, 0, -1);
            }
            if (shooter->m_unkA8 == 0) {
                shooter->m_unkA8 = 1;
            } else {
                shooter->m_unkA8 = randi(6) != 0 ? 1 : 0;
            }
            if (shooter->m_unkA8 == 0) {
                for (int i = 0; i < 4; i++) {
                    Vec3f trans;
                    trans = shooter->m_unk2F4[i].ptr()->m_translation;
                    shooter->m_unk2F4[i].SetTranslate(trans.m_x, -100.0f, trans.m_z);
                    hkVector4 position = shooter->m_unk2DC[i]->getMotion()->m_motionState.m_transform.m_translation;
                    position.y = -100.0f;
                    shooter->m_unk2DC[i]->setPosition(position);
                }
            } else {
                shooter->m_unkB8 = randi(4);
                Vec3f trans;
                trans = shooter->m_unk2F4[shooter->m_unkB8].ptr()->m_translation;
                shooter->m_unk2F4[shooter->m_unkB8].SetTranslate(trans.m_x, -100.0f, trans.m_z);
                hkVector4 position = shooter->m_unk2DC[shooter->m_unkB8]->getMotion()->m_motionState.m_transform.m_translation;
                position.y = -100.0f;
                shooter->m_unk2DC[shooter->m_unkB8]->setPosition(position);
            }
            shooter->m_unkB4 = shooter->m_unkA0 + randi(shooter->m_unkA4 - shooter->m_unkA0);
        } else {
            shooter->m_unkB0 = shooter->m_unk94 + randi(shooter->m_unk98 - shooter->m_unk94);
        }
    }
    char stickX = pad.m_subStickX;
    char stickY = pad.m_subStickY;
    char absX = stickX < 0 ? -stickX : stickX;
    if (absX < lbl_20_data_98) {
        stickX = 0;
    } else {
        stickX = absX;
        stickX -= lbl_20_data_98;
    }
    if (lbl_20_data_99 - lbl_20_data_98 < stickX) {
        stickX = lbl_20_data_99 - lbl_20_data_98;
    }
    if (pad.m_subStickX < 0) {
        stickX = -stickX;
    }
    char absY = stickY < 0 ? -stickY : stickY;
    if (absY < lbl_20_data_98) {
        stickY = 0;
    } else {
        stickY = absY;
        stickY -= lbl_20_data_98;
    }
    if (lbl_20_data_99 - lbl_20_data_98 < stickY) {
        stickY = lbl_20_data_99 - lbl_20_data_98;
    }
    if (pad.m_subStickY < 0) {
        stickY = -stickY;
    }
    gfCamera* camera = gfCameraManager::getManager()->getCamera(0);
    cmQuake* quake = shooter->m_unk194;
    Vec2f pos(quake->unk0 * quake->unk8, quake->unk4 * quake->unk8);
    camera->m_transformFlag.m_mask = 0xE1;
    float half = 0.5f;
    Vec3f target(pos.m_x * half, pos.m_y * half, -70.0f);
    camera->m_targetPos = target;
    camera->unkCC = 233.0f;
    camera->unkFA.m_mask |= 0x82;
    float rotX = 0.017453292f * (-53.0f - (float)(stickY * 40) / 130.0f);
    float rotY = 0.017453292f * ((float)(stickX * 70) / 130.0f);
    Vec2f rot(rotX, rotY);
    camera->m_rot.m_x = rot.m_x;
    camera->m_rot.m_y = rot.m_y;
    camera->m_rot.m_z = 0.0f;
    camera->unkFA.m_mask |= 0x40;
    camera->calc();
}

void csWorld::afterOperation() {
}

void csWorld::enemyGroupBonus() {
    csCoinshooter* shooter = lbl_20_bss_8;
    Vec3f pos = shooter->m_unk364;
    hkArray<csEnemy*> enemies;
    enemies = shooter->m_enemies;
    switch (enemies[0]->m_kind) {
        case 0:
            shooter->m_unk124 += shooter->m_unk140;
            break;
        case 1:
            shooter->m_unk124 += shooter->m_unk13C;
            break;
        case 2:
            shooter->m_unk124 += shooter->m_unk144;
            break;
        case 3:
            shooter->m_unk124 += shooter->m_unk148;
            break;
    }
    Vec3f firePos = pos;
    csPathArticle::checkBonusFire(&firePos, false);
    int lot = randi(shooter->m_unk17C + shooter->m_unk17D + shooter->m_unk17E + shooter->m_unk17F + shooter->m_unk180 + shooter->m_unk181);
    if (lot < shooter->m_unk17C) {
    } else if (lot < shooter->m_unk17C + shooter->m_unk17D) {
        if (shooter->m_unk46 != 0) {
            g_sndSystem->playSE((SndID)0x1EC8, -1, 0, 0, -1);
        }
        int pad = shooter->m_unk60;
        if (g_GameGlobal->getRumbleSetting(pad)) {
            g_gfPadSystem->startMotor(pad, 5);
        }
        m_unk24 = 30;
        IfCoinShooterLabel label;
        u16 sealId = fn_80051844(2);
        label.create(IfCoinShooterLabel::Type_5, 1, sealId);
        label.setPos(&pos);
        fn_80052AC0(sealId, 1);
    } else if (lot < shooter->m_unk17C + shooter->m_unk17D + shooter->m_unk17E) {
        int num = 10;
        if (shooter->m_unk68 + 10 > 9999) {
            num = 9999 - shooter->m_unk68;
        }
        if (num != 0) {
            if (shooter->m_unk46 != 0) {
                g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
            }
            m_unk2C = num;
            m_unk28 = 60;
            IfCoinShooterLabel label;
            label.create(IfCoinShooterLabel::Type_4, num, 0);
            label.setPos(&pos);
        }
    } else if (lot < shooter->m_unk17C + shooter->m_unk17D + shooter->m_unk17E + shooter->m_unk17F) {
        int num = 20;
        if (shooter->m_unk68 + 20 > 9999) {
            num = 9999 - shooter->m_unk68;
        }
        if (num != 0) {
            if (shooter->m_unk46 != 0) {
                g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
            }
            m_unk2C = num;
            m_unk28 = 60;
            IfCoinShooterLabel label;
            label.create(IfCoinShooterLabel::Type_4, num, 0);
            label.setPos(&pos);
        }
    } else if (lot < shooter->m_unk17C + shooter->m_unk17D + shooter->m_unk17E + shooter->m_unk17F + shooter->m_unk180) {
        int num = 50;
        if (shooter->m_unk68 + 50 > 9999) {
            num = 9999 - shooter->m_unk68;
        }
        if (num != 0) {
            if (shooter->m_unk46 != 0) {
                g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
            }
            m_unk2C = num;
            m_unk28 = 60;
            IfCoinShooterLabel label;
            label.create(IfCoinShooterLabel::Type_4, num, 0);
            label.setPos(&pos);
        }
    } else {
        shooter->m_unk188 = shooter->m_unk182;
    }
}

int csWorld::getEnemyKillCount() {
    csCoinshooter* shooter = lbl_20_bss_8;
    hkArray<csEnemy*> enemies;
    enemies = shooter->m_enemies;
    int enemyNum = shooter->m_enemies.getSize();
    int killNum = 0;
    if (enemyNum != 0) {
        for (int i = 0; i < enemyNum; i++) {
            if (enemies[i]->m_state != 4 && enemies[i]->m_state == 3) {
                killNum++;
            }
        }
    }
    return killNum;
}

void csWorld::debugDraw() {
}
