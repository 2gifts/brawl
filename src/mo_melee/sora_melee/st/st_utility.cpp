// The collision attribute table fills the two set-off bits of an attack record one at a time.
#define SO_COLLISION_ATTACK_DATA_SETOFF_BITS
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_raycheck.h>
#include <mt/mt_coll2d.h>
#include <st/st_collision_attr_param.h>
#include <st/st_data_container.h>
#include <st/st_utility.h>
#include <types.h>
#include <memory.h>

// TODO: clean up - the two raycheck members are called through their main.dol stand-in names (grCollisionRaycheck::raycheck and
// ::raycheck1 sit at 0x80138348 and 0x8013848C, which have no names in the symbol map), and the ray is a local view with the same
// layout as clRay2D (its constructor stays out of line in the header; here the original inlines it).
struct stRayView {
    Vec2f m_pos;
    Vec2f m_vec;
    stRayView(const Vec2f& pos, const Vec2f& vec) : m_pos(pos), m_vec(vec) { }
};
extern "C" {
bool raycheck__19grCollisionRaycheckFPC7clRay2D(grCollisionRaycheck* check, stRayView* ray);
bool fn_8013848C(grCollisionRaycheck* check, stRayView* ray, grCollision* collision);
}

// Builds the ray from a start and a vector (planar part only) and casts it, against one collision or against all enabled ones.
static inline bool castRay(grCollisionRaycheck& check, Vec3f* pos, Vec3f* dir, bool unk41, grCollision* collision, bool unk40, u8 targetMask) {
    Vec2f vec;
    vec.m_x = dir->m_x;
    vec.m_y = dir->m_y;
    Vec2f start;
    start.m_x = pos->m_x;
    start.m_y = pos->m_y;
    stRayView ray(start, vec);
    check.m_unk12 = targetMask;
    check.m_unk40 = unk40;
    check.m_unk41 = unk41;
    if (collision != NULL) {
        return fn_8013848C(&check, &ray, collision);
    }
    return raycheck__19grCollisionRaycheckFPC7clRay2D(&check, &ray);
}

bool stRayCheck(Vec3f* pos, Vec3f* dir, bool unk41, grCollision* collision, bool unk40, u8 targetMask) {
    grCollisionRaycheck check;
    return castRay(check, pos, dir, unk41, collision, unk40, targetMask);
}

bool stRayCheck(Vec3f* pos, Vec3f* dir, Vec3f* outHitPos, Vec3f* outCollNormalVec, bool unk41, grCollision* collision, bool unk40, u8 targetMask) {
    grCollisionRaycheck check;
    bool hit = castRay(check, pos, dir, unk41, collision, unk40, targetMask);
    if (hit) {
        float outHitPosY = check.m_hitPos.m_y;
        float outHitPosX = check.m_hitPos.m_x;
        outHitPos->m_x = outHitPosX;
        outHitPos->m_y = outHitPosY;
        outHitPos->m_z = 0.0f;
        float outCollNormalVecY = check.m_hitNormal.m_y;
        float outCollNormalVecX = check.m_hitNormal.m_x;
        outCollNormalVec->m_x = outCollNormalVecX;
        outCollNormalVec->m_y = outCollNormalVecY;
        outCollNormalVec->m_z = 0.0f;
    }
    return hit;
}

bool stRayCheck(Vec3f* pos, Vec3f* dir, int* lineId, Vec3f* outHitPos, Vec3f* outCollNormalVec, bool unk41, bool unk40, u8 targetMask) {
    grCollisionRaycheck check;
    bool hit = castRay(check, pos, dir, unk41, NULL, unk40, targetMask);
    if (hit) {
        *lineId = check.m_unk3C;
        float outHitPosY = check.m_hitPos.m_y;
        float outHitPosX = check.m_hitPos.m_x;
        outHitPos->m_x = outHitPosX;
        outHitPos->m_y = outHitPosY;
        outHitPos->m_z = 0.0f;
        float outCollNormalVecY = check.m_hitNormal.m_y;
        float outCollNormalVecX = check.m_hitNormal.m_x;
        outCollNormalVec->m_x = outCollNormalVecX;
        outCollNormalVec->m_y = outCollNormalVecY;
        outCollNormalVec->m_z = 0.0f;
    }
    return hit;
}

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
