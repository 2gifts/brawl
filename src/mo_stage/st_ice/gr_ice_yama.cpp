#define IP_NULL_INPUT_CONT_NO // the REL emits Input::getContNo inline (and with it the vtable of Input: .data was 0x20 short without it)
#define SO_ARRAY_FIXED_PURE_IS_NULL // BYTES: the original soArrayFixed leaves isNull pure (its vtable slot is 0 in the array vtables)
#define SO_DAMAGE_STAGE_CTOR_OUT_OF_LINE
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates
#define GR_UNIT_CLASS_FIRST // BYTES: the stage class is defined before the so/yk classes (their weak vtables and RTTI come first in .data)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_ARRAY_NULL_IN_CLASS // BYTES: the null array's members come out before the vectors' (see so_array.h)
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays (see so_collision_attack_module_impl.h)
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances (see so_event_presenter.h)
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all

// BYTES: the original declares these two array templates first: the template sweep then emits the array base
// destructors (referenced only by their vtables) with the other destructors, template by template.
template <class T> class soArrayFixed;
template <class T> class soArrayContractible;

#include <types.h>
#include <st_ice/gr_ice.h>
#include <so/so_array.h>

// BYTES: never called (no code). The original instantiates these array classes first, in this order: their RTTI follow
// the vector instances in .data in reverse order, and the isEmpty copies of the fixed arrays come out in the same order
// (template instantiation order, as so_motion_module_impl's instantiateMotionChangeParams).
class soCollisionGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class clTarget;
inline s32 instantiateGroupArray(soArray<soCollisionGroup>* array) { return array->size(); }
inline s32 instantiatePartArray(soArray<soCollisionAttackPart>* array) { return array->size(); }
inline s32 instantiateAbsoluteArray(soArrayNull<soCollisionAttackAbsolute>* array) { return static_cast<soArray<soCollisionAttackAbsolute>*>(array)->size(); }
inline s32 instantiateTargetArray(soArray<clTarget>* array) { return array->size(); }

// BYTES: the so classes in the original's definition order (their RTTI and vtables are placed in reverse order)
#include <so/event/so_event_system.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <ip/input.h>
#include <ip/ip_null.h>
#include <so/link/so_link_event_presenter.h>
#include <so/stageobject.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/so_module_accesser.h>
#include <yk/yakumono.h>

#include <cm/cm_quake.h>
#include <ec/ec_mgr.h>
#include <gf/gf_model.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_triangular.h>
#include <snd/snd_system.h>
#include <so/so_world.h>
#include <types.h>
#include <yk/yk_no_hit_normal.h>

#include <st_ice/gr_ice.h>
#include <st_ice/st_ice.h> // BYTES: after the yk headers (GR_UNIT_CLASS_FIRST: gr_ice.h no longer includes it)

grIceYama* grIceYama::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grIceYama* ground = new (Heaps::StageInstance) grIceYama(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grIceYama::grIceYama(const char* taskName) : grIce(taskName), m_snd() {
    m_unk158 = 0;
    m_mtxGimmickWork = NULL;
    m_posBearWork = NULL;
    m_stateWork = NULL;
    m_stateBearWork = NULL;
    m_prevStage = 0xE;
    m_unk16D = 0;
    m_speed = 0.0f;
    m_limit = 0.0f;
    m_offsetX = 0.0f;
    m_offsetY = 0.0f;
    m_offsetZ = 0.0f;
    m_nodeKaiten = 0;
    m_nodeKoware = 0;
    m_nodeTSide[0] = 0;
    m_nodeTSide[1] = 0;
    m_nodeTSide[2] = 0;
    m_nodeTurara = 0;
    m_nodeBear[0] = 0;
    m_nodeBear[1] = 0;
    m_nodeBear[2] = 0;
    m_nodeBear[3] = 0;
    m_nodeBear[4] = 0;
    m_joint = NULL;
    m_hasHit = 0;
    m_attackSet = 0;
    m_attackWork = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 0x10;
    m_seHandleA = -1;
    m_seHandleB = -1;
    m_seState = 0xE;
    m_seTimer = 0.0f;
}

grIceYama::~grIceYama() {
    if (m_attackWork != NULL) {
        delete m_attackWork;
    }
    m_attackWork = NULL;
}

void grIceYama::processAnim() {
    Ground::processAnim();
    // BYTES: zero code. The original keeps a stack frame and a saved `this` around the call (a plain body is a tail
    // branch): a test whose arms are both empty is dropped after register allocation (dead code kept for its register
    // footprint, as hkBvTreeStreamAgent's dead tolerance copy).
    if (m_isUpdate) {
        return;
    }
}

void grIceYama::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateJoint(deltaFrame);
        updateYakumono(deltaFrame);
        updateState(deltaFrame);
        updateSE(deltaFrame);
        updateCallBack(deltaFrame);
        updateG3dProcCalcWorld();
        m_hasUpdatedG3dCalcWorld = false;
        if (m_mtxGimmickWork != NULL) {
            getNodeMatrix(&m_mtxGimmickWork[6], 0, m_nodeKaiten);
            getNodeMatrix(&m_mtxGimmickWork[7], 0, m_nodeKoware);
            getNodeMatrix(&m_mtxGimmickWork[8], 0, m_nodeTSide[0]);
            getNodeMatrix(&m_mtxGimmickWork[9], 0, m_nodeTSide[1]);
            getNodeMatrix(&m_mtxGimmickWork[10], 0, m_nodeTSide[2]);
            getNodeMatrix(&m_mtxGimmickWork[11], 0, m_nodeTurara);
        }
        if (m_posBearWork != NULL) {
            getNodePosition(&m_posBearWork[0], 0, m_nodeBear[0]);
            getNodePosition(&m_posBearWork[1], 0, m_nodeBear[1]);
            getNodePosition(&m_posBearWork[2], 0, m_nodeBear[2]);
            getNodePosition(&m_posBearWork[3], 0, m_nodeBear[3]);
            getNodePosition(&m_posBearWork[4], 0, m_nodeBear[4]);
        }
    }
}

// The joint of the collision that belongs to the top of the mountain is found once (the avalanche changes its material).
void grIceYama::updateJoint(float deltaFrame) {
    grCollision* collision;
    if (m_joint == NULL && (collision = m_collision) != NULL) {
        u32 node;
        if (getNodeIndex(&node, 0, "M_top_out1")) {
            u32 i;
            u16 count = collision->m_jointLen;
            for (i = 0; i != count; i++) {
                grCollisionJoint* joint = collision->getJoint(i);

                if (joint == NULL) {
                    return;
                }
                if (joint->m_ground == this && joint->_0x4E == 0 && node == joint->m_nodeIndex) {
                    m_joint = joint;
                    return;
                }
            }
        }
    }
}

// The hit object is made the first time this is called.
void grIceYama::updateYakumono(float deltaFrame) {
    if (m_hasHit != 1) {
        setHit();
        if (m_yakumono != NULL) {
            m_hasHit = 1;
        }
    }
}

// The steps of the mountain follow the part of the scene (the state of the stage): 1 - the mountain goes up with the
// shaking and the avalanche sounds, 2 - the avalanche with an attack (the snow crashes down), 3 - the bears' ledge moves
// like a seesaw, 4 - the mountain slows down.
void grIceYama::updateState(float deltaFrame) {
    stIceData* data = static_cast<stIceData*>(getStageData());
    if (data != NULL) {
        m_timer -= deltaFrame;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
        if (*m_stateWork != m_prevStage) {
            m_state = 0;
        }
        switch (*m_stateWork) {
        case 1:
            switch (m_state) {
            case 0:
                disableAttack(0);
                m_attackSet = 0;
                setGravity(1.0f, 1.0f);
                m_state = 3;
                break;
            case 3:
                if (getMotionFrame(0) >= 1620.0f) {
                    m_snd.playSE(static_cast<SndID>(0x1C7C), 0, 0, -1);
                    Vec3f quake(0.0f, 0.0f, 0.0f);
                    cmReqQuake(cmQuake::Amplitude_M, &quake);
                    m_state = 1;
                }
                break;
            }
            break;
        case 2:
            switch (m_state) {
            case 0: {
                u32 effect = g_ecMgr->setEffect(static_cast<EfID>(0x480001));
                g_ecMgr->setParent(effect, m_sceneModels[0], "A_M_top", 0);
                cmRemoveQuake(1);
                Vec3f quake(0.0f, 0.0f, 0.0f);
                cmReqQuake(cmQuake::Amplitude_S, &quake);
                m_snd.playSE(static_cast<SndID>(0x1C7D), 0, 0, -1);
                setAttack();
                m_seState = 2;
                m_seTimer = 625.0f;
                m_state = 2;
                break;
            }
            case 1:
                break;
            case 2:
                if (getMotionFrame(0) >= 1840.0f) {
                    m_seHandleA = m_snd.playSE(static_cast<SndID>(0x1C7E), 0, 0, -1);
                    Vec3f quake(0.0f, 0.0f, 0.0f);
                    cmReqQuake(cmQuake::Amplitude_M, &quake);
                    setGravity(0.5f, 0.5f);
                    m_state = 1;
                }
                break;
            }
            break;
        case 3:
            switch (m_state) {
            case 0:
                if (m_seHandleA != -1) {
                    m_snd.stopSE(m_seHandleA, 30);
                    m_seHandleA = -1;
                }
                m_snd.playSE(static_cast<SndID>(0x1C7F), 0, 0, -1);
                m_seHandleB = m_snd.playSE(static_cast<SndID>(0x1C84), 0, 0, -1);
                cmRemoveQuake(1);
                {
                    Vec3f quake(0.0f, 0.0f, 0.0f);
                    cmReqQuake(cmQuake::Amplitude_XL, &quake);
                }
                setGravity(1.0f, 1.0f);
                disableAttack(0);
                m_attackSet = 0;
                m_limit = 0.0f;
                m_speed = 0.0f;
                m_offsetX = 0.0f;
                m_offsetY = 0.0f;
                m_offsetZ = 0.0f;
                m_state = 1;
                break;
            case 1:
                if (*m_stateBearWork == 6) {
                    m_limit = data->unk9C;
                    m_snd.playSE(static_cast<SndID>(0x1C88), 0, 0, -1);
                    m_state = 16;
                }
                if (*m_stateBearWork == 7) {
                    m_limit = data->unkA0;
                    m_snd.playSE(static_cast<SndID>(0x1C88), 0, 0, -1);
                    m_state = 16;
                }
                break;
            case 16:
                m_speed += data->unkA4 * deltaFrame;
                if (m_speed > data->unkA8) {
                    m_speed = data->unkA8;
                }
                m_offsetY -= m_speed;
                if (nw4r::ut::Abs(m_offsetY) > m_limit) {
                    setCollisionAttr(10);
                    float random = randf();
                    float range = data->unkB0 - data->unkAC;
                    m_timer = data->unkAC + range * random;
                    m_state = 17;
                }
                break;
            case 17:
                if (0.0f == m_timer || *m_stateWork == 4) {
                    m_state = 18;
                }
                break;
            case 18:
                m_offsetY += data->unkB4 * deltaFrame;
                if (m_offsetY >= 0.0f) {
                    m_limit = 0.0f;
                    m_speed = 0.0f;
                    m_offsetX = 0.0f;
                    m_offsetY = 0.0f;
                    m_offsetZ = 0.0f;
                    if (*m_stateBearWork != 0) {
                        *m_stateBearWork = 5;
                    }
                    setCollisionAttr(14);
                    m_state = 1;
                }
                break;
            }
            break;
        case 4:
            switch (m_state) {
            case 0:
                disableAttack(0);
                m_attackSet = 0;
                if (m_seHandleB != -1) {
                    m_snd.stopSE(m_seHandleB, 30);
                    m_seHandleB = -1;
                }
                m_snd.playSE(static_cast<SndID>(0x1C8D), 0, 0, -1);
                {
                    Vec3f quake(0.0f, 0.0f, 0.0f);
                    cmReqQuake(cmQuake::Amplitude_L, &quake);
                }
                setGravity(1.25f, 1.25f);
                setCollisionAttr(14);
                m_seState = 4;
                m_seTimer = 400.0f;
                m_state = 1;
                // fall through
            case 1:
                m_offsetY += data->unkB4 * deltaFrame;
                if (m_offsetY >= 0.0f) {
                    m_limit = 0.0f;
                    m_speed = 0.0f;
                    m_offsetX = 0.0f;
                    m_offsetY = 0.0f;
                    m_offsetZ = 0.0f;
                    m_state = 4;
                }
                break;
            }
            break;
        }
        m_prevStage = *m_stateWork;
    }
}

// The volume of the sound effects (not of the music) goes down as the avalanche comes and back up after it.
// HYPOTHESIS: the same fsel based clamp helper the glide statuses use.
static inline float iceClamp(float value, float lo, float hi) {
    value = nw4r::math::FSelect(value - lo, value, lo);
    value = nw4r::math::FSelect(value - hi, hi, value);
    return value;
}

// HYPOTHESIS: the sound block of the stage parameters (starts at the bool pair before m_effectVol).
static inline u8* iceSoundParam(stParam* param) {
    return reinterpret_cast<u8*>(param) + 0xE4;
}

void grIceYama::updateSE(float deltaFrame) {
    stIceData* data = static_cast<stIceData*>(getStageData());
    if (data != NULL) {
        float timer = m_seTimer - deltaFrame;
        m_seTimer = timer;
        if (timer < 0.0f) {
            m_seTimer = 0.0f;
        }
        int state = m_seState;
        switch (state) {
        case 2:
            if (g_Stage->m_stageParam != NULL) {
                u8* sound = iceSoundParam(g_Stage->m_stageParam);
                if (sound == NULL) {
                    break;
                }
                float rate = 1.0f - m_seTimer / 625.0f;
                float clamped = iceClamp(rate, 0.0f, 1.0f);
                if (clamped == 1.0f) {
                    m_seState = 0xE;
                }
                float sine = nw4r::math::SinFIdx(nw4r::math::U16ToF32(static_cast<u16>(static_cast<int>(clamped * 16384.0f))) * (1.0f / 256.0f));
                float inverse = 1.0f - sine;
                g_sndSystem->setEffectVol(0, 1, 0.01f * sound[2] * inverse);
            }
            break;
        case 4:
            if (g_Stage->m_stageParam != NULL) {
                u8* sound = iceSoundParam(g_Stage->m_stageParam);
                if (sound == NULL) {
                    break;
                }
                float rate = 1.0f - m_seTimer / 400.0f;
                float clamped = iceClamp(rate, 0.0f, 1.0f);
                if (clamped == 1.0f) {
                    m_seState = 0xE;
                }
                float sine = nw4r::math::SinFIdx(nw4r::math::U16ToF32(static_cast<u16>(static_cast<int>(clamped * 16384.0f))) * (1.0f / 256.0f));
                g_sndSystem->setEffectVol(0, 1, sound[2] * 0.01f * sine);
            }
            break;
        }
    }
}

void grIceYama::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_offsetPos.m_x = m_offsetX;
            data->m_offsetPos.m_y = m_offsetY;
            data->m_offsetPos.m_z = m_offsetZ;
            Vec3f pos;
            pos.m_x = 0.0f;
            pos.m_y = 0.0f;
            pos.m_z = 0.0f;
            m_snd.setPos(&pos);
        }
    }
}

bool grIceYama::setNode() {
    bool result = grGimmick::setNode();
    getNodeIndex(&m_nodeKaiten, 0, "P_Kaitenyuka");
    getNodeIndex(&m_nodeKoware, 0, "P_kowareyuka");
    getNodeIndex(&m_nodeTSide[0], 0, "P_TSide1");
    getNodeIndex(&m_nodeTSide[1], 0, "P_TSide2");
    getNodeIndex(&m_nodeTSide[2], 0, "P_TSide3");
    getNodeIndex(&m_nodeTurara, 0, "P_Turara");
    getNodeIndex(&m_nodeBear[0], 0, "P_WhiteBare1");
    getNodeIndex(&m_nodeBear[1], 0, "P_WhiteBare2");
    getNodeIndex(&m_nodeBear[2], 0, "P_WhiteBare3");
    getNodeIndex(&m_nodeBear[3], 0, "P_WhiteBare4");
    getNodeIndex(&m_nodeBear[4], 0, "P_WhiteBare5");
    return result;
}

// The hit object of the mountain: two attack parts and nothing else (the attack is the avalanche).
void grIceYama::setHit() {
    m_attackWork = new (Heaps::StageInstance) ykData;
    m_attackWork->m_dataGroupNum = 0;
    m_attackWork->m_dataGroups = NULL;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_attackWork;

    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 2, 0, soCollisionAttackModuleImpl, 1, false, true> Config;
    ykNoHitNormal<Config>* yakumono = new (Heaps::StageInstance) ykNoHitNormal<Config>(&info);
    setYakumono(yakumono);
    if (false) {
        // BYTES: zero code; the absolute attack part destructor is first used here (weak copy order)
        soCollisionAttackAbsolute absolute;
    }
}

// The avalanche (power 18, it throws the fighter away from the mountain).
void grIceYama::setAttack() {
    if (m_attackSet != 1) {
        soCollisionAttackData attack(1.0f);
        u32 node = getNodeIndex(0, "P_TSide2");
        Vec3f offset;
        offset.m_x = 0.0f;
        offset.m_y = 0.0f;
        offset.m_z = 0.0f;
        setAttackGimmickDetails(&attack, 18, &offset, 5.0f, 361,
            100, 70, 70, 1.0f, 1.0f, 1.0f, node,
            0x3FF, 7, false, 15,
            soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Large, soCollisionAttackData::Sound_Attribute_Kick,
            false, false, false, true, false, false, 0, 60,
            false, false, false, soCollisionAttackData::Lr_Check_Pos,
            false, false, false, false, false, soCollisionAttackData::Region_None, true);
        m_yakumono->setAttack(0, 0, &attack);
        m_attackSet = 1;
    }
}

void grIceYama::setGravity(float up, float down) {
    g_soWorld->m_gravityUp = up;
    g_soWorld->m_gravityDown = down;
}

// All the lines of the joint get the material (the top of the mountain is snow, ice during the fall).
// TODO: clean up - the material is a one byte field of grCollisionLine (0x11); declare it as a u8 member of the shared
// header (as its own byte, not part of the 24 bit bitfield word) and drop this view.
struct scMaterialView {
    u8 m_unk0[0x11];
    u8 m_material : 8;
};

void grIceYama::setCollisionAttr(u8 material) {
    if (m_joint != NULL) {
        u32 i;
        u16 count = reinterpret_cast<u16*>(m_joint)[1];
        for (i = 0; i != count; i++) {
            grCollisionLine* line = m_joint->getLine(i);
            if (line != NULL) {
                reinterpret_cast<scMaterialView*>(line)->m_material = material;
            }
        }
    }
}

#include <mt/mt_vector.h>
#include <nw4r/ut/ut_algorithm.h>
#include <snd/snd_3d_generator.h>
// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off
