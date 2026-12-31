#pragma once

// Local BrawlHeaders shadow (supersedes include/Brawl/Include/st/st_collision_attr_param.h): adds
// stCollisionAttrParam, the stage's collision-attribute table at Stage + 0xF8 (sora_melee 0x227ED8-0x2283F0).

#include <StaticAssert.h>
#include <gr/gr_yakumono.h>
#include <types.h>

struct grGimmickDamageFloor {
    grGimmick::AttackData m_attackData;
    char _88[4];
    u32 m_index;
    int m_teamNo;

#ifdef ST_COLLISION_ATTR_PARAM_IMPL
    // HYPOTHESIS: st_utility.cpp defines an empty constructor out of line (a 4-byte global function between
    // setCollisionAttrParamSet and setCollisionAttackData that the new[] of setCollisionAttackData calls); the other units
    // build the record as an aggregate, so only that unit opts in.
    grGimmickDamageFloor();
#endif
#ifndef MATCHING
    // Custom constructors (BrawlHeaders); the original is an aggregate like grGimmick::AttackData.
    inline grGimmickDamageFloor() {};
    inline grGimmickDamageFloor(grGimmick::AttackData* attackData, u32 index, int teamNo = -1)
    : m_attackData(*attackData), m_index(index), m_teamNo(teamNo) {
    }
#endif
};
static_assert(sizeof(grGimmickDamageFloor) == 100, "Class is wrong size!");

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
