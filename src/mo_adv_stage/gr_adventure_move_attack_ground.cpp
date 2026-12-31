#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_DATA_INLINE_CTOR
#define SO_COLLISION_GROUP_ALIGNED

#define YK_STAGE_NO_BIND_TAIL // BYTES: this REL's soDamageTransactorNull vtable stops at checkDownDamage
#define YK_DAMAGE_NULL_TRANSACTOR_SHARED // BYTES: one null transactor static for every hit object of the REL (see yk_normal.h)
#define IP_NULL_INPUT_CONT_NO // BYTES: this REL's null input vtable has the contact query (see ip/ip_null.h)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define SO_ARRAY_NULL_CTOR_OUT_OF_CLASS // BYTES: the null arrays' destructors come out before the vectors' members, their other members after (see so_array.h)
#define SO_ARRAY_NULL_IN_CLASS // BYTES: the null array's members come out before the vectors' (see so_array.h)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays (see so_collision_attack_module_impl.h)
#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS
#define YK_DAMAGE_ARRAY_TOP_LEVEL
#define SO_DAMAGE_IMPLICIT_DTOR

#include <types.h>
#include <so/so_array.h>

// BYTES: never called (no code). The original instantiates these array classes first, in this order: their RTTI follow
// the vector instances in .data in reverse order (as gr_pirates_ship's array instantiators).
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
inline s32 instantiatePartArray(soArray<soCollisionAttackPart>* array) { return array->size(); }
inline s32 instantiateAbsoluteArray(soArrayNull<soCollisionAttackAbsolute>* array) { return static_cast<soArray<soCollisionAttackAbsolute>*>(array)->size(); }
#include <so/collision/so_collision_attack_part.h> // BYTES: ... the attack part (its target vector) next
class soDamage;
inline s32 instantiateDamageNullArray(soArrayNull<soDamage>* array) { return static_cast<soArray<soDamage>*>(array)->size(); } // BYTES: ... then the null damage array
#include <sora_adv_stage/yk_normal_attack_only.h>
#include <yk/yk_no_hit_normal.h>
#include <gr/gr_gimmick_motion_path.h>
#include <sora_adv_stage/gr_adventure_move_attack_ground.h>

grAdventureMoveAttackGround* grAdventureMoveAttackGround::create(s16 mdlIndex, const char* taskName) {
    grAdventureMoveAttackGround* ground = new (Heaps::StageInstance) grAdventureMoveAttackGround(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureMoveAttackGround::grAdventureMoveAttackGround(const char* taskName) : grAdventureMoveGround(taskName) {
    m_effectHandle = 0;
    m_moveAttackData = NULL;
    // HYPOTHESIS: unk15C is ykData.
    reinterpret_cast<ykData*>(unk15C)->m_dataGroupNum = 0;
    reinterpret_cast<ykData*>(unk15C)->m_dataGroups = NULL;
    m_effectId = static_cast<EfID>(0);
    m_transparencySettings = 0x1F;
    unkF8 = 50.0f;
}

grAdventureMoveAttackGround::~grAdventureMoveAttackGround() { }

void grAdventureMoveAttackGround::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grAdventureMoveGround::startup(data, unk1, layerType);
    m_moveAttackData = m_gimmickData;
    reinterpret_cast<ykData*>(unk15C)->m_dataGroupNum = 0;
    reinterpret_cast<ykData*>(unk15C)->m_dataGroups = NULL;

    ykInitInfo info = { 0, 0, 0x11, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = reinterpret_cast<ykData*>(unk15C);
    typedef ykNormal<
        soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
        soCollisionHitModuleBuildConfigNull>
        Config;
    if (false) {
        // BYTES: zero code; the absolute attack part destructor is first used here (weak copy order)
        soCollisionAttackAbsolute absolute;
    }
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
    setAttackMoveGround();
}

void grAdventureMoveAttackGround::setAttackMoveGround() {
    grGimmickMoveAttackGroundData* data = static_cast<grGimmickMoveAttackGroundData*>(m_moveAttackData);
    grYakumono::setAttackGimmick(0, 0, data->m_attackData.m_nodeIndex, &data->m_attackData, NULL);
}

void grAdventureMoveAttackGround::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_effectHandle != 0) {
        ecMgr::getInstance()->setPos(m_effectHandle, &getPos());
        ecMgr::getInstance()->setRot(m_effectHandle, &getRot());
    }
    if (!m_gimmickMotionPath->isMoveEnd()) {
        // HYPOTHESIS: unk0[5] is grGimmickMotionPathData::m_pathMode (Path_Loop == 1).
        if (static_cast<grGimmickMoveAttackGroundData*>(m_moveAttackData)->unk0[5] == 1) {
            if (m_gimmickMotionPath->isStartFrame()) {
                setValid(1);
            }
            if (m_gimmickMotionPath->isEndFrame()) {
                setValid(0);
            }
        }
    }
    grGimmick::updateCallback(0);
}

void grAdventureMoveAttackGround::setEffect(EfID effectId) {
    m_effectId = effectId;
    m_effectHandle = g_ecMgr->setEffect(effectId);
}

void grAdventureMoveAttackGround::setValid(u32 unk1) {
    grYakumono::setValid(unk1);
    if (unk1 == 1) {
        grYakumono::disableAttack(0);
        grYakumono::setAttackGimmick(0, 0, 0, &static_cast<grGimmickMoveAttackGroundData*>(m_moveAttackData)->m_attackData,
                                     NULL);
    }
}

void grAdventureMoveAttackGround::setValidAttachedEffect(u32 unk1) {
    grYakumono::setValidAttachedEffect(unk1);
    if (unk1 == 1) {
        grYakumono::disableAttack(0);
        grYakumono::setAttackGimmick(0, 0, 0, &static_cast<grGimmickMoveAttackGroundData*>(m_moveAttackData)->m_attackData,
                                     NULL);
    }
}

void grAdventureMoveAttackGround::setVisibilityByClipping(u32 unk1) {
    Ground::setVisibilityByClipping(unk1, 0);
    if (unk1 != 0 && !m_isVisibleByClipping) {
        if (m_effectId != 0) {
            m_effectHandle = g_ecMgr->setEffect(m_effectId);
        }
    } else if (unk1 == 0 && m_isVisibleByClipping) {
        if (m_effectHandle != 0) {
            g_ecMgr->endEffect(m_effectHandle);
        }
    }
    m_isVisibleByClipping = unk1;
}

// TODO: clean up - this only reproduces the loop of the inlined soArrayVectorAbstract<soCollisionAttackPart>::set without its guard;
// find where the original sets this (it is the state of the optimizer when the weak functions are compiled).
#pragma opt_loop_invariants off
