#include <gf/gf_model.h>
#include <mt/mt_prng.h>
#include <sora_adv_stage/gr_adventure_block_mng.h>
#include <sora_adv_stage/gr_gimmick_block.h>

grGimmickBlock* grGimmickBlock::create(int mdlIndex, const char* taskName) {
    grGimmickBlock* ground = new (Heaps::StageInstance) grGimmickBlock(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grGimmickBlock::grGimmickBlock(const char* taskName) : grGimmick(taskName) {
    unk14C = 0;
    m_isBroken = 0;
    m_hp = 0.0f;
    m_blockData = NULL;
    m_blockMng = NULL;
}

grGimmickBlock::~grGimmickBlock() { }

// HYPOTHESIS: the block record: a byte that selects the break sounds, four sound/effect ids and the durability. Only the
// bytes startup reads are placed.
struct grGimmickBlockData {
    u8 unk0[0x24];
    u8 m_durability; // 0x24
    u8 unk25[0xA];
    u8 m_soundKind;  // 0x2F
    int m_soundId0;  // 0x30
    int m_soundId1;  // 0x34
    int m_effectId0; // 0x38
    int m_effectId1; // 0x3C
};

// BYTES: HYPOTHESIS names; inline resource accessors of the block (a slot is left unused for an id of 0 or less). They are NOT static: the
// effect one keeps its "effect_locator" literal in a weak @STRING group, which MWCC puts at the very end of the unit's .data
// (a static helper puts the literal in front of the statics). TODO(link): that group is lbl_40_data_6380 in symbols.txt and
// grAdventureMine, grGimmickBlockSympathetic, grAdventureAttackSwitchOnce and others read it by that name; the test link
// matches in every section but leaves those relocations as a reference to the undefined symbol lbl_40_data_6380. A flip needs
// 0x6380 renamed to the weak symbol this unit defines (@STRING@setBlockEffect__FP9grGimmickii5Vec2f) and those readers
// changed in step.
inline void setBlockSoundEffect(grGimmick* gimmick, int index, int soundId, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    if (soundId > 0) {
        gimmick->m_soundEffects[index].m_id = soundId;
        gimmick->m_soundEffects[index].m_repeatFrame = 0;
        gimmick->m_soundEffects[index].m_nodeIndex = 0;
        gimmick->m_soundEffects[index].m_endFrame = 0;
        gimmick->m_soundEffects[index].m_offsetPos = offset;
    }
}

inline void setBlockEffect(grGimmick* gimmick, int index, int effectId, Vec2f offset = Vec2f(0.0f, 0.0f)) {
    if (effectId > 0) {
        gimmick->m_effects[index].m_id = effectId;
        gimmick->m_effects[index].m_repeatFrame = 0;
        gimmick->m_effects[index].m_nodeIndex = gimmick->getNodeIndex(0, "effect_locator");
        gimmick->m_effects[index].m_endFrame = 0;
        gimmick->m_effects[index].m_offsetPos = offset;
        gimmick->m_effects[index].m_scale = 1.0f;
    }
}

void grGimmickBlock::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    m_blockData = m_gimmickData;
    if (m_blockData != NULL) {
        if (m_modelAnims != NULL) {
            m_modelAnims[0]->unbindNodeAnim(m_sceneModels[0]);
        }
        makeCalcuCallback(1, Heaps::StageInstance);
        setCalcuCallbackRoot(1);
        createSoundWork(2, 1);
        createEffectWork(2);
        float choice = randf();
        grGimmickBlockData* blockData = static_cast<grGimmickBlockData*>(m_blockData);
        if (blockData->m_soundId0 > 0) {
            setBlockSoundEffect(this, 0, blockData->m_soundId0);
        } else if (blockData->m_soundKind == 0) {
            if (choice < 0.5f) {
                setBlockSoundEffect(this, 0, 0x2263);
            } else {
                setBlockSoundEffect(this, 0, 0x2264);
            }
        } else if (blockData->m_soundKind == 1) {
            if (choice < 0.333f) {
                setBlockSoundEffect(this, 0, 0x2265);
            } else if (randf() < 0.666f) {
                setBlockSoundEffect(this, 0, 0x2266);
            } else {
                setBlockSoundEffect(this, 0, 0x2267);
            }
        } else if (blockData->m_soundKind == 2) {
            setBlockSoundEffect(this, 0, 0x2275);
        }
        setBlockSoundEffect(this, 1, static_cast<grGimmickBlockData*>(m_blockData)->m_soundId1);
        if (static_cast<grGimmickBlockData*>(m_blockData)->m_effectId0 > 0) {
            setBlockEffect(this, 0, static_cast<grGimmickBlockData*>(m_blockData)->m_effectId0);
        } else {
            setBlockEffect(this, 0, 0x0103001A);
        }
        setBlockEffect(this, 1, static_cast<grGimmickBlockData*>(m_blockData)->m_effectId1);
        m_hp = static_cast<grGimmickBlockData*>(m_blockData)->m_durability;
    }
}

void grGimmickBlock::update(float deltaFrame) {
    m_hasUpdatedG3dCalcWorld = true;
}

void grGimmickBlock::requestBreak(float damage) {
    if (!m_isBroken) {
        m_hp -= 20.0f * damage;
        if (m_hp <= 0.0f) {
            breakBlock();
            startGimmickSE(0);
            startGimmickEffect(0);
        } else {
            startGimmickSE(1);
            startGimmickEffect(1);
        }
    }
}

void grGimmickBlock::breakBlock() {
    setVisibility(0);
    setEnableCollisionStatus(false);
    m_isBroken = 1;
}

void grGimmickBlock::invalidatedByCameraClipping() { }

void grGimmickBlock::dbDispInvalidatedByCameraClippingSphere() { }

void grGimmickBlock::receiveCollMsg_Attack(grCollStatus* collStatus, grCollisionJoint* collisionJoint) {
    requestBreak(50.0f);
    m_blockMng->messageBreak(this);
}
