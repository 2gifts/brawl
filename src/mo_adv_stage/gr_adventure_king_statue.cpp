#define GR_UNIT_CLASS_FIRST // BYTES: the ground classes are defined before the so/yk classes (below)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays
#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the hit-object arrays
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all
#define YK_DAMAGE_ARRAY_TOP_LEVEL // BYTES: weak order of the damage records (see yk_normal.h)
#define YK_DAMAGE_NULL_TRANSACTOR_SHARED // BYTES: one null transactor static for every hit object of the REL (see yk_normal.h)
#define NW4R_VEC3_ASSIGN // see math_types.h
#define GR_G3D_DYNAMIC_CAST
#define IP_NULL_INPUT_CONT_NO // IpNull inherits getContNo from Input in this unit.
#define YK_STAGE_NO_BIND_TAIL // The damage transactor vtables stop at checkDownDamage.
#define NW4R_G3D_RESFILE_GETRESANMCHR_INT // the statue calls the int-indexed GetResAnmChr
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL
#define YK_DATA_INLINE_CTOR
#define SO_COLLISION_GROUP_ALIGNED
#define SO_COLLISION_GROUP_MEMBERWISE

#include <types.h>
#include <gf/gf_task.h>
#include <gr/gr_gimmick_motion_path.h>
#include <sora_adv_stage/gr_adventure_block_mng.h>
#include <sora_adv_stage/gr_adventure_effect_info.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_adventure_move_attack_ground.h>
#include <sora_adv_stage/gr_gimmick_block.h>
#include <so/collision/templates/so_collision_hit_data.h>

// grGimmick::AttackData as the statue copies it (the copy moves the members by their original types: words where our
// header has bytes or floats).
// TODO: clean up - fix the member types of grGimmick::AttackData instead (shared by many units).
struct grKingStatueAttackData {
    float m_damage;
    Vec3f m_offsetPos;
    float m_size;           // 0x10
    u32 m_unk14;
    u32 m_unk18;
    u32 m_unk1C;
    u32 m_unk20;
    u32 m_unk24;
    u32 m_unk28;
    u8 m_unk2C;
    u8 m_unk2D;
    u8 m_unk2E;
    u8 m_unk2F;
    Vec3f m_unk30;
    u32 m_unk3C;
    u32 m_unk40;
    u32 m_unk44;
    u8 m_unk48;
    u8 m_unk49;
    u16 m_unk4A;
    u8 m_unk4C;
    u8 m_unk4D;
    u8 m_unk4E;
    u8 m_unk4F;
    u32 m_nodeIndex;        // 0x50
    u32 m_unk54;
    u32 m_unk58;
};

// HYPOTHESIS: the type name is from the sora_adv_stage map (createGimmickFunc<23grGimmickKingStatueData, ...>); the
// layout is the move attack ground data with the statue's frames and sound/effect ids.
struct grGimmickKingStatueData {
    u8 m_unk0[0x8];
    float m_speeds[15];                 // 0x8 the animation speed per adventure difficulty level
    u8 m_unk44[0x1EC - 0x44];
    union {
        grGimmick::AttackData m_attackData; // 0x1EC
        u8 m_attackDataRaw[0x5C];
    };
    u8 m_motionPathIndex;               // 0x248
    u8 m_unk249[3];
    u16 m_landRepeatFrame;              // 0x24C the repeat frame of the landing sound/effect (index 2)
    u16 m_landEndFrame;                 // 0x24E
    u16 m_jumpRepeatFrame;              // 0x250 the jump sound/effect (index 3)
    u16 m_waitFrame;                    // 0x252 the frames the statue waits before the jump
    u16 m_attackRepeatFrame;            // 0x254 the attack sound/effects (indices 4, 5)
};

// The king statue of the adventure mode (the map spells the class grAdventurKingStatue): it waits, jumps along a second
// motion path and lands with a quake, attacking with its body.
class grAdventurKingStatue : public grAdventureMoveAttackGround {
public:
    u8 m_state;                             // 0x168
    float m_frame;                          // 0x16C
    float m_unk170;                         // 0x170
    int m_animFrames[3];                    // 0x174
    grGimmickKingStatueData* m_statueData;  // 0x180
    grGimmickMotionPath* m_jumpMotionPath;  // 0x184
    grAdventureBlockHitData m_hitData;      // 0x188 (the hit record with its flag word)
    soSet<grAdventureBlockHitData> m_hitSet; // 0x1A8
    // TODO: clean up - ykDataGroup/ykData have inline constructors in this REL, and the statue constructor clears them in
    // its body after its own members, so they are spelled out here.
    u32 m_hitGroupIndex;                            // 0x1B0 ykDataGroup
    soSet<soCollisionHitData::Simple>* m_hitSimpleSet; // 0x1B4
    soSet<soCollisionHitData>* m_hitDataSet;        // 0x1B8
    int m_dataGroupNum;                             // 0x1BC ykData
    ykDataGroup* m_dataGroups;                      // 0x1C0

    grAdventurKingStatue(const char* taskName) : grAdventureMoveAttackGround(taskName) {
        m_state = 0;
        m_frame = 0.0f;
        m_unk170 = 0.0f;
        m_statueData = NULL;
        m_hitGroupIndex = 0;
        m_hitSimpleSet = NULL;
        m_hitDataSet = NULL;
        m_dataGroupNum = 0;
        m_dataGroups = NULL;
        m_transparencySettings = 0x1F;
        unkF8 = 100.0f;
    }

    // Inline helpers of the statue's TU (startup calls them out of line).
    // HYPOTHESIS: the map names them grGimmick::setGimmickSoundID (and setGimmickSoundID1, which takes a record),
    // Ground::getModel and gfTask::addChild; they are declared here because our headers lack them.
    // TODO: clean up - move them to grGimmick/Ground/gfTask.
    void setGimmickSoundID(u32 index, int sndId, u32 repeatFrame, Vec2f offsetPos = Vec2f(0.0f, 0.0f)) {
        if (sndId > 0) {
            m_soundEffects[index].m_id = sndId;
            m_soundEffects[index].m_repeatFrame = repeatFrame;
            m_soundEffects[index].m_nodeIndex = 0;
            m_soundEffects[index].m_endFrame = 0;
            m_soundEffects[index].m_offsetPos = offsetPos;
        }
    }
    void setGimmickSoundID1(u32 index, grAdventureMotionGroundSEData* data, short generatorIndex, Vec2f offsetPos = Vec2f(0.0f, 0.0f)) {
        if (data->m_id > 0) {
            m_soundEffects[index].m_id = data->m_id;
            m_soundEffects[index].m_repeatFrame = data->m_repeatFrame;
            // TODO: clean up - the store is unsigned (Effect_Info::m_nodeIndex is short in our header).
            *reinterpret_cast<u16*>(&m_soundEffects[index].m_nodeIndex) = data->m_nodeIndex;
            m_soundEffects[index].m_endFrame = data->m_endFrame;
            m_soundEffects[index].m_generatorIndex = generatorIndex;
            m_soundEffects[index].m_offsetPos = offsetPos;
        }
    }
    nw4r::g3d::ScnMdl* getModel(u32 index) { return m_sceneModels[index]; }
    Yakumono* getYakumono() { return m_yakumono; }
    void addChild(gfTask* child) {
        child->m_connectedTask = this;
        if (m_attachedTask == NULL) {
            m_attachedTask = child;
            return;
        }
        gfTask* task = m_attachedTask;
        while (task->m_nextTask != NULL) {
            task = task->m_nextTask;
        }
        task->m_nextTask = child;
    }
    // HYPOTHESIS: the inline that update inlines for its body attack (its record lives below update's other locals).
    void setBodyAttack(grGimmick::AttackData* data, soCollisionAttackData::LrCheck lrCheck, bool situationODD, float hitStopFrame) {
        grGimmick::AttackDetails details;
        details.m_targetCategory = 0x3FF;
        details.m_unk1 = 0;
        details.m_lrCheck = lrCheck;
        details.m_targetSituationODD = situationODD;
        details.m_hitStopFrame = hitStopFrame;
        grYakumono::setAttackGimmick(0, 0, data->m_nodeIndex, data, &details);
    }
    static grAdventurKingStatue* create(s16 mdlIndex, const char* taskName);
    virtual ~grAdventurKingStatue();
    virtual void startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType);
    virtual void update(float deltaFrame);
    virtual void setAttackMoveGround();
    virtual void onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo);
};
static_assert(sizeof(grAdventurKingStatue) == 0x1C4, "Class is wrong size!");

// BYTES: the array and so classes in the original's definition order (their RTTI and vtables are placed in reverse order
// in .data, ahead of the gimmick id strings that __sinit reads). The size checks instantiate the array classes.
#include <so/so_array.h>
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class soDamage;
static_assert(sizeof(soArray<soCollisionGroup>) == 4, "Class is wrong size!");
static_assert(sizeof(soArray<soCollisionHitPart>) == 4, "Class is wrong size!");
static_assert(sizeof(soArray<soCollisionHitGroup>) == 4, "Class is wrong size!");
#include <so/collision/so_collision_hit_part.h>
static_assert(sizeof(soArray<soCollisionAttackPart>) == 4, "Class is wrong size!");
static_assert(sizeof(soArrayNull<soCollisionAttackAbsolute>) == 4, "Class is wrong size!");
#include <so/collision/so_collision_attack_part.h>
static_assert(sizeof(soArray<soDamage>) == 4, "Class is wrong size!");
#include <so/event/so_event_system.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <ip/input.h>
#include <ip/ip_null.h>
#include <so/link/so_link_event_presenter.h>
#include <so/stageobject.h>
#include <so/damage/so_damage_transactor_actor.h>
#include <so/damage/so_damage_transactor_null.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/so_module_accesser.h>
#include <yk/yakumono.h>
// MATCH-ONLY: never called. The event unit's RTTI name follows the anim command observer's in .data.
inline soEventUnit* toEventUnit(soEventObserver<soAnimCmdEventObserver>* observer) { return dynamic_cast<soEventUnit*>(observer); }

#include <cm/cm_quake.h>
#include <gm/gm_global.h>
#include <nw4r/g3d/g3d_anmchr.h>
#include <yk/yk_normal.h>

// HYPOTHESIS: getInstance/[cmQuake] (main.dol map), not decompiled yet.
extern "C" cmQuake* fn_8009D2DC();

// The adventure difficulty level the statue speed is read with (the save data level lowered by the continues, kept in
// 0..14).
static inline u8 GmGetAdventureGameLevel() {
    int level = g_GameGlobal->m_advData->m_difficultyLevel - g_GameGlobal->m_advData->unk4916;
    if (level < g_GameGlobal->m_advData->m_difficultyLevel - 5) {
        level = g_GameGlobal->m_advData->m_difficultyLevel - 5;
    }
    if (level < 0) {
        level = 0;
    }
    if (level > 14) {
        level = 14;
    }
    return level;
}

grAdventurKingStatue* grAdventurKingStatue::create(s16 mdlIndex, const char* taskName) {
    grAdventurKingStatue* statue = new (Heaps::StageInstance) grAdventurKingStatue(taskName);
    if (statue != NULL) {
        statue->setMdlIndex(mdlIndex);
    }
    return statue;
}

grAdventurKingStatue::~grAdventurKingStatue() { }

static inline int kingGetNumFrame(const nw4r::g3d::ResAnmChr& anmChr) {
    return anmChr.ptr()->m_animLength;
}

// MATCH-ONLY: nothing is inlined into startup (the helpers above are called out of line).
#pragma dont_inline on
void grAdventurKingStatue::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grAdventureMoveGround::startup(data, unk1, layerType);
    m_moveAttackData = grGimmick::getGimmickData();
    m_statueData = static_cast<grGimmickKingStatueData*>(grGimmick::getGimmickData());
    // BYTES: the copies go through the assignment of nw4r's VEC3 (the unit has its own weak copy of it).
    reinterpret_cast<nw4r::math::VEC3&>(m_hitData.m_startOffsetPos) = reinterpret_cast<const nw4r::math::VEC3&>(Vec3f(0.0f, 0.0f, 0.0f));
    reinterpret_cast<nw4r::math::VEC3&>(m_hitData.m_endOffsetPos) = reinterpret_cast<const nw4r::math::VEC3&>(m_statueData->m_attackData.m_offsetPos);
    m_hitData.m_size = 20.0f;
    m_hitData.m_nodeIndex = getNodeIndex(0, "EnmPorkystatue_Effect02N");
    m_hitData.m_part = 0;
    m_hitData.m_height = 1;
    m_hitData.m_0x1c_3 = 0;
    m_hitData.m_shapeType = 1;
    m_hitSet.m_elements = &m_hitData;
    m_hitSet.m_size = 1;
    m_hitSimpleSet = NULL;
    m_hitDataSet = reinterpret_cast<soSet<soCollisionHitData>*>(&m_hitSet);
    m_hitGroupIndex = 0;
    m_dataGroupNum = 1;
    m_dataGroups = reinterpret_cast<ykDataGroup*>(&m_hitGroupIndex);

    ykInitInfo info = { 0, 0, 0x11, 0, 0 };
    info.m_ground = this;
    info.m_node = nw4r::g3d::G3dObj::DynamicCast<nw4r::g3d::ScnMdl*>(getModel(0));
    info.m_pos = &getPos();
    info.m_work = &m_dataGroupNum;
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    setYakumono(new (Heaps::StageInstance) Config(&info));
    setAttackMoveGround();

    m_animFrames[0] = kingGetNumFrame(m_resFile.GetResAnmChr(0));
    m_animFrames[1] = kingGetNumFrame(m_resFile.GetResAnmChr(1));
    m_animFrames[2] = kingGetNumFrame(m_resFile.GetResAnmChr(2));
    m_jumpMotionPath = grGimmickMotionPath::create(m_statueData->m_motionPathIndex, "path_locator", "grGimmickMotionPath");
    if (m_jumpMotionPath != NULL) {
        m_jumpMotionPath->setGimmickData(m_statueData);
        addChild(m_jumpMotionPath);
        m_jumpMotionPath->startup(data, 0, static_cast<gfSceneRoot::LayerType>(0));
    }
    m_motionRatio = m_statueData->m_speeds[GmGetAdventureGameLevel()];
    grGimmick::changeNodeAnim(0, 0);
    createSoundWork(5, 1);
    createEffectWork(6);
    setGimmickSoundID(0, 0x22D6, 0);
    setGimmickSoundID(1, 0x22D7, 0);
    setBlockEffect(this, 0, 0xB, 0, Ground::getNodeIndex(0, "EnmPorkystatue_Effect04N"), Vec2f(0.0f, 0.0f), 2.0f);
    setBlockEffect(this, 1, 0xB, 0, Ground::getNodeIndex(0, "EnmPorkystatue_Effect05N"), Vec2f(0.0f, 0.0f), 2.0f);

    grAdventureMotionGroundSEData landSound = { 0x22D8, 0, 0, 0 };
    landSound.m_repeatFrame = m_statueData->m_landRepeatFrame;
    landSound.m_endFrame = m_statueData->m_landEndFrame;
    setGimmickSoundID1(2, &landSound, 0);
    grAdventureMotionGroundSEData landEffect = { 0x6B0001, 0, 0, 0 };
    landEffect.m_repeatFrame = m_statueData->m_landRepeatFrame;
    landEffect.m_nodeIndex = Ground::getNodeIndex(0, "EnmPorkystatue_Effect02N");
    landEffect.m_endFrame = m_statueData->m_landEndFrame;
    setEffectInfo(this, 2, &landEffect, Vec2f(0.0f, 0.0f), 1.0f);
    grAdventureMotionGroundSEData jumpSound = { 0x22D9, 0, 0, 0 };
    jumpSound.m_repeatFrame = m_statueData->m_jumpRepeatFrame;
    setGimmickSoundID1(3, &jumpSound, 0);
    grAdventureMotionGroundSEData jumpEffect = { 0x6B0004, 0, 0, 0 };
    jumpEffect.m_repeatFrame = m_statueData->m_jumpRepeatFrame;
    setEffectInfo(this, 3, &jumpEffect, Vec2f(50.0f, -10.0f), 1.0f);
    grAdventureMotionGroundSEData attackSound = { 0x22DA, 0, 0, 0 };
    attackSound.m_repeatFrame = m_statueData->m_attackRepeatFrame;
    setGimmickSoundID1(4, &attackSound, 0);
    grAdventureMotionGroundSEData attackEffect = { 7, 0, 0, 0 };
    attackEffect.m_repeatFrame = m_statueData->m_attackRepeatFrame;
    attackEffect.m_nodeIndex = Ground::getNodeIndex(0, "EnmPorkystatue_Effect04N");
    setEffectInfo(this, 4, &attackEffect, Vec2f(0.0f, 0.0f), 1.5f);
    grAdventureMotionGroundSEData attackEffect2 = { 7, 0, 0, 0 };
    attackEffect2.m_repeatFrame = m_statueData->m_attackRepeatFrame;
    attackEffect2.m_nodeIndex = Ground::getNodeIndex(0, "EnmPorkystatue_Effect05N");
    setEffectInfo(this, 5, &attackEffect2, Vec2f(0.0f, 0.0f), 1.5f);

    grYakumono::setTeamYakumono(0x11, -1);
    getYakumono()->setLr(1.0f);
    startGimmickSE(2);
    startGimmickEffect(2);
}
#pragma dont_inline reset

void grAdventurKingStatue::update(float deltaFrame) {
    grAdventureMoveAttackGround::update(deltaFrame);
    switch (m_state) {
    case 0: {
        float frame = m_frame - (u32)m_frame / m_animFrames[0] * m_animFrames[0];
        if (frame < m_motionRatio) {
            startGimmickSE(0);
            startGimmickEffect(0);
        }
        if (frame >= m_animFrames[0] / 2 && frame < m_animFrames[0] / 2 + m_motionRatio) {
            startGimmickSE(1);
            startGimmickEffect(1);
        }
        if (m_gimmickMotionPath->isMoveEnd()) {
            grGimmick::changeNodeAnim(1, 0);
            m_state = 1;
            m_frame = 0.0f;
            startGimmickSE(3);
            startGimmickEffect(3);
            m_motionRatio = 1.0f;
            grYakumono::disableAttack(0);
            grKingStatueAttackData attackData = *reinterpret_cast<grKingStatueAttackData*>(&m_statueData->m_attackData);
            attackData.m_nodeIndex = getNodeIndex(0, "EnmPorkystatue_Effect02N");
            attackData.m_size = 20.0f;
            setBodyAttack(reinterpret_cast<grGimmick::AttackData*>(&attackData), static_cast<soCollisionAttackData::LrCheck>(0), true, 0.0f);
        }
        break;
    }
    case 1:
        if (m_frame >= m_statueData->m_waitFrame) {
            grGimmick::changeNodeAnim(2, 0);
            m_state = 2;
            m_frame = 0.0f;
            m_gimmickMotionPath = m_jumpMotionPath;
            startGimmickSE(4);
            startGimmickEffect(4);
            startGimmickEffect(5);
            setAttackMoveGround();
        }
        break;
    case 2:
        if (m_frame >= m_animFrames[2]) {
            Vec3f pos = getPos();
            fn_8009D2DC()->reqQuake(cmQuake::Amplitude_XL, &pos);
            grGimmick::changeNodeAnim(0, 0);
            m_state = 3;
            m_frame = 0.0f;
            m_gimmickMotionPath->startMove();
            m_motionRatio = m_statueData->m_speeds[GmGetAdventureGameLevel()];
        }
        break;
    case 3: {
        float frame = m_frame - (u32)m_frame / m_animFrames[0] * m_animFrames[0];
        if (frame < m_motionRatio) {
            startGimmickSE(0);
            startGimmickEffect(0);
        }
        if (frame >= m_animFrames[0] / 2 && frame < m_animFrames[0] / 2 + m_motionRatio) {
            startGimmickSE(1);
            startGimmickEffect(1);
        }
        break;
    }
    }
    m_frame += m_statueData->m_speeds[GmGetAdventureGameLevel()];
}

void grAdventurKingStatue::setAttackMoveGround() {
    grGimmick::AttackDetails details;
    details.m_targetCategory = 0x3FF;
    details.m_unk1 = 0;
    details.m_targetSituationODD = 0;
    details.m_lrCheck = static_cast<soCollisionAttackData::LrCheck>(0);
    details.m_hitStopFrame = 1.0f;
    grYakumono::disableAttack(0);
    m_statueData->m_attackData.m_nodeIndex = getNodeIndex(0, "EnmPorkystatue_Effect03N");
    details.m_lrCheck = static_cast<soCollisionAttackData::LrCheck>(3);
    details.m_targetSituationODD = 1;
    grYakumono::setAttackGimmick(0, 0, m_statueData->m_attackData.m_nodeIndex, &m_statueData->m_attackData, &details);
}

void grAdventurKingStatue::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    clearAttackerInfo();
    grYakumono::onDamage(index, damage, attackerInfo);
}
