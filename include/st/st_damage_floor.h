#pragma once

// The attack of a damaging floor (Stage::setStageAttackData), moved here from st_collision_attr_param.h.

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
