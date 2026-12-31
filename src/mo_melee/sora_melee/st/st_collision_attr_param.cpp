// The collision attribute table fills the two set-off bits of an attack record one at a time.
#define SO_COLLISION_ATTACK_DATA_SETOFF_BITS
// The empty constructor of the damage floor record is defined here.
#define ST_COLLISION_ATTR_PARAM_IMPL
#include <st/st_collision_attr_param.h>
#include <st/st_data_container.h>
#include <types.h>
#include <memory.h>

// The collision attributes of a stage (the "SCLA" block of its data) and the stage's damage floors. This is its own
// translation unit after the ray checks of st_utility.cpp: its constants start a new 8-aligned pool (the second 0.0f of
// setSoCollisionAttackData is not merged with the ray checks' one) and the tag string is its only data.

// Whether a container holds the block with the given tag.
static inline bool isBlock(stDataContainer* container, const char* magic) {
    return container->m_filedata->m_MAGIC == *reinterpret_cast<const u32*>(magic);
}

stCollisionAttrParam::stCollisionAttrParam() : m_container(NULL), m_attackData(NULL), m_attackRate(1) { }

stCollisionAttrParam::~stCollisionAttrParam() {
    if (m_container != NULL) {
        delete m_container;
    }
    m_container = NULL;
    if (m_attackData != NULL) {
        delete[] m_attackData;
    }
    m_attackData = NULL;
}

stCollisionAttrParamSet* stCollisionAttrParam::getCollisionAttrParamSet(int materialType) {
    if (m_container != NULL && isBlock(m_container, "SCLA")) {
        for (u32 i = 0; i < m_container->m_filedata->m_numFiles; i++) {
            stCollisionAttrParamSet* set = reinterpret_cast<stCollisionAttrParamSet*>(m_container->getData(i));
            if (set->m_materialType == materialType) {
                return set;
            }
        }
    }
    return NULL;
}

bool stCollisionAttrParam::getCollisionAttackData(u32 index, soCollisionAttackData* attackData, int* teamNo) {
    if (index == 0) {
        return false;
    }
    for (int i = 0; i < 3; i++) {
        if (index == m_attackData[i].m_index) {
            m_attackData[i].m_attackData.m_power = m_attackRate * m_attackData[i].m_attackData.m_damage;
            setSoCollisionAttackData(&m_attackData[i], attackData);
            *teamNo = m_attackData[i].m_teamNo;
            return true;
        }
    }
    return false;
}

void stCollisionAttrParam::setSoCollisionAttackData(grGimmickDamageFloor* damageFloor, soCollisionAttackData* attackData) {
    grGimmick::AttackData* src = &damageFloor->m_attackData;
    attackData->m_power = src->m_power;
    attackData->m_offsetPos.m_x = src->m_offsetPos.m_x;
    attackData->m_offsetPos.m_y = src->m_offsetPos.m_y;
    attackData->m_offsetPos.m_z = src->m_offsetPos.m_z;
    attackData->m_size = src->m_size;
    attackData->m_vector = soCollisionAttackData::Vec_None;
    attackData->m_reactionEffect = src->m_reactionEffect;
    attackData->m_reactionFix = src->m_reactionFix;
    attackData->m_reactionAdd = src->m_reactionAdd;
    attackData->m_nodeIndex = 0;
    attackData->m_targetCategory = 0x3FF;
    attackData->m_targetSituation = src->m_targetSituationAir ? soCollision::SITUATION_MASK_AIR : 0;
    attackData->m_targetLr = 0;
    attackData->m_targetPart = 0xF;
    attackData->m_attribute = src->m_attribute;
    attackData->m_soundLevel = src->m_soundLevel;
    attackData->m_soundAttribute = src->m_soundAttribute;
    attackData->m_setOffOn = src->m_isSetOffOn;
    attackData->m_setOffThru = src->m_noSetOffThru;
    attackData->m_noScale = src->m_noScale;
    attackData->m_isShieldable = 1;
    attackData->m_isReflectable = 0;
    attackData->m_isAbsorbable = 0;
    attackData->m_subShield = 1;
    attackData->m_serialHitFrame = src->m_serialHitFrame;
    attackData->m_slipChance = 0.0f;
    attackData->m_hitStopFrame = 1.0f;
    attackData->m_hitStopDelay = 1.0f;
    attackData->m_isDirect = 0;
    attackData->m_isInvalidInvincible = 0;
    attackData->m_isInvalidXlu = 0;
    attackData->m_lrCheck = 0;
    attackData->m_isCatch = 0;
    attackData->m_noTeam = 0;
    attackData->m_noHitStop = 0;
    attackData->m_noEffect = 0;
    attackData->m_noTransaction = 0;
    attackData->m_region = 0;
    attackData->m_shapeType = 0;
}

void stCollisionAttrParam::setCollisionAttrParamSet(stDataContainerData* data) {
    if (data != NULL) {
        if (m_container != NULL) {
            delete m_container;
            m_container = NULL;
        }
        m_container = stDataMultiContainer::create(data, Heaps::StageInstance);
    }
}

grGimmickDamageFloor::grGimmickDamageFloor() { }

void stCollisionAttrParam::setCollisionAttackData(grGimmickDamageFloor* attackData) {
    if (m_attackData == NULL) {
        m_attackData = new (Heaps::StageInstance) grGimmickDamageFloor[3];
        memset(m_attackData, 0, sizeof(grGimmickDamageFloor) * 3);
        m_attackData[0].m_index = 1;
        m_attackData[1].m_index = 2;
        m_attackData[2].m_index = 3;
    }
    int slot;
    bool found;
    for (int i = 0; i < 3; i++) {
        if (attackData->m_index == m_attackData[i].m_index) {
            slot = i;
            found = true;
            goto done;
        }
    }
    found = false;
done:
    if (found == true) {
        grGimmickDamageFloor* dst = &m_attackData[slot];
        __memcpy(dst, attackData, 0x5c);
        dst->m_index = attackData->m_index;
        dst->m_teamNo = attackData->m_teamNo;
    }
}
