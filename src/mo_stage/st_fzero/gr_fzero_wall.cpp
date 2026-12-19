#define MT_VEC3F_ADD_FRESH_REGS // BYTES: the floor midpoint sum colours the fresh-register add
#define MT_VEC3F_SUB_FRESH_REGS // BYTES: the floor ends' delta colours the fresh-register subtract
// grFzeroWall and grFzeroAttack are ONE translation unit in the original (shared .rodata pool from 0x168, .text 0xCAF0..0xE800,
// .data 0x34E0..0x3C48); grFzeroCar is the unit before (pool 0x118..0x168).
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders (weak copy order of the hit-object arrays)
#define SO_ARRAY_VECTOR_STAGE_ORDER // BYTES: ... in the order the stage RELs emit them, see so_array.h
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements

// TODO(link): the .text/.data layout and relocations now agree with the original (the weak array copies, vtable and RTTI order);
// the unit still does not link because updateYakumonoFloor is 96.8%: the original computes the floor edge `b - a` with the z
// subtract ahead of the xy one and loads both Vec3f operands in a different order, which no Vec3fSub variant reproduces.
#include <gr/gr_calc_world_callback.h>
#include <yk/yk_no_hit_normal.h>
// MATCH-ONLY: the original completes soArrayVector<soCollisionAttackPart, 2> before the grFzeroAttack/grFzeroWall classes (their vtables and RTTI come
// out before it); naming the type ahead of the stage header reproduces that .data order. Emits no code or data.
enum { kAttackPartsBeforeStage = sizeof(soArrayVector<soCollisionAttackPart, 2>) };
#include <st_fzero/gr_fzero.h>
#include <math.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_triangular.h>
#include <st_fzero/gr_fzero_anim.h>

inline grFzeroWall::grFzeroWall(const char* taskName) : grFzero(taskName) {
    m_sceneWork = NULL;
    m_stateWork = NULL;
    m_stateWallWork = NULL;
    m_mtxGimmickWork = NULL;
    m_animId = 1;
    m_animFrames = 0.0f;
}

grFzeroWall* grFzeroWall::create(int mdlIndex, const char* nodeName, const char* taskName) {
    grFzeroWall* ground = new (Heaps::StageInstance) grFzeroWall(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(nodeName);
    }
    return ground;
}

grFzeroWall::~grFzeroWall() {
}

void grFzeroWall::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateActive(deltaFrame);
        updateG3dProcCalcWorld();
        m_hasUpdatedG3dCalcWorld = false;
        if (m_mtxGimmickWork != NULL) {
            getNodeMatrix(m_mtxGimmickWork + 39, 0, "wall_col_move");
        }
    }
}

// The wall is only there while its section's animation plays: it slides in when the course reaches section 2 and
// goes away again once the animation has run out.
void grFzeroWall::updateActive(float deltaFrame) {
    switch (m_state) {
    case 0:
        setMotion(1, 0, 1, 0);
        setVisibility(0);
        setEnableCollisionStatus(0);
        m_state = 1;
        break;
    case 1:
        if (*m_sceneWork == 2 && *m_stateWork == 0) {
            setMotion(0, 0, 1, &m_animFrames);
            setVisibility(1);
            setEnableCollisionStatus(1);
            *m_stateWallWork = 7;
            m_state = 3;
        }
        break;
    case 3:
        if (getMotionFrame(0) >= m_animFrames) {
            setMotion(1, 0, 1, 0);
            setVisibility(0);
            setEnableCollisionStatus(0);
            *m_stateWallWork = 8;
            m_state = 4;
        }
        break;
    case 4:
        if (*m_sceneWork != 2) {
            m_state = 1;
        }
        break;
    }
}

// Binds the single animation of the wall (animation 0); animation 1 means "none".
void grFzeroWall::setMotion(u32 animId, bool shouldLoop, bool force, float* frameCount) {
    if (m_animId == animId && force == 0) {
        return;
    }

    nw4r::g3d::ScnMdl* sceneMdl = *m_sceneModels;
    if (sceneMdl == NULL) {
        return;
    }

    gfModelAnimation* modelAnim = *m_modelAnims;
    if (modelAnim == NULL) {
        return;
    }

    nw4r::g3d::ResMdl model = sceneMdl->m_resMdl;
    if (!model.IsValid()) {
        return;
    }

    modelAnim->unbindNodeAnim(sceneMdl);
    modelAnim->unbindVisibleAnim(sceneMdl);
    modelAnim->unbindTexAnim(sceneMdl);
    modelAnim->unbindTexSrtAnim(sceneMdl);
    modelAnim->unbindMatColAnim(sceneMdl);
    m_animId = animId;

    if (animId >= 1) {
        return;
    }

    bool result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > animId);
    if (result) {
        grFzeroSetChrAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > animId);
    if (result) {
        grFzeroSetVisibilityAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > animId);
    if (result) {
        grFzeroSetTexPatAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > animId);
    if (result) {
        grFzeroSetTexSrtAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > animId);
    if (result) {
        grFzeroSetColorAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    gfModelAnimation::bind(sceneMdl, modelAnim);
    modelAnim->setFrame(0.0);
    modelAnim->setUpdateRate(1.0);
    modelAnim->setLoop(shouldLoop);

    if (frameCount != NULL) {
        *frameCount = modelAnim->getFrameCount();
    }
}

grFzeroAttack* grFzeroAttack::create(int mdlIndex, const char* nodeName, const char* taskName) {
    grFzeroAttack* ground = new (Heaps::StageInstance) grFzeroAttack(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(nodeName);
    }
    return ground;
}

grFzeroAttack::grFzeroAttack(const char* taskName) : grFzero(taskName) {
    m_stateWork = NULL;
    m_stateWallWork = NULL;
    m_sceneWork = NULL;
    m_frameSceneWork = NULL;
    m_mtxGimmickWork = NULL;
    m_posLimitWork = NULL;
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_rot.m_x = 0.0f;
    m_rot.m_y = 0.0f;
    m_rot.m_z = 0.0f;
    m_type = 7;
    m_hasYakumono = 0;
    m_attackEnabled = 0;
    m_work = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
    callback->m_nodeCallbackDatas[0].m_flags |= 2;
}

grFzeroAttack::~grFzeroAttack() {
    if (m_work != NULL) {
        delete m_work;
    }
    m_work = NULL;
}

void grFzeroAttack::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// Creates the hit (setHit) once the object is there, then keeps its area on the floor or wall it belongs to.
void grFzeroAttack::updateYakumono(float deltaFrame) {
    if (m_hasYakumono == 1) {
        switch (m_type) {
        case 4:
        case 5:
            updateYakumonoFloor(deltaFrame);
            break;
        case 6:
            updateYakumonoWall(deltaFrame);
            break;
        }
    } else {
        setHit();
        if (m_yakumono != NULL) {
            m_hasYakumono = 1;
        }
    }
}

// HYPOTHESIS: the same fsel based clamp helper the glide statuses use.
static inline float fzeroClamp(float value, float lo, float hi) {
    value = nw4r::math::FSelect(value - lo, value, lo);
    return nw4r::math::FSelect(value - hi, hi, value);
}

// The offset's x is the edge's distance from the centre line, read through a float abs helper.
static inline float fzeroFabsF(float x) { return __fabsf(x); }

// The hit area of the two floors: it sits below the middle of the course edge segment (between the stage's two
// courseCol nodes) and is tilted to follow it, within limits that depend on the course section.
void grFzeroAttack::updateYakumonoFloor(float deltaFrame) {
    if (m_mtxGimmickWork == NULL) {
        return;
    }

    Vec3f a = m_mtxGimmickWork[22].getTranslation();
    Vec3f b = m_mtxGimmickWork[23].getTranslation();
    a.m_z = 0.0f;
    b.m_z = 0.0f;
    Vec3f d;
    d = b - a;

    Vec3f p;
    bool tooShort = fzeroIsNearZero(d);
    if (!tooShort) {
        switch (*m_sceneWork) {
        case 5:
        case 6:
            if (a.m_y < b.m_y) {
                p = a;
            } else if (a.m_y > b.m_y) {
                p = b;
            } else {
                p = a;
            }
            m_pos.m_y = p.m_y - 25.0f;
            break;
        default: {
            float length = d.m_z * d.m_z + (d.m_x * d.m_x + d.m_y * d.m_y);
            if ((float)fabs(length) <= 1.17549435e-38f) {
                length = 0.0f;
            } else {
                length = length * rsqrtf(length);
            }
            d.normalize();
            d.scale(0.5f * length);
            p = a + d;
            m_pos.m_y = p.m_y - 25.0f;
        }
        }
        Vec3f offset(0.0f, 0.0f, 0.0f);
        if (m_type == 4) {
            offset.m_x = fzeroFabsF(a.m_x);
            offset.m_y = 0.0f;
            offset.m_z = 0.0f;
        }
        if (m_type == 5) {
            offset.m_x = fzeroFabsF(b.m_x);
            offset.m_y = 0.0f;
            offset.m_z = 0.0f;
        }
        setOffsetAttack(&offset, 0);
    }

    u32 index = 0xff;
    p = m_pos;
    p.m_y += 25.0f;
    float tilt;
    switch (*m_sceneWork) {
    case 0:
        tilt = 10.0f;
        break;
    case 1:
        tilt = 10.0f;
        break;
    case 2:
        tilt = 0.0f;
        break;
    case 3:
        tilt = 0.0f;
        break;
    case 4:
        tilt = 0.0f;
        break;
    case 5:
        tilt = 0.0f;
        break;
    case 6:
        tilt = 0.0f;
        break;
    default:
        tilt = 0.0f;
    }

    Vec3f target;
    switch (*m_sceneWork) {
    case 5:
    case 6:
        if (a.m_y < b.m_y) {
            index = 0;
            target = a;
        } else if (a.m_y > b.m_y) {
            index = 1;
            target = b;
        } else {
            index = 0;
            target = a;
        }
        break;
    default:
        if (m_type == 4) {
            target = a;
        } else if (m_type == 5) {
            target = b;
        }
    }

    tooShort = false;
    d = target - p;
    if (fzeroIsNearZero(d.m_x) && fzeroIsNearZero(d.m_y) && fzeroIsNearZero(d.m_z)) {
        tooShort = true;
    }
    if (!tooShort) {
        d.normalize();
        m_rot.m_x = 0.0f;
        m_rot.m_y = 0.0f;
        m_rot.m_z = nw4r::math::Atan2Deg(d.m_y, d.m_x);
        if (index == 0 && m_type == 5) {
            if (m_rot.m_z <= 0.0f) {
                m_rot.m_z += 180.0f;
            } else if (m_rot.m_z >= 0.0f) {
                m_rot.m_z -= 180.0f;
            }
        }
        if (index == 1 && m_type == 4) {
            if (m_rot.m_z <= 0.0f) {
                m_rot.m_z += 180.0f;
            } else if (m_rot.m_z >= 0.0f) {
                m_rot.m_z += 180.0f;
            }
        }
        if (m_type == 4) {
            if (m_rot.m_z >= 0.0f) {
                m_rot.m_z = fzeroClamp(m_rot.m_z, 180.0f - tilt, 180.0f);
            } else if (m_rot.m_z <= 0.0f) {
                m_rot.m_z = fzeroClamp(m_rot.m_z, -180.0f, -(180.0f - tilt));
            }
        } else if (m_type == 5) {
            if (m_rot.m_z >= 0.0f) {
                m_rot.m_z = fzeroClamp(m_rot.m_z, 0.0f, tilt);
            } else if (m_rot.m_z <= 0.0f) {
                m_rot.m_z = fzeroClamp(m_rot.m_z, -tilt, 0.0f);
            }
        }
    }

    switch (*m_stateWork) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (m_attackEnabled == 1) {
            disableAttack(0);
            m_attackEnabled = 0;
        }
        break;
    default:
        if (25.0f + m_pos.m_y < m_posLimitWork[4]) {
            if (m_attackEnabled == 1) {
                disableAttack(0);
                m_attackEnabled = 0;
            }
        } else if (m_attackEnabled == 0) {
            setAttack();
        }
    }
}

// Copies the translation of the wall matrix.
static inline void fzeroWallPosition(Matrix* mtx, Vec3f* out) {
    float x = mtx[39].m[0][3];
    float y = mtx[39].m[1][3];
    float z = mtx[39].m[2][3];
    out->m_x = x;
    out->m_y = y;
    out->m_z = z;
}

// The hit area of the wall follows the stage's "wall_col_move" matrix while the wall is there.
void grFzeroAttack::updateYakumonoWall(float deltaFrame) {
    Matrix* mtx = m_mtxGimmickWork;
    if (mtx == NULL) {
        return;
    }
    switch (m_state) {
    case 2:
        break;
    case 0:
        m_state = 1;
        // fall through
    case 1:
        if (*m_stateWallWork == 7) {
            setAttack();
            float z = m_mtxGimmickWork[39].m[2][3];
            float y = m_mtxGimmickWork[39].m[1][3];
            float x = m_mtxGimmickWork[39].m[0][3];
            m_pos.m_x = x;
            m_pos.m_y = y;
            m_pos.m_z = z;
            m_state = 3;
        }
        break;
    case 3: {
        float z = mtx[39].m[2][3];
        float y = mtx[39].m[1][3];
        float x = mtx[39].m[0][3];
        m_pos.m_x = x;
        m_pos.m_y = y;
        m_pos.m_z = z;
        if (*m_stateWallWork != 7) {
            if (m_attackEnabled == 1) {
                disableAttack(0);
                m_attackEnabled = 0;
            }
            m_state = 1;
        }
        break;
    }
    }
}

// The hit area follows m_pos / m_rot.
void grFzeroAttack::updateCallBack(float deltaFrame) {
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
            calcWorldCallBack->m_nodeCallbackDatas[0].m_pos = m_pos;
            calcWorldCallBack->m_nodeCallbackDatas[0].m_rot = m_rot;
        }
    }
}

// Builds the attack's hit object: two attack parts (floor and wall hit boxes), one collision group and no hit module.
void grFzeroAttack::setHit() {
    m_work = new (Heaps::StageInstance) grFzeroAttackWork;
    m_work->unk0 = 0;
    m_work->unk4 = 0;

    ykInitInfo info = {NULL, NULL, 0x10, NULL, NULL};
    info.m_ground = this;
    nw4r::g3d::ScnMdl* model = ykDynamicCastScnMdl(m_sceneModels[0]);
    info.m_node = model;
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_work;

    typedef soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 2, 0, soCollisionAttackModuleImpl, 1, false, true> Config;
    ykNoHitNormal<Config>* yakumono = new (Heaps::StageInstance) ykNoHitNormal<Config>(&info);
    setYakumono(yakumono);
}

void grFzeroAttack::setAttack() {
    switch (m_type) {
    case 4:
    case 5:
        setAttackFloor();
        break;
    case 6:
        setAttackWall();
        break;
    }
}

// A hit box of 30 units above the floor line (size 30, power 15, knocked up at 90 degrees), enabled once.
void grFzeroAttack::setAttackFloor() {
    if (m_attackEnabled == 1) {
        return;
    }

    soCollisionAttackData attack(1.0f);
    Vec3f offset;
    offset.m_x = 10.0f;
    offset.m_y = 0.0f;
    offset.m_z = 0.0f;
    float one = 1.0f;

    setAttackGimmickDetails(&attack, 30.0f, one, one, one,
        15, &offset, 90, 50, 100, 80, 0,
        0x3FF, 7, false, 15,
        soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Large,
        soCollisionAttackData::Sound_Attribute_Kick,
        false, false, false, false, false, false, 0, 60,
        false, false, false, soCollisionAttackData::Lr_Check_Pos,
        false, false, false, false, false, soCollisionAttackData::Region_None, true);
    m_yakumono->setAttack(0, 0, &attack);
    m_attackEnabled = 1;
}

// The wall hits sideways (power 10, no knockback angle) and always faces right.
void grFzeroAttack::setAttackWall() {
    if (m_attackEnabled == 1) {
        return;
    }

    soCollisionAttackData attack(1.0f);
    Vec3f offset;
    offset.m_x = 0.0f;
    offset.m_y = -100.0f;
    offset.m_z = 0.0f;

    setAttackGimmickDetails(&attack, 5.0f, 1.0f, 1.0f, 1.0f,
        10, &offset, 0, 100, 0, 80, 0,
        0x3FF, 7, false, 15,
        soCollisionAttackData::Attribute_Normal, soCollisionAttackData::Sound_Level_Large,
        soCollisionAttackData::Sound_Attribute_Kick,
        false, false, false, false, false, false, 0, 60,
        false, false, false, soCollisionAttackData::Lr_Check_Forward,
        false, false, false, false, false, soCollisionAttackData::Region_None, true);
    m_yakumono->setLr(1.0f);
    m_yakumono->setAttack(0, 0, &attack);
    m_attackEnabled = 1;
}
