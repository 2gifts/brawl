#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_STAGE_NO_BIND_TAIL // BYTES: this REL's soDamageTransactorNull vtable stops at checkDownDamage
#define YK_DATA_INLINE_CTOR
#define SO_COLLISION_GROUP_ALIGNED

#include <yk/yk_normal.h>
#include <yk/yk_no_hit_normal.h>
#include <gr/gr_gimmick_motion_path.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_motion_attack_ground.h>
#include <sora_adv_stage/yk_normal_attack_only.h>

grAdventureMotionAttackGround* grAdventureMotionAttackGround::create(s16 mdlIndex, const char* taskName) {
    grAdventureMotionAttackGround* ground = new (Heaps::StageInstance) grAdventureMotionAttackGround(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureMotionAttackGround::grAdventureMotionAttackGround(const char* taskName) : grAdventureMotionGround(taskName) {
    m_attackGroundData = NULL;
    unk158 = 0;
    unk15C = 0;
}

grAdventureMotionAttackGround::~grAdventureMotionAttackGround() { }

// Same as grAdventureMoveAttackGround::startup on top of the motion ground.
void grAdventureMotionAttackGround::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grAdventureMotionGround::startup(data, unk1, layerType);
    m_attackGroundData = static_cast<grGimmickMotionAttackGroundData*>(m_gimmickData);
    // HYPOTHESIS: unk158/unk15C are the ykData of the hit object.
    unk158 = 0;
    unk15C = 0;

    ykInitInfo info = { 0, 0, 0x11, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = reinterpret_cast<ykData*>(&unk158);
    typedef ykNormal<
        soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
        soCollisionHitModuleBuildConfigNull>
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
    setMotionAttack();
}

void grAdventureMotionAttackGround::setMotionAttack() {
    grYakumono::setAttackGimmick(0, 0, 0, &m_attackGroundData->m_attackData, NULL);
}

void grAdventureMotionAttackGround::setValid(u32 unk1) {
    grYakumono::setValid(unk1);
    if (unk1 == 1) {
        grYakumono::setAttackGimmick(0, 0, 0, &m_attackGroundData->m_attackData, NULL);
    }
}

void grAdventureMotionAttackGround::setValidAttachedEffect(u32 unk1) {
    grYakumono::setValidAttachedEffect(unk1);
    if (unk1 == 1) {
        grYakumono::setAttackGimmick(0, 0, 0, &m_attackGroundData->m_attackData, NULL);
    }
}
