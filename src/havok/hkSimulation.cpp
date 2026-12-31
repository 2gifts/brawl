#define HK_SIMULATION_DEFER_ARRAY_ACCESS
// Havok translation unit hkSimulation.o (main.dol 0x802F0BA8-0x802F3290).
// Simulation steps and collision processing in address order:
//   0x802F0BA8    68  __ct
//   0x802F0BEC    92  __dt
//   0x802F0C48   356  integrate
//   0x802F0DAC   416  collide
//   0x802F0F4C   568  reCollideAfterStepFailure
//   0x802F1184    92  snapSimulateTimeAndGetTimeToAdvanceTo
//   0x802F11E0   248  advanceTime
//   0x802F12D8   292  stepDeltaTime
//   0x802F13FC   132  __dt
//   0x802F1480  1764  collideEntitiesBroadPhaseDiscrete
//   0x802F1B64  1104  collideInternal
//   0x802F1FB4  1544  integrateInternal
//   0x802F25BC   148  applyActions
//   0x802F2650   264  collideEntitiesDiscrete
//   0x802F2758    68  collideEntitiesNarrowPhaseDiscrete
//   0x802F279C   280  processAgentCollideDiscrete
//   0x802F28B4     8  getCollidableA
//   0x802F28BC    84  resetCollisionInformationForEntities
//   0x802F2910    12  processAgentResetCollisionInformation
//   0x802F291C  1312  processAgentsOfEntities
//   0x802F2E3C     8  getLinkedCollidable
//   0x802F2E44    36  __ct
//   0x802F2E68     8  getRotation
//   0x802F2E70     8  getRigidMotion
//   0x802F2E78     8  getTransform
//   0x802F2E80     8  getSeparatingNormal
//   0x802F2E88     8  getCollidable
//   0x802F2E90    52  setNeg4
//   0x802F2EC4     8  getCenterOfMassInWorld
//   0x802F2ECC     4  getPosition
//   0x802F2ED0    88  asin
//   0x802F2F28    48  __ct
//   0x802F2F58   228  setRotationAroundCentreOfMass
//   0x802F303C   116  setInverseMul
//   0x802F30B0    12  __ct
//   0x802F30BC    16  operator[]
//   0x802F30CC     8  getSize
//   0x802F30D4   432  reintegrateAndRecollideEntities
//   0x802F3284     4  assertThereIsNoCollisionInformationForAgent
//   0x802F3288     4  removeCollisionInformationForAgent
//   0x802F328C     4  assertThereIsNoCollisionInformationForEntities

#define HK_SIMULATION_OUTLINE_VECTOR_LENGTH
#define HK_QUATERNION_INLINE_COPY
#include <havok/hkSimulation.h>
#include <havok/hkRigidBody.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkCdPoint.h>
#include <havok/hkWorld.h>
#include <havok/hkSimulationIsland.h>
#include <havok/hkAction.h>
#include <havok/hkMath.h>
#include <math.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCollisionAgent.h>
#include <havok/hkAgentNnMachine.h>
#include <havok/hkLinkedCollidable.h>
#include <havok/hkPointerMapBase.h>
#include <havok/hkLocalArray.h>
#include <havok/hkUnionFind.h>
#include <havok/hkBroadPhase.h>
#include <havok/hkTypedBroadPhaseDispatcher.h>
#include <havok/hkCollisionFilter.h>
#include <havok/hkShape.h>
#include <havok/hkAabb.h>
#include <havok/hkSolver.h>
#include <havok/hkRigidMotionUtil.h>
#include <havok/hkConstraintSolverSetup.h>
#include <havok/hkWorldOperationUtil.h>
#include <havok/hkStepInfo.h>
#include <havok/hkWorldAgentUtil.h>
#include <havok/hkWorldOperationQueue.h>
#include <havok/hkSweptTransformUtil.h>

hkSimulation::hkSimulation(hkWorld* world) {
    m_world = world;
    m_unk10 = 0.0f;
    m_unk14 = 0.0f;
    m_unk1C = -1.0f;
    m_unk20 = 0.0001f;
    m_unk24 = 0;
    m_unk0C = 1;
}

hkSimulation::~hkSimulation() {}

// Integrates one step of physicsDeltaTime. When neither the thread stack nor the heap has room for the
// integration, the memory system is flagged and the step stops with result 1 (integrate again).
// HYPOTHESIS: the stack test (the free stack minus 16 bytes) as an hkThreadMemory query, and the meaning of
// hkMemory::unk4 (set to 1 = out of memory; collide tests it after the narrow phase).
int hkSimulation::integrate(hkReal physicsDeltaTime) {
    m_unk18 = physicsDeltaTime;
    int memUsage = m_world->getMemUsageForIntegration();
    if (memUsage > hkThreadMemory::s_instance->getAvailableStackSize() && memUsage > hkMemory::getAvailableMemory()) {
        hkMemory::getInstance().unk4 = 1;
        m_unk24 = 1;
        return 1;
    }
    hkStepInfo stepInfo(m_unk14, m_unk14 + m_unk18);
    m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
    m_world->m_collisionInput->m_stepInfo = stepInfo;
    m_world->m_maintenanceMgr->performMaintenance(m_world, stepInfo);
    integrateInternal(stepInfo);
    m_unk0C = 0;
    m_unk24 = 0;
    return 0;
}

// Collides the step integrate prepared (a failed earlier step goes through reCollideAfterStepFailure), then moves
// the step start on and runs the post-collide callbacks. Running out of memory stops with result 2.
int hkSimulation::collide() {
    if (m_unk24 != 0) {
        return reCollideAfterStepFailure();
    }
    hkStepInfo stepInfo(m_unk14, m_unk14 + m_unk18);
    collideInternal(stepInfo);
    if (hkMemory::getInstance().unk4 == 1) {
        m_unk24 = 2;
        return 2;
    }
    m_unk14 += m_unk18;
    if (m_world->m_postCollideListeners.m_size != 0) {
        HK_TIMER_BEGIN("PostCollideCB");
        hkWorldCallbackUtil::firePostCollideCallback(m_world, &stepInfo);
        HK_TIMER_END();
    }
    m_unk0C = 1;
    m_unk24 = 0;
    return 0;
}

// Collides again after a failed step: the filters are rerun over the whole world, then the failed step (after a
// failed time advance: the span from the time advanced to up to the step start) is collided.
// HYPOTHESIS: the two arguments of updateCollisionFilterOnWorld (0 and 1).
int hkSimulation::reCollideAfterStepFailure() {
    m_world->updateCollisionFilterOnWorld(0, 1);
    hkStepInfo stepInfo;
    if (m_unk24 == 3) {
        stepInfo.set(m_unk10, m_unk14);
    } else {
        stepInfo.set(m_unk14, m_unk14 + m_unk18);
    }
    collideInternal(stepInfo);
    if (hkMemory::getInstance().unk4 == 1) {
        HK_TIMER_END();
        return m_unk24;
    }
    if (m_unk24 == 2) {
        m_unk14 += m_unk18;
        if (m_world->m_postCollideListeners.m_size != 0) {
            HK_TIMER_BEGIN("PostCollideCB");
            hkWorldCallbackUtil::firePostCollideCallback(m_world, &stepInfo);
            HK_TIMER_END();
        }
        m_unk0C = 1;
    }
    m_unk24 = 0;
    return 0;
}

// Snaps the frame end (m_unk1C, -1 when none is set) to the current time when they are within m_unk20, then
// returns the time to advance to: the current time, or the frame end when that comes first.
hkReal hkSimulation::snapSimulateTimeAndGetTimeToAdvanceTo() {
    if (-1.0f != m_unk1C) {
        hkReal diff = m_unk1C - m_unk14;
        hkReal ad = fabs(diff);
        if (ad < m_unk20) {
            m_unk1C = m_unk14;
        }
    }
    if (m_unk1C == -1.0f) {
        return m_unk14;
    }
    if (m_unk14 < m_unk1C) {
        return m_unk14;
    }
    return m_unk1C;
}

// Advances the time to the snapped step end; once it reaches the frame marker at 0x1C the post-simulation
// callbacks run.
int hkSimulation::advanceTime() {
    m_unk10 = snapSimulateTimeAndGetTimeToAdvanceTo();
    if (m_unk10 >= m_unk1C) {
        if (m_world->m_postSimulationListeners.m_size != 0) {
            HK_TIMER_BEGIN("PostSimulateCb");
            hkWorldCallbackUtil::firePostSimulationCallback(m_world);
            HK_TIMER_END();
        }
    }
    m_unk24 = 0;
    return 0;
}

// One simulation step: integrate and collide inside the "Simulate" timer, then advance the time. Each part runs
// only in the step states that need it (m_unk24 is the previous step's result).
// HYPOTHESIS: the meaning of the state values (0 = done, 1 = integrate pending, 2 = collide pending, 3 = advance
// pending), inferred from which parts each value runs.
int hkSimulation::stepDeltaTime(hkReal physicsDeltaTime) {
    {
        HK_TIME_CODE_BLOCK("Simulate");
        if (m_unk24 == 0 || m_unk24 == 1) {
            integrate(physicsDeltaTime);
        }
        if (m_unk24 == 0 || m_unk24 == 2) {
            collide();
        }
    }
    if (m_unk24 == 0 || m_unk24 == 3) {
        advanceTime();
    }
    return m_unk24;
}

// The broad phase for a batch of entities: their aabbs (grown by half the collision tolerance) go into the broad
// phase in one update; the pairs that stopped overlapping lose their agents and the new pairs get agents, unless
// the heap may not hold the new agents (then the memory system is flagged and nothing is added).
void hkSimulation::collideEntitiesBroadPhaseDiscrete(hkEntity** entities, int numEntities, hkWorld* world) {
    HK_TIMER_BEGIN_LIST("BroadPhase", "InitMem");
    hkLocalArray<hkBroadPhaseHandlePair> newPairs(world->m_unk2E8);
    hkLocalArray<hkBroadPhaseHandlePair> delPairs(world->m_unk2E8);
    {
        hkAabb* aabbs = (hkAabb*)hkThreadMemory::s_instance->allocateStack(numEntities * sizeof(hkAabb));
        hkBroadPhaseHandle** handles =
            (hkBroadPhaseHandle**)hkThreadMemory::s_instance->allocateStack(numEntities * sizeof(hkBroadPhaseHandle*));
        hkSimdReal tolerance = hkSimdReal(0.5f) * hkSimdReal(world->m_collisionInput->unk8);
        HK_TIMER_SPLIT_LIST_DECL("CalcAabbs");
        {
            // BYTES: the target walks the three arrays with pointers and counts down (an indexed loop gives
            // lwzx/stwx and a counter that goes up)
            hkAabb* aabb = aabbs;
            hkBroadPhaseHandle** handle = handles;
            for (int i = numEntities - 1; i >= 0; i--) {
                hkEntity* entity = *entities;
                *handle = &entity->m_collidable.m_broadPhaseHandle;
                // HYPOTHESIS: the collidable's motion field points at the entity's transform (as in addEntityBP)
                entity->m_collidable.m_shape->getAabb(*(const hkTransform*)entity->m_collidable.m_motion, tolerance,
                                                      *aabb);
                aabb++;
                handle++;
                entities++;
            }
        }
        HK_TIMER_SPLIT_LIST("3AxisSweep");
        world->m_broadPhase->updateAabbs(handles, aabbs, numEntities, newPairs, delPairs);
        hkThreadMemory::s_instance->deallocateStack(handles);
        hkThreadMemory::s_instance->deallocateStack(aabbs);
    }
    if (newPairs.hkArrayBase::getSize() + delPairs.hkArrayBase::getSize() > 0) {
        HK_TIMER_SPLIT_LIST("RemoveDup");
        hkTypedBroadPhaseDispatcher::removeDuplicates(newPairs, delPairs);
        HK_TIMER_SPLIT_LIST("RemoveAgt");
        world->m_broadPhaseDispatcher->removePairs(delPairs.begin(), delPairs.hkArrayBase::getSize());
        // HYPOTHESIS: 0x280 as the heap needed per new pair. BYTES: the target keeps the constant in a register
        int available = hkMemory::getAvailableMemory();
        int bytesPerPair = 0x280;
        if (newPairs.hkArrayBase::getSize() * bytesPerPair > available) {
            hkMemory::getInstance().unk4 = 1;
            HK_TIMER_END_LIST();
            return;
        }
        HK_TIMER_SPLIT_LIST("AddAgt");
        world->m_broadPhaseDispatcher->addPairs(newPairs.begin(), newPairs.hkArrayBase::getSize(),
                                                world->m_collisionFilter);
    }
    HK_TIMER_END_LIST();
}

// The narrow phase of one island: every agent entry of the island's track runs with the default quality settings.
// BYTES: an inline function; its timer literals are its own weak objects ("TtNarrowPhase" in .data, "Et" in .sdata,
// see hkTimeFunctionHelper in hkMonitorStream.h). HYPOTHESIS: the name, and the table entry 1 for the quality
// pointer (as processAgentCollideDiscrete does).
inline void collideIslandNarrowPhaseDiscrete(hkSimulationIsland* island, hkProcessCollisionInput& input) {
    HK_TIMER_BEGIN("NarrowPhase");
    input.m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[1];
    input.m_createPredictiveAgents = false;
    hkAgentNnMachine_ProcessTrack(island, island->m_agentTrack, input);
    HK_TIMER_END();
}

// Collides one step: the step goes into the world and its collision input, then the broad phase runs over every
// active island and after it the narrow phase, each with the world's critical operations locked. Islands get their
// post-collide callbacks after their narrow phase. Running the heap dry stops the step.
void hkSimulation::collideInternal(const hkStepInfo& stepInfo) {
    HK_TIME_CODE_BLOCK("Collide");
    m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
    m_world->m_collisionInput->m_stepInfo = stepInfo;
    hkSolverInfo& solverInfo = m_world->m_dynamicsStepInfo.m_solverInfo;
    solverInfo.m_unk124 = stepInfo.m_deltaTime * solverInfo.m_unk138;
    solverInfo.m_unk128 = stepInfo.m_invDeltaTime * solverInfo.m_unk12C;
    m_world->m_lockCount++;
    for (int i = 0; i < m_world->m_unk28.m_size; i++) {
        hkArray<hkEntity*>& entities = ((hkSimulationIsland**)m_world->m_unk28.m_data)[i]->m_entities;
        collideEntitiesBroadPhaseDiscrete(entities.begin(), entities.hkArrayBase::getSize(), m_world);
        if (hkMemory::getInstance().unk4 == 1) {
            m_world->unlockAndAttemptToExecutePendingOperations();
            return;
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();

    m_world->m_lockCount++;
    for (int i = 0; i < m_world->m_unk28.m_size; i++) {
        hkSimulationIsland* island = ((hkSimulationIsland**)m_world->m_unk28.m_data)[i];
        collideIslandNarrowPhaseDiscrete(island, *m_world->m_collisionInput);
        if (hkMemory::getInstance().unk4 == 1) {
            m_world->unlockAndAttemptToExecutePendingOperations();
            return;
        }
        if (m_world->m_islandPostCollideListeners.m_size != 0) {
            HK_TIMER_BEGIN("IslandPostCollideCb");
            hkWorldCallbackUtil::fireIslandPostCollideCallback(m_world, island, (void*)&stepInfo);
            HK_TIMER_END();
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();
}

// Integrates one island: through the constraint solver when it has constraints, otherwise its motions are stepped
// on their own with gravity over the step.
// BYTES: an inline function; its timer literals are its own weak objects ("TtSingleObj" in .data, "Et" in .sdata).
// HYPOTHESIS: the name; the motion offset is hkEntity::m_motion.
inline void integrateIsland(hkSimulationIsland* island, hkWorldDynamicsStepInfo& info,
                            hkSolverStepValues& values) {
    if (island->m_constraintInfo.m_sizeOfJacobians == 0) {
        HK_TIMER_BEGIN("SingleObj");
        hkRigidMotionUtil::hkRigidMotionUtilApplyForcesAndStep(info.m_stepInfo, info.m_solverInfo.m_unk20,
                                                               island->m_entities.begin(),
                                                               island->m_entities.hkArrayBase::getSize(), 0xA0);
        HK_TIMER_END();
    } else {
        hkConstraintSolverSetup::solve(info.m_stepInfo, info.m_solverInfo, values, island,
                                       island->m_entities.begin(), island->m_entities.hkArrayBase::getSize());
    }
}

// Integrates one step: the step goes into the world and the solver's per-step values are derived from it, the
// actions run, then every active island is integrated (through the constraint solver when it has constraints) and
// gets its post-integrate callbacks; the world's post-integrate callbacks run last.
// HYPOTHESIS: what the world's 0x80 counter means (it is lowered around applyActions).
void hkSimulation::integrateInternal(const hkStepInfo& stepInfo) {
    HK_TIMER_BEGIN_LIST("Integrate", "Init");
    m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
    hkSolverInfo& solverInfo = m_world->m_dynamicsStepInfo.m_solverInfo;
    solverInfo.m_unk124 = stepInfo.m_deltaTime * solverInfo.m_unk138;
    solverInfo.m_unk128 = stepInfo.m_invDeltaTime * solverInfo.m_unk12C;
    solverInfo.m_unk10.setMul4(solverInfo.m_unk124, m_world->m_gravity);
    solverInfo.m_unk20.setMul4(stepInfo.m_deltaTime, m_world->m_gravity);
    hkSolver::hkSolveUpload();
    hkWorldOperationUtil::cleanupDirtyIslands(m_world);

    m_world->m_lockCount++;
    m_world->m_unk80--;
    HK_TIMER_SPLIT_LIST("Actions");
    applyActions();
    m_world->m_unk80++;
    m_world->unlockAndAttemptToExecutePendingOperations();

    m_world->m_lockCount++;
    hkSolverStepValues values;
    {
        hkSolverInfo& si = m_world->m_dynamicsStepInfo.m_solverInfo;
        // MATCH-ONLY: declared in reverse for the register order.
        hkReal invDeltaTime;
        hkReal deltaTime;
        deltaTime = stepInfo.m_deltaTime;
        invDeltaTime = stepInfo.m_invDeltaTime;
        values.m_unk00 = si.m_unk124;
        values.m_unk04 = si.m_unk124 * si.m_unk130;
        values.m_unk08 = si.m_unk128;
        values.m_unk14 = si.m_unk138;
        values.m_unk18 = si.m_unk138 * si.m_unk134;
        values.m_unk38 = si.m_unk04;
        values.m_unk3C = si.m_unk08;
        values.m_unk1C = si.m_unk54 * si.m_unk128;
        values.m_unk20 = si.m_unk08;
        values.m_unk24 = si.m_unk5C * si.m_unk128;
        values.m_deltaTime = deltaTime;
        values.m_invDeltaTime = invDeltaTime;
    }
    HK_TIMER_SPLIT_LIST_DECL("Integrate");
    for (int i = m_world->m_unk28.m_size - 1; i >= 0; i--) {
        hkSimulationIsland* island = ((hkSimulationIsland**)m_world->m_unk28.m_data)[i];
        integrateIsland(island, m_world->m_dynamicsStepInfo, values);
        if (m_world->m_islandPostIntegrateListeners.m_size != 0) {
            HK_TIMER_SPLIT_LIST("PostIntegrateCb");
            hkWorldCallbackUtil::fireIslandPostIntegrateCallback(m_world, island, (void*)&stepInfo);
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();

    if (m_world->m_postIntegrateListeners.m_size != 0) {
        HK_TIMER_BEGIN("PostIntegrateCb");
        hkWorldCallbackUtil::firePostIntegrateCallback(m_world, (void*)&stepInfo);
        HK_TIMER_END();
    }
    HK_TIMER_END_LIST();
}

// Lets every action of every active island act for this step.
// HYPOTHESIS: world +0x28 holds the active islands.
void hkSimulation::applyActions() {
    for (int i = 0; i < m_world->m_unk28.m_size; i++) {
        hkSimulationIsland* island = ((hkSimulationIsland**)m_world->m_unk28.m_data)[i];
        hkArray<hkAction*>& actions = island->m_actions;
        for (int j = 0; j < actions.hkArrayBase::getSize(); j++) {
            actions[j]->applyAction(m_world->m_dynamicsStepInfo.m_stepInfo);
        }
    }
}

// Collides the entities over the given step: the step goes into the world's collision input, then the broad phase
// and the narrow phase run with the world's critical operations locked. The step is written into the input again
// from a local copy at the end.
// HYPOTHESIS: why it is written again (something in between, e.g. a pending operation run by the unlock, may change
// the input's step).
void hkSimulation::collideEntitiesDiscrete(hkEntity** entities, int numEntities, hkWorld* world,
                                           const hkStepInfo& stepInfo, int mode) {
    hkProcessCollisionInput* input = world->m_collisionInput;
    hkStepInfo savedStepInfo = stepInfo;
    input->m_stepInfo = stepInfo;
    world->m_lockCount++;
    collideEntitiesBroadPhaseDiscrete(entities, numEntities, world);
    collideEntitiesNarrowPhaseDiscrete(entities, numEntities, *input, mode);
    world->unlockAndAttemptToExecutePendingOperations();
    input->m_stepInfo = savedStepInfo;
}

void hkSimulation::collideEntitiesNarrowPhaseDiscrete(hkEntity** entities, int numEntities,
                                                      hkProcessCollisionInput& input, int mode) {
    processAgentsOfEntities(entities, numEntities, input, &hkSimulation::processAgentCollideDiscrete, mode);
}

// Runs one agent entry for the step and hands its new contact points to the entry's contact manager. The input
// takes the pair's quality settings first; when the step ran the heap dry the memory system is flagged and the
// points are dropped.
// HYPOTHESIS: the fixed table entry 1 for the input's quality pointer (as the asm does it).
void hkSimulation::processAgentCollideDiscrete(hkAgentNnEntry* entry, hkProcessCollisionInput& input,
                                               hkProcessCollisionOutput& output) {
    output.reset();
    input.m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[1];
    input.m_createPredictiveAgents = input.m_dispatcher->m_collisionQualityInfo[entry->m_collisionQualityIndex].unk10;
    hkAgentNnMachine_ProcessAgent(entry, input, output);
    if (hkMemory::getAvailableMemory() == 0) {
        hkMemory::getInstance().unk4 = 1;
    }
    if (hkMemory::getInstance().unk4 != 1) {
        if (output.isEmpty() == false) {
            entry->m_contactMgr->processContact(*entry->m_collidable[0], *entry->m_collidable[1], input, output);
        }
    }
}

hkLinkedCollidable* hkAgentNnEntry::getCollidableA() {
    return m_collidable[0];
}

void hkSimulation::resetCollisionInformationForEntities(hkEntity** entities, int numEntities, hkWorld* world,
                                                        hkBool flag) {
    // HYPOTHESIS: the flag's meaning; a set flag skips the reset (hkWorldOperationUtil::removeEntityBP passes true)
    if (flag) {
        return;
    }
    processAgentsOfEntities(entities, numEntities, *world->m_collisionInput,
                            &hkSimulation::processAgentResetCollisionInformation, 0);
}

void hkSimulation::processAgentResetCollisionInformation(hkAgentNnEntry* entry, hkProcessCollisionInput& input,
                                                         hkProcessCollisionOutput& output) {
    hkAgentNnMachine_InvalidateTimInAgent(entry, input);
}

// Runs func once on every agent entry of the entities' collidables; a pair whose partner was one of the entities
// already done is skipped, so each pair between two of the entities runs once. In mode 1 an entry that comes back
// with a contact point is collided again with the body turned about the axis between the contact normal and the
// arm from the contact to the centre of mass (forward, then back with the inverse turn, with a 20 times larger
// tolerance), and finally once more at the original transform. Stops early when the step ran the heap dry.
// HYPOTHESIS: the meaning of mode 1 and of the turned collisions (they look like a probe that refreshes the
// contacts' manifold), and the names of the quality settings (0x04/0x08) the larger tolerance goes into.
// BYTES: the target calls every inline helper out of line in this function only.
// HYPOTHESIS: m_collisionEntries is an hkArray<CollisionEntry> in the original (see hkLinkedCollidable.h); the
// accesses below go through this typed view.
typedef hkArray<hkLinkedCollidable::CollisionEntry> CollisionEntryArray;

// BYTES: processAgentsOfEntities calls these inline members out of line. Their first uses
// determine the order of the emitted copies, including the quaternion copy constructor.
inline hkLinkedCollidable* hkEntity::getLinkedCollidable() {
    return &m_collidable;
}

inline hkMotion* hkRigidBody::getRigidMotion() {
    return getMotion();
}

inline hkTransform& hkRigidBody::getTransform() {
    return getMotion()->m_motionState.m_transform;
}

inline const hkQuaternion& hkMotion::getRotation() const {
    return m_motionState.m_sweptTransform.m_rotation1;
}

inline hkVector4& hkContactPoint::getSeparatingNormal() {
    return m_normal;
}

inline const hkCollidable* hkWorldObject::getCollidable() const {
    return &m_collidable;
}

inline hkVector4& hkRigidBody::getCenterOfMassInWorld() {
    return getMotion()->m_motionState.m_sweptTransform.m_centerOfMass1;
}

inline hkVector4& hkContactPoint::getPosition() {
    return m_position;
}

inline hkReal hkMath::asin(hkReal r) {
    if ((hkReal)fabs(r) >= 1.0f) {
        return r > 0.0f ? 1.5707964f : -1.5707964f;
    }
    return (hkReal)::asin(r);
}

inline hkQuaternion::hkQuaternion(const hkVector4& axis, hkReal angle) {
    setAxisAngle(axis, angle);
}

// The translation is moved so that the centre of mass stays put: translation = centre of mass - R * local centre.
inline void hkRigidBody::setRotationAroundCentreOfMass(const hkQuaternion& newRotation) {
    hkTransform& trans = getMotion()->m_motionState.m_transform;
    trans.m_rotation.set(newRotation);
    hkVector4 centerShift;
    centerShift._setRotatedDir(trans.m_rotation, getMotion()->m_motionState.m_sweptTransform.m_centerOfMassLocal);
    trans.m_translation.setSub4(getMotion()->m_motionState.m_sweptTransform.m_centerOfMass1, centerShift);
}

// HYPOTHESIS: four-lane dot product as an inline of its own. As in dot3Lanes, the indexed reads and hkSimdReal return affect code generation.
static inline hkSimdReal dot4(const hkVector4& a, const hkVector4& b) {
    return a(0) * b(0) + a(1) * b(1) + a(2) * b(2) + a(3) * b(3);
}

// The destination must be distinct from both inputs. The caller uses a separate rotation.
inline void hkQuaternion::setInverseMul(const hkQuaternion& q0, const hkQuaternion& q1) {
    const hkVector4& a = q0.m_vec;
    const hkVector4& b = q1.m_vec;
    m_vec.setCross(b, a);
    m_vec.addMul4(a.w, b);
    m_vec.subMul4(b.w, a);
    m_vec.w = dot4(a, b);
}

#pragma push
#pragma dont_inline on
void hkSimulation::processAgentsOfEntities(hkEntity** entities, int numEntities, hkProcessCollisionInput& input,
                                           AgentEntryProcessFunction func, int mode) {
    hkPointerMapBase<hkUlong> entitiesDone;
    entitiesDone.reserve(numEntities);
    hkProcessCollisionOutput output;
    for (int i = 0; i < numEntities; i++) {
        // MATCH-ONLY: declared up front for the register order; the unsigned index keeps the entity array indexed.
        hkLinkedCollidable* collidable;
        int j;
        hkAgentNnEntry* entry;
        hkEntity* entity = entities[(unsigned int)i];
        collidable = entity->getLinkedCollidable();
        hkRigidBody* body = static_cast<hkRigidBody*>(entity);
        entitiesDone.insert((hkUlong)collidable, 0);
        for (j = 0; j < ((const CollisionEntryArray&)collidable->m_collisionEntries).getSize(); j++) {
            // MATCH-ONLY: the partner is read through the returned pointer, not through the local.
            const hkLinkedCollidable::CollisionEntry* collisionEntry;
            hkLinkedCollidable* partner = (collisionEntry = &((const CollisionEntryArray&)collidable->m_collisionEntries)[j])->m_partner;
            if (entitiesDone.isValid(entitiesDone.findKey((hkUlong)partner))) {
                continue;
            }
            entry = collisionEntry->m_agentEntry;
            hkAgentNnMachine_InvalidateTimInAgent(entry, input);
            (this->*func)(entry, input, output);
            if (mode == 1 && output.m_firstFreeContactPoint != output.m_contactPoints) {
                hkQuaternion oldRotation(body->getRigidMotion()->getRotation());
                hkTransform oldTransform(body->getTransform());
                hkVector4 normal(output.m_contactPoints[0].m_contact.getSeparatingNormal());
                if (collisionEntry->m_agentEntry->getCollidableA() != body->getCollidable()) {
                    normal.setNeg4(normal);
                }
                hkVector4 arm;
                hkContactPoint& contact = output.m_contactPoints[0].m_contact;
                arm.setSub4(body->getCenterOfMassInWorld(), contact.getPosition());
                hkVector4 axis;
                axis.setCross(normal, arm);
                hkReal sinAngle = axis.length3();
                hkReal projected = normal.dot3(arm);
                hkReal armLength = arm.length3();
                hkReal cosAngle = projected / armLength;
                if (sinAngle > 1e-5f && cosAngle < 0.9999f) {
                    hkReal savedTolerance = input.unk8;
                    hkReal tolerance = 20.0f * savedTolerance;
                    input.unk8 = tolerance;
                    hkReal savedQuality4 = input.m_collisionQualityInfo->unk0[1];
                    hkReal savedQuality8 = input.m_collisionQualityInfo->unk0[2];
                    input.m_collisionQualityInfo->unk0[1] = tolerance;
                    input.m_collisionQualityInfo->unk0[2] = tolerance;
                    hkReal limitAngle = hkMath::asin(hkMath::max2f((projected - 0.05f * tolerance) / armLength, 0.0f));
                    hkReal angle = hkMath::asin(cosAngle) - limitAngle;
                    axis.mul4(1.0f / sinAngle);
                    hkQuaternion turn(axis, angle);
                    hkQuaternion rotation;
                    rotation.setMul(turn, body->getRigidMotion()->getRotation());
                    body->setRotationAroundCentreOfMass(rotation);
                    hkAgentNnMachine_InvalidateTimInAgent(entry, input);
                    (this->*func)(entry, input, output);

                    hkVector4 axis2;
                    axis2.setCross(axis, normal);
                    axis2.normalize3();
                    hkQuaternion turn2(axis2, angle);
                    hkQuaternion rotation2;
                    rotation2.setMul(turn2, oldRotation);
                    body->setRotationAroundCentreOfMass(rotation2);
                    hkAgentNnMachine_InvalidateTimInAgent(entry, input);
                    (this->*func)(entry, input, output);

                    rotation2.setInverseMul(turn2, oldRotation);
                    body->setRotationAroundCentreOfMass(rotation2);
                    hkAgentNnMachine_InvalidateTimInAgent(entry, input);
                    (this->*func)(entry, input, output);

                    input.unk8 = savedTolerance;
                    input.m_collisionQualityInfo->unk0[1] = savedQuality4;
                    input.m_collisionQualityInfo->unk0[2] = savedQuality8;
                    body->getRigidMotion()->setTransform(oldTransform);
                    hkAgentNnMachine_InvalidateTimInAgent(entry, input);
                    (this->*func)(entry, input, output);
                }
            }
            if (hkMemory::getInstance().unk4 == 1) {
                return;
            }
        }
    }
}
#pragma pop

hkProcessCollisionOutput::hkProcessCollisionOutput() {
    m_toi.m_time = HK_REAL_MAX;
}

// BYTES: only the collision entry accessors are emitted here, after the output constructor.
// The earlier loops use hkArrayBase's inline size accessor.
template <typename T>
inline const T& hkArray<T>::operator[](int i) const {
    return ((const T*)m_data)[i];
}

template <typename T>
inline int hkArray<T>::getSize() const {
    return m_size;
}

template const hkLinkedCollidable::CollisionEntry& CollisionEntryArray::operator[](int i) const;
template int CollisionEntryArray::getSize() const;

// Moves the entities back to the simulation time, re-integrates them over the current step and collides them again
// (broad phase, then the narrow phase with fresh time-of-impact information). Queued while the world is locked.
void hkSimulation::reintegrateAndRecollideEntities(hkEntity** entities, int numEntities, hkWorld* world) {
    if (world->areCriticalOperationsLocked()) {
        hkWorldOperation::BatchOperation op;
        op.m_type = hkWorldOperation::ENTITY_BATCH_REINTEGRATE_AND_RECOLLIDE;
        op.m_objects = (void**)entities;
        op.m_count = numEntities;
        world->queueOperation(&op);
        return;
    }
    world->lockCriticalOperations();
    hkSimulation* sim = world->m_simulation;
    // MATCH-ONLY: hkStepInfo's constructor spelled out with the end time read first, for the register order.
    hkReal endTime = sim->m_unk14;
    hkReal startTime = sim->m_unk10;
    hkStepInfo stepInfo;
    stepInfo.m_startTime = startTime;
    stepInfo.m_endTime = endTime;
    stepInfo.m_deltaTime = endTime - startTime;
    hkReal invDeltaTime;
    if (stepInfo.m_deltaTime == 0.0f) {
        invDeltaTime = 0.0f;
    } else {
        invDeltaTime = 1.0f / stepInfo.m_deltaTime;
    }
    stepInfo.m_invDeltaTime = invDeltaTime;
    world->m_collisionInput->m_stepInfo = stepInfo;
    for (int i = 0; i < numEntities; i++) {
        hkEntity* e = entities[i];
        hkSweptTransformUtil::backStepMotionState(world->m_simulation->m_unk10, e->m_motion.m_motionState);
    }
    hkRigidMotionUtil::hkRigidMotionUtilStep(stepInfo, entities, numEntities, HK_OFFSET_OF(hkEntity, m_motion));
    collideEntitiesBroadPhaseDiscrete(entities, numEntities, world);
    for (int i = 0; i < numEntities; i++) {
        hkWorldAgentUtil::invalidateTim(entities[i], *world->m_collisionInput);
    }
    collideEntitiesNarrowPhaseDiscrete(entities, numEntities, *world->m_collisionInput, 0);
    world->unlockAndAttemptToExecutePendingOperations();
}

// The collision-information checks are empty in this build (hkContinuousSimulation overrides them).
void hkSimulation::assertThereIsNoCollisionInformationForAgent(const void* agent) {}

void hkSimulation::removeCollisionInformationForAgent(const void* agent) {}

void hkSimulation::assertThereIsNoCollisionInformationForEntities(const void* entities) {}
