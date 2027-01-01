#pragma once

// Local BrawlHeaders shadow (supersedes include/Brawl/Include/st/st_collision_attr_param.h): adds
// stCollisionAttrParam, the stage's collision-attribute table at Stage + 0xF8 (sora_melee 0x227ED8-0x2283F0).

#include <StaticAssert.h>
#include <types.h>

#ifndef STAGE_BEFORE_GROUND // see st/stage.h
#include <st/st_damage_floor.h>
#else
class Ground;
struct grGimmickDamageFloor;
#endif

// HYPOTHESIS: the per-material parameter set handed out by getCollisionAttrParamSet; only the down friction is
// read so far (soGroundShapeImpl).
struct stCollisionAttrParamSet {
    int m_materialType;
    float m_downFriction;
};

class stDataMultiContainer;
struct stDataContainerData;

class stCollisionAttrParam {
public:
    stDataMultiContainer* m_container;  // the GDMD (attribute) block loaded by setCollisionAttrParamSet
    grGimmickDamageFloor* m_attackData; // three damage-floor records, allocated with new[]
    u8 m_attackRate;                    // HYPOTHESIS: scales the damage of the records (loadStageAttackData)

    stCollisionAttrParam();
    ~stCollisionAttrParam();
    stCollisionAttrParamSet* getCollisionAttrParamSet(int materialType);
    // HYPOTHESIS: names. Fills an attack record from the damage-floor record of the given index (and its team).
    bool getCollisionAttackData(u32 index, soCollisionAttackData* attackData, int* teamNo);
    void setSoCollisionAttackData(grGimmickDamageFloor* damageFloor, soCollisionAttackData* attackData);
    void setCollisionAttrParamSet(stDataContainerData* data);
    void setCollisionAttackData(grGimmickDamageFloor* attackData);
};
static_assert(sizeof(stCollisionAttrParam) == 0xC, "Class is wrong size!");
