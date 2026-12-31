#define HK_ARRAY_ASSIGN_TEST_IN_PLACE
#define EF_SCREEN_REQUEST_FLASH_BY_VALUE
#include <types.h>
#include <cm/cm_quake.h>
#include <ec/ec_mgr.h>
#include <ef/ef_screen.h>
#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_camera.h>
#include <gf/gf_heap_manager.h>
#include <gm/gm_syssave_task.h>
#include <nw4r/g3d/g3d_resnode.h>
#include <gf/gf_pad_system.h>
#include <gm/gm_global.h>
#include <if/if_minigame_coin_shooter.h>
#include <mt/mt_prng.h>
#include <mt/mt_vector.h>
#include <snd/snd_bgm.h>
#include <snd/snd_system.h>
#include <havok/hkBase.h>
#include <havok/hkMemory.h>
#include <havok/hkWorld.h>
#include <havok/hkWorldCinfo.h>
#include <havok/hkEntity.h>
#include <havok/hkRigidBody.h>
#include <ph/ph_world.h>
#include <ph/ph_actor.h>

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
};

class csWorld;

class csModule {
public:
    virtual ~csModule();
    virtual void initLoadParam();
    virtual void removeWork();
    // The array holds (element, group) pairs in cs_module.cpp.
    hkArrayBase m_elements;
    csWorld* m_world;
};

// Fields shared with cs_coin.cpp and cs_figure.cpp.
class csCoin {
public:
    u8 m_unk00[0x2C];
    float m_unk2C;
    float m_unk30;
    u8 m_unk34[8];
    u8 m_unk3C;
    u8 m_unk3D;
    u8 m_unk3E[2];

    csCoin();
    void makeNewCoin();
};

class csFigure {
public:
    u8 m_unk00[0x48];
    s32 m_state;
};

class csMissile {
public:
    u8 m_unk00[0x5C];
    s32 m_state;
};

class csEnemy {
public:
    u8 m_unk00[0x44];
    s32 m_state; // 0x44
    u8 m_unk48[0x8];
    s32 m_kind;  // 0x50
};

// HYPOTHESIS: what the members are for follows from their use in this file and in cs_figure.cpp.
class csCoinshooter {
public:
    u8 m_unk00[0x40];
    u8 m_archiveReady;
    u8 m_unk41;
    u8 m_started;
    u8 m_quitting;
    u8 m_released;
    u8 m_hudReady;
    u8 m_isSoundReady;          // 0x46 the sound group is loaded
    u8 m_unk47;
    s32 m_hasSaved;
    u32 m_saveFrames;
    u32 m_charge;
    u32 m_maxCharge;
    float m_speed;
    u8 m_unk5C[4];
    s32 m_padNo;                // 0x60
    u8 m_bonusActive;
    u32 m_coinCount;            // 0x68
    u8 m_unk6C[8];
    u32 m_shotInterval;
    u32 m_bonusInterval;
    u8 m_shotDelay;
    float m_angleLimit;
    float m_maxSpeed;
    u8 m_unk88[12];
    s32 m_minWait;
    s32 m_maxWait;
    u32 m_unk9C;
    s32 m_minDuration;
    s32 m_maxDuration;
    u8 m_unkA8;
    u8 m_unkA9;
    u8 m_unkAA[6];
    u32 m_wait;
    u32 m_duration;
    u8 m_index;
    u8 m_unkB9[0x124 - 0xB9];
    s32 m_bonusPoint;           // 0x124
    u8 m_unk128[0x13C - 0x128];
    s32 m_groupBonusKind1;      // 0x13C the points for a group of enemies of each kind
    s32 m_groupBonusKind0;      // 0x140
    s32 m_groupBonusKind2;      // 0x144
    s32 m_groupBonusKind3;      // 0x148
    u8 m_unk14C[0x17C - 0x14C];
    u8 m_nothingRate;           // 0x17C the chances of the prizes for a group
    u8 m_sealRate;              // 0x17D
    u8 m_coin10Rate;            // 0x17E
    u8 m_coin20Rate;            // 0x17F
    u8 m_coin50Rate;            // 0x180
    u8 m_figureChanceRate;      // 0x181
    u8 m_figureChance;          // 0x182
    u8 m_chanceInterval;
    u8 m_shots;
    float m_newFigureChance;    // 0x188 percent (setNewFigure of csFigure reads it)
    u8 m_unk18C;
    u8 m_unk18D;
    u8 m_unk18E;
    u8 m_unk18F[5];
    cmQuake* m_quake;
    u8 m_unk198[0x2DC - 0x198];
    hkRigidBody* m_bodies[4];
    void* m_bgMdl;
    nw4r::g3d::ResNode m_cannon;
    nw4r::g3d::ResNode m_nodes[4];
    u8 m_unk304[12];
    gfArchive* m_archive;
    u8 m_unk314[0x33C - 0x314];
    u8 m_unk33C[3];
    u8 m_unk33F[0x35C - 0x33F];
    u8 m_numFigures;
    u8 m_unk35D;
    u8 m_unk35E[6];
    Vec3f m_lastEnemyPos;       // 0x364 where the last enemy of the group died
    u8 m_unk370;
    IfCoinShooterLabel m_label;
    u32 m_bonusFrames;
    u32 m_bonusDuration;
    u32 m_unk380;
    s32 m_bonusSound;
    u8 m_unk388[4];
    float m_angle;
    Vec3f m_unk390;
    u8 m_unk39C[0x4C0 - 0x39C];
    csModule* m_module;
    hkArray<csCoin*> m_coins;
    hkArray<csFigure*> m_figures;
    hkArray<csEnemy*> m_enemies; // 0x4DC
    hkArray<csMissile*> m_missiles;

    bool drawReleaseCheck();
    void restartFigure();
    void restartEnemy();
    void restartMissile();
};

class csPathArticle {
public:
    static void checkBonusFire(const Vec3f* pos, bool hit);
};

// gmLotSeal and gmAddSeal of the main module.
extern "C" u16 fn_80051844(int kind);
extern "C" void fn_80052AC0(u16 id, int num);

extern csCoinshooter* lbl_20_bss_8;

class csWorld : public csElement, public phWorld {
public:
    u32 m_unk10; // 0x10
    u32 m_unk14; // 0x14
    u8 m_unk18;  // 0x18
    u32 m_unk1C; // 0x1C
    u32 m_unk20; // 0x20
    s32 m_sealTimer; // 0x24 HYPOTHESIS: frames until the seal of the bonus is counted
    s32 m_coinTimer; // 0x28 HYPOTHESIS: frames until the coins of the bonus are counted
    u32 m_bonusCoins; // 0x2C

    virtual ~csWorld();
    void createPhysicsWorld(const hkWorldCinfo& cinfo);
    void addArticle(csArticle* article);
    virtual void beginOperation();
    virtual void afterOperation();
    void enemyGroupBonus();
    static int getEnemyKillCount();
    virtual void debugDraw();
};

csWorld::~csWorld() {
    m_hkWorld->removeReference();
    m_hkWorld = NULL;
}

struct csHkWorld : hkWorld {
    csHkWorld(const hkWorldCinfo& cinfo, unsigned int version = 0x00009C40);
};

void csWorld::createPhysicsWorld(const hkWorldCinfo& cinfo) {
    m_hkWorld = new csHkWorld(cinfo);
}

void csWorld::addArticle(csArticle* article) {
    for (int i = 0; i < article->m_count; i++) {
        m_hkWorld->addEntity(article->m_entries[i].m_shape->m_entity, 1);
    }
}

static_assert(offsetof(csCoinshooter, m_missiles) == 0x4E8, "csCoinshooter layout");
static_assert(sizeof(csCoin) == 0x40, "csCoin layout");

extern IfCoinShooter* lbl_805A0310;
extern "C" {
    u32 fn_80051440(u32 amount);
    u32 fn_8005F7FC(ecMgr* mgr, EfID effectId, u32 resourceId, const Vec3f* pos, const Vec3f* rot, const Vec3f* scale);
    // ResNode declares SetTranslate in this tree, but omits its rotation setter.
    void SetRotate__Q34nw4r3g3d7ResNodeFfff(nw4r::g3d::ResNode*, float, float, float);
}
u32 gmGetCoinNum();
u32 gmSubCoin(u32 amount);

static s8 sStickMin = 30;
static s8 sStickMax = 100;
static bool sChargeShot = true;
static float sMinSpeed = 2.5f;

static inline void fireCoin(csCoin* coin) {
    coin->m_unk3C = 1;
    csCoinshooter* shooter = lbl_20_bss_8;
    shooter->m_coinCount--;
    shooter->m_shots++;
    lbl_805A0310->setCoinCount(-1, false);
    if (shooter->m_shots >= shooter->m_chanceInterval) {
        shooter->m_shots -= shooter->m_chanceInterval;
        if (shooter->m_newFigureChance >= 2.5f) {
            shooter->m_newFigureChance -= 1.0f;
        } else {
            shooter->m_newFigureChance = 1.5f;
        }
    }
    if (shooter->m_bonusActive) {
        shooter->m_shotDelay = shooter->m_bonusInterval;
    } else {
        shooter->m_shotDelay = shooter->m_shotInterval;
    }
}

static inline csCoin* addCoin(csCoinshooter* shooter) {
    if (shooter->m_coins.getSize() < 20) {
        csCoin* coin = new (Heaps::MenuInstance) csCoin();
        coin->makeNewCoin();
        shooter->m_coins.pushBack(coin);
        return shooter->m_coins[shooter->m_coins.getSize() - 1];
    }
    return NULL;
}

static inline s8 absStick(s8 v) {
    return v < 0 ? -v : v;
}

static inline s8 cameraStick(char input, const char& stick) {
    s8 v = absStick(input);
    if (v < sStickMin) {
        v = 0;
    } else {
        v -= sStickMin;
    }
    if (sStickMax - sStickMin < v) {
        v = sStickMax - sStickMin;
    }
    if ((s8)stick < 0) {
        v = -v;
    }
    return v;
}

static inline void updateGravity(csCoinshooter* shooter) {
    hkWorld* world = lbl_20_bss_8->m_module->m_world->m_hkWorld;
    hkSimdReal gravityY = -98.0f * shooter->m_unk390.m_x;
    hkVector4 gravity;
    gravity.set(0.0f, gravityY, 0.0f, 0.0f);
    world->setGravity(gravity);
}

static inline Vec2f quakeOffset(cmQuake* quake) {
    return Vec2f(quake->unk0 * quake->unk8, quake->unk4 * quake->unk8);
}

// Plays a sound when the sounds are loaded; -1 if not.
// HYPOTHESIS: an inline function that returns the handle (the original keeps the second branch at its end).
static inline s32 playSound(csCoinshooter* shooter, int id) {
    if (shooter->m_isSoundReady) {
        return g_sndSystem->playSE((SndID)id, -1, 0, 0, -1);
    }
    return -1;
}

static inline float absf(float v) {
    return __fabs(v);
}

// HYPOTHESIS: inline getters of the pad status.
static inline u32 isLeft(const gfPadStatus& pad) {
    return pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT;
}

static inline u32 isRight(const gfPadStatus& pad) {
    return (pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) >> 1;
}

void csWorld::beginOperation() {
    csCoinshooter* shooter = lbl_20_bss_8;
    if (!shooter->m_archiveReady && shooter->m_archive->unk9 && shooter->m_archive->getReturnStatus() == 0) {
        shooter->m_archiveReady = true;
        shooter->m_module->initLoadParam();
    }
    if (!shooter->m_hudReady && lbl_805A0310->isLoadFinish()) {
        shooter->m_hudReady = true;
    }
    if (!shooter->m_isSoundReady && g_sndSystem->isFinishLoad1(113)) {
        shooter->m_isSoundReady = true;
    }
    if (!shooter->m_started) {
        if (shooter->m_archiveReady && shooter->m_hudReady && shooter->m_isSoundReady) {
            lbl_805A0310->start();
            g_sndSystem->playBGM(9997, 0, true);
            lbl_805A01D8->m_category = 45;
            g_gfApplication->unkD0.endKeepScreen();
            shooter->m_hasSaved = 0;
            shooter->m_saveFrames = 0;
            shooter->m_started = true;
        } else {
            return;
        }
    }

    if (!shooter->m_hasSaved) {
        if (++shooter->m_saveFrames >= 1800) {
            gmSysSaveTask::create(46);
            shooter->m_hasSaved = 1;
            shooter->m_saveFrames = 0;
        }
    } else if (++shooter->m_saveFrames >= 3600) {
        gmSysSaveTask::create(46);
        shooter->m_hasSaved = 1;
        shooter->m_saveFrames = 0;
    }
    if (shooter->m_hudReady && lbl_805A0310->isQuit()) {
        if (!shooter->m_quitting) {
            g_gfApplication->unkD0.startKeepScreen();
            if (m_coinTimer != -1) {
                shooter->m_coinCount += m_bonusCoins;
                m_bonusCoins = 0;
                m_coinTimer = -1;
            }
            g_sndSystem->stopBGM(60);
            g_sndSystem->resumeClear();
            shooter->m_module->removeWork();
            shooter->m_quitting = true;
        } else if (shooter->drawReleaseCheck()) {
            shooter->m_released = true;
        }
    }
    // The global balance is in tenths. Keep the remainder when synchronizing whole coins.
    int delta = shooter->m_coinCount * 10 - gmGetCoinNum() / 10 * 10;
    if (delta > 0) {
        fn_80051440(delta);
    } else if (delta < 0) {
        gmSubCoin(-delta);
    }
    if (shooter->m_quitting || shooter->m_released) {
        return;
    }

    if (shooter->m_bonusActive) {
        if (shooter->m_bonusFrames) {
            shooter->m_bonusFrames--;
        } else {
            s32 sound = shooter->m_bonusSound;
            if (shooter->m_isSoundReady) {
                g_sndSystem->stopSE(sound, 0);
            }
            shooter->m_bonusActive = false;
            shooter->m_label.reset();
        }
    }
    if (m_sealTimer == 0) {
        if (shooter->m_isSoundReady) {
            g_sndSystem->playSE((SndID)0x1ECB, -1, 0, 0, -1);
        }
        m_sealTimer = -1;
    } else if (m_sealTimer > 0) {
        m_sealTimer--;
    }
    if (m_coinTimer == 0) {
        if (shooter->m_isSoundReady) {
            g_sndSystem->playSE((SndID)0x1ECA, -1, 0, 0, -1);
        }
        shooter->m_coinCount += m_bonusCoins;
        m_bonusCoins = 0;
        m_coinTimer = -1;
    } else if (m_coinTimer > 0) {
        m_coinTimer--;
    }

    // The restart calls can change the lists. Iterate over copies of the current entries.
    if (shooter->m_unk41) {
        hkArray<csFigure*> figures;
        figures = shooter->m_figures;
        int num = shooter->m_figures.getSize();
        hkArray<csMissile*> missiles;
        missiles = shooter->m_missiles;
        int missileCount = shooter->m_missiles.getSize();
        if (num != 0) {
            int done = 0;
            for (int i = 0; i < num; i++) {
                if (figures[i]->m_state == 3) {
                    done++;
                }
            }
            if (done >= shooter->m_numFigures) {
                shooter->restartFigure();
            } else if (done == num) {
                shooter->restartFigure();
            } else if (figures[0]->m_state == 0 && (shooter->m_bonusActive || shooter->m_unk370 >= 4) &&
                       shooter->m_numFigures == 1 && shooter->m_unk35D < 2) {
                bool spawn = false;
                if (shooter->m_bonusActive && shooter->m_bonusFrames < shooter->m_bonusDuration - 30) {
                    spawn = true;
                } else if (missileCount != 0 && shooter->m_unk370 >= 4 && missiles[0]->m_state != 0 &&
                           randi(100) < shooter->m_unk18E) {
                    spawn = true;
                }
                if (spawn) {
                    if (randi(100) < shooter->m_unk18C) {
                        shooter->m_numFigures = 2;
                    } else {
                        shooter->m_numFigures = 3;
                    }
                    for (int i = 0; i < num; i++) {
                        shooter->m_unk33C[i] = 0;
                    }
                }
            }
        }
    }
    if (shooter->m_unk41) {
        hkArray<csEnemy*> enemies;
        enemies = shooter->m_enemies;
        int num = shooter->m_enemies.getSize();
        if (num != 0) {
            int gone = 0;
            int killed = 0;
            for (int i = 0; i < num; i++) {
                if (enemies[i]->m_state == 4) {
                    gone++;
                } else if (enemies[i]->m_state == 3) {
                    killed++;
                }
            }
            if (num == gone + killed) {
                if (killed == num) {
                    if (shooter->m_isSoundReady) {
                        g_sndSystem->playSE((SndID)0x1EC6, -1, 0, 0, -1);
                    }
                    GXColor color = {0, 128, 255, 48};
                    g_efScreen->requestFlash(20.0f, 8, 128, 1, color);
                    Vec3f rot(0.0f, 0.0f, 0.0f);
                    Vec3f scale(1.0f, 1.0f, 1.0f);
                    Vec3f pos = shooter->m_lastEnemyPos;
                    fn_8005F7FC(g_ecMgr, ef_ptc_coinshooter_hentai_zenmetu, 0x131, &pos, &rot, &scale);
                    enemyGroupBonus();
                }
                shooter->restartEnemy();
            }
        }
    }
    if (shooter->m_unk41) {
        hkArray<csMissile*> missiles;
        missiles = shooter->m_missiles;
        int num = shooter->m_missiles.getSize();
        if (num != 0) {
            int done = 0;
            for (int i = 0; i < num; i++) {
                if (missiles[i]->m_state == 3) {
                    done++;
                }
            }
            if (done == num) {
                shooter->restartMissile();
            }
        }
    }

    if (shooter->m_shotDelay != 0) {
        shooter->m_shotDelay--;
    }
    int numCoins = shooter->m_coins.getSize();
    hkArray<csCoin*> coins;
    coins = shooter->m_coins;
    gfPadStatus pad;
    g_gfPadSystem->getSysPadStatus(shooter->m_padNo, &pad);
    bool fire = false;
    // BYTES: extract individual button bits from the full word. The named fields use halfword loads.
    if (!sChargeShot) {
        shooter->m_speed = shooter->m_maxSpeed;
        if ((pad.m_buttonsPressedThisFrame.bits & GF_PAD_BUTTON_BIT_A) >> 8) {
            fire = true;
        }
    } else if ((pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_A) >> 8) {
        if (!shooter->m_shotDelay) {
            if (++shooter->m_charge > shooter->m_maxCharge) {
                shooter->m_charge = shooter->m_maxCharge;
            }
        }
    } else if (shooter->m_charge != 0) {
        float range = shooter->m_maxSpeed < sMinSpeed ? 0.0f : shooter->m_maxSpeed - sMinSpeed;
        shooter->m_speed = shooter->m_charge * range / shooter->m_maxCharge;
        shooter->m_speed += sMinSpeed;
        shooter->m_charge = 0;
        fire = true;
    }
    if (fire) {
        if (shooter->m_coinCount == 0) {
            playSound(shooter, 0x1EBA);
        } else if (shooter->m_shotDelay == 0) {
            int i;
            for (i = 0; i < numCoins; i++) {
                if (coins[i]->m_unk3D >= 1 && coins[i]->m_unk3D < 3) {
                    break;
                }
            }
            if (i == numCoins) {
                for (i = 0; i < numCoins; i++) {
                    if (coins[i]->m_unk3D == 0) {
                        break;
                    }
                }
                if (i != numCoins) {
                    if (!coins[i]->m_unk3C) {
                        fireCoin(coins[i]);
                    }
                } else {
                    csCoin* coin = addCoin(shooter);
                    if (coin) {
                        fireCoin(coin);
                    }
                }
            }
        }
    }

    // The Wii Remote uses digital aim. Other controllers have a 16-unit dead zone.
    float oldAngle = shooter->m_angle;
    if (pad.m_controllerType == gfPadType::WIIMOTE) {
        if (pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
            shooter->m_angle += 2.0f;
        }
        if ((pad.m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_DPAD_RIGHT) >> 1) {
            shooter->m_angle -= 2.0f;
        }
        // MATCH-ONLY: preserve the two press checks whose result is discarded in the original.
        (void)(isLeft(pad) || isRight(pad));
    } else {
        char x = pad.m_stickX;
        if ((s8)x >= -16 && (s8)x <= 16) {
            x = 0;
        } else if ((s8)x < 0) {
            x += 16;
        } else {
            x -= 16;
        }
        shooter->m_angle = (int)(-(s8)x * 100 / 130.0f);
    }
    if ((float)__fabs(shooter->m_angle) > shooter->m_angleLimit) {
        if (shooter->m_angle < 0.0f) {
            shooter->m_angle = -shooter->m_angleLimit;
        } else {
            shooter->m_angle = shooter->m_angleLimit;
        }
    }
    if ((int)shooter->m_angle != (int)oldAngle && absf(shooter->m_angle) == shooter->m_angleLimit &&
        shooter->m_isSoundReady) {
        g_sndSystem->playSE((SndID)0x1EB6, -1, 0, 0, -1);
    }
    SetRotate__Q34nw4r3g3d7ResNodeFfff(&shooter->m_cannon, 0.0f, shooter->m_angle, 0.0f);
    updateGravity(shooter);
    if (numCoins != 0) {
        coins[0]->m_unk2C = shooter->m_unk390.m_y;
        coins[0]->m_unk30 = shooter->m_unk390.m_z;
    }

    // Move each obstacle and its collision body together.
    if (shooter->m_wait != 0) {
        shooter->m_wait--;
    } else if (shooter->m_duration != 0) {
        if (--shooter->m_duration == 0) {
            if (shooter->m_isSoundReady) {
                g_sndSystem->playSE((SndID)0x1EBD, -1, 0, 0, -1);
            }
            if (!shooter->m_unkA9) {
                for (int i = 0; i < 4; i++) {
                    const Vec3f& translate = shooter->m_nodes[i].ptr()->m_translation;
                    Vec3f pos;
                    pos = translate;
                    shooter->m_nodes[i].SetTranslate(pos.m_x, 0.0f, pos.m_z);
                    hkVector4 bodyPos = shooter->m_bodies[i]->getMotion()->m_motionState.m_transform.m_translation;
                    bodyPos.y = 0.0f;
                    shooter->m_bodies[i]->setPosition(bodyPos);
                }
            } else {
                const Vec3f& translate = shooter->m_nodes[shooter->m_index].ptr()->m_translation;
                Vec3f pos;
                pos = translate;
                shooter->m_nodes[shooter->m_index].SetTranslate(pos.m_x, 0.0f, pos.m_z);
                hkVector4 bodyPos = shooter->m_bodies[shooter->m_index]->getMotion()->m_motionState.m_transform.m_translation;
                bodyPos.y = 0.0f;
                shooter->m_bodies[shooter->m_index]->setPosition(bodyPos);
            }
            shooter->m_wait = randi(shooter->m_maxWait - shooter->m_minWait) + shooter->m_minWait;
        }
    } else {
        u32 draw;
        if (shooter->m_bonusActive) {
            draw = randi(300);
            hkArray<csEnemy*> enemies;
            enemies = shooter->m_enemies;
            if (shooter->m_enemies.getSize() != 0 && enemies[0]->m_kind == 4) {
                draw = shooter->m_unk9C;
            }
        } else {
            draw = randi(100);
        }
        if (draw < shooter->m_unk9C) {
            if (shooter->m_isSoundReady) {
                g_sndSystem->playSE((SndID)0x1EBC, -1, 0, 0, -1);
            }
            if (!shooter->m_unkA8) {
                shooter->m_unkA8 = true;
            } else {
                shooter->m_unkA8 = randi(6) != 0 ? 1 : 0;
            }
            if (!shooter->m_unkA8) {
                for (int i = 0; i < 4; i++) {
                    const Vec3f& translate = shooter->m_nodes[i].ptr()->m_translation;
                    Vec3f pos;
                    pos = translate;
                    shooter->m_nodes[i].SetTranslate(pos.m_x, -100.0f, pos.m_z);
                    hkVector4 bodyPos = shooter->m_bodies[i]->getMotion()->m_motionState.m_transform.m_translation;
                    bodyPos.y = -100.0f;
                    shooter->m_bodies[i]->setPosition(bodyPos);
                }
            } else {
                shooter->m_index = randi(4);
                const Vec3f& translate = shooter->m_nodes[shooter->m_index].ptr()->m_translation;
                Vec3f pos;
                pos = translate;
                shooter->m_nodes[shooter->m_index].SetTranslate(pos.m_x, -100.0f, pos.m_z);
                hkVector4 bodyPos = shooter->m_bodies[shooter->m_index]->getMotion()->m_motionState.m_transform.m_translation;
                bodyPos.y = -100.0f;
                shooter->m_bodies[shooter->m_index]->setPosition(bodyPos);
            }
            shooter->m_duration = randi(shooter->m_maxDuration - shooter->m_minDuration) + shooter->m_minDuration;
        } else {
            shooter->m_wait = randi(shooter->m_maxWait - shooter->m_minWait) + shooter->m_minWait;
        }
    }

    char inputX = pad.m_subStickX;
    char inputY = pad.m_subStickY;
    s8 sx = cameraStick(inputX, pad.m_subStickX);
    s8 sy = cameraStick(inputY, pad.m_subStickY);
    gfCamera* camera = &gfCameraManager::getManager()->m_cameras[0];
    Vec2f shake = quakeOffset(shooter->m_quake);
    float scale = 0.5f;
    Vec3f target(shake.m_x * scale, shake.m_y * scale, -70.0f);
    camera->m_transformFlag.m_mask = 0xE1;
    camera->m_targetPos.set(target.m_x, target.m_y, target.m_z);
    camera->unkCC = 233.0f;
    camera->unkFA.m_mask |= 0x82;
    Vec2f rotation(0.017453292f * (-53.0f - sy * 40 / 130.0f), 0.017453292f * (sx * 70 / 130.0f));
    camera->m_rot.m_x = rotation.m_x;
    camera->m_rot.m_y = rotation.m_y;
    camera->m_roll = 0.0f;
    camera->unkFA.m_mask |= 0x40;
    camera->calc();
}

void csWorld::afterOperation() {
}

// The whole group of enemies is gone: adds its bonus points and draws a prize (nothing, a seal, coins or a better chance
// of a new trophy).
void csWorld::enemyGroupBonus() {
    csCoinshooter* shooter = lbl_20_bss_8;
    Vec3f pos = shooter->m_lastEnemyPos;
    hkArray<csEnemy*> enemies;
    enemies = shooter->m_enemies;
    switch (enemies[0]->m_kind) {
        case 0:
            shooter->m_bonusPoint += shooter->m_groupBonusKind0;
            break;
        case 1:
            shooter->m_bonusPoint += shooter->m_groupBonusKind1;
            break;
        case 2:
            shooter->m_bonusPoint += shooter->m_groupBonusKind2;
            break;
        case 3:
            shooter->m_bonusPoint += shooter->m_groupBonusKind3;
            break;
    }
    csPathArticle::checkBonusFire(&Vec3f(pos), false);
    int r = randi(shooter->m_nothingRate + shooter->m_sealRate + shooter->m_coin10Rate + shooter->m_coin20Rate
        + shooter->m_coin50Rate + shooter->m_figureChanceRate);
    if (r >= shooter->m_nothingRate) {
        if (r < shooter->m_nothingRate + shooter->m_sealRate) {
            if (shooter->m_isSoundReady != 0) {
                g_sndSystem->playSE((SndID)0x1EC8, -1, 0, 0, -1);
            }
            int pad = shooter->m_padNo;
            if (g_GameGlobal->getRumbleSetting(pad)) {
                g_gfPadSystem->startMotor(pad, 5);
            }
            m_sealTimer = 30;
            IfCoinShooterLabel label;
            u32 seal = fn_80051844(2);
            label.create(IfCoinShooterLabel::Type_5, 1, seal);
            label.setPos(&pos);
            fn_80052AC0(seal, 1);
        } else if (r < shooter->m_nothingRate + shooter->m_sealRate + shooter->m_coin10Rate) {
            int coins = 10;
            if (shooter->m_coinCount + 10 > 9999) {
                coins = 9999 - shooter->m_coinCount;
            }
            if (coins != 0) {
                if (shooter->m_isSoundReady != 0) {
                    g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
                }
                m_bonusCoins = coins;
                m_coinTimer = 60;
                IfCoinShooterLabel label;
                label.create(IfCoinShooterLabel::Type_4, coins, 0);
                label.setPos(&pos);
            }
        } else if (r < shooter->m_nothingRate + shooter->m_sealRate + shooter->m_coin10Rate + shooter->m_coin20Rate) {
            int coins = 20;
            if (shooter->m_coinCount + 20 > 9999) {
                coins = 9999 - shooter->m_coinCount;
            }
            if (coins != 0) {
                if (shooter->m_isSoundReady != 0) {
                    g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
                }
                m_bonusCoins = coins;
                m_coinTimer = 60;
                IfCoinShooterLabel label;
                label.create(IfCoinShooterLabel::Type_4, coins, 0);
                label.setPos(&pos);
            }
        } else if (r < shooter->m_nothingRate + shooter->m_sealRate + shooter->m_coin10Rate + shooter->m_coin20Rate
                + shooter->m_coin50Rate) {
            int coins = 50;
            if (shooter->m_coinCount + 50 > 9999) {
                coins = 9999 - shooter->m_coinCount;
            }
            if (coins != 0) {
                if (shooter->m_isSoundReady != 0) {
                    g_sndSystem->playSE((SndID)0x1ECC, -1, 0, 0, -1);
                }
                m_bonusCoins = coins;
                m_coinTimer = 60;
                IfCoinShooterLabel label;
                label.create(IfCoinShooterLabel::Type_4, coins, 0);
                label.setPos(&pos);
            }
        } else {
            shooter->m_newFigureChance = shooter->m_figureChance;
        }
    }
}

// How many enemies of the group are dying (state 3) now.
int csWorld::getEnemyKillCount() {
    csCoinshooter* shooter = lbl_20_bss_8;
    hkArray<csEnemy*> enemies;
    enemies = shooter->m_enemies;
    int num = shooter->m_enemies.getSize();
    int count = 0;
    if (num != 0) {
        for (int i = 0; i < num; i++) {
            if (enemies[i]->m_state != 4 && enemies[i]->m_state == 3) {
                count++;
            }
        }
    }
    return count;
}

void csWorld::debugDraw() {
}
