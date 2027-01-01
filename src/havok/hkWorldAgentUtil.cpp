// Havok translation unit hkWorldAgentUtil.o (main.dol 0x802F34F0-0x802F5D5C).
// Work in progress. Functions in address order (map names in brackets).
//   0x802F34F0   addAgent, removeAgent
//   0x802F377C   removeAgentAndItsToiEvents, getIslandFromAgentEntry, invalidateTim, warpTime
//   0x802F39A0   fireActionAdded, fireActionRemoved, fireEntityAdded, fireEntityRemoved, fireEntityShapeSet,
//   firePhantomAdded, firePhantomRemoved, fireConstraintAdded, fireConstraintRemoved (248 bytes each)

#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkWorldConstraintUtil.h>
#include <havok/hkEntity.h>
#include <havok/hkSimulationIsland.h>
#include <havok/hkWorldAgentUtil.h>
#include <havok/hkAgentNnMachine.h>
#include <havok/hkWorld.h>
#include <havok/hkSimulation.h>
#include <havok/hkCollisionAgent.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkWorldOperationUtil.h>
#include <havok/hkConstraintInstance.h>
#include <havok/hkConstraintData.h>
#include <havok/hkConstraintAtom.h>
#include <havok/hkString.h>

// getConstraintInfo is slot 10 of the constraint data vtable (the derived datas declare it with other signatures
// for now). TODO: clean up once hkConstraintData declares it.
struct hkConstraintDataInfoView : hkConstraintData {
    virtual void getConstraintInfo(hkConstraintData::ConstraintInfo& infoOut) const;
};

typedef hkArray<hkLinkedCollidable::CollisionEntry> CollisionEntryArray;

hkAgentNnEntry* hkWorldAgentUtil::addAgent(hkLinkedCollidable* collA, hkLinkedCollidable* collB,
                                           const hkProcessCollisionInput& input) {
    hkEntity* entityA = (hkEntity*)((char*)collA + collA->m_ownerOffset);
    hkEntity* entityB = (hkEntity*)((char*)collB + collB->m_ownerOffset);
    if (entityA->isFixed() == false && entityB->isFixed() == false && entityA->m_simulationIsland != entityB->m_simulationIsland) {
        hkWorldOperationUtil::mergeIslands(entityA->m_world, entityA, entityB);
    }
    // the agent goes to an island that is not the fixed one when there is one
    hkSimulationIsland* islandA = entityA->m_simulationIsland;
    hkSimulationIsland* islandB = entityB->m_simulationIsland;
    hkSimulationIsland* island;
    if (islandA->isFixed() == false) {
        island = islandA;
    } else if (islandB->isFixed() == false) {
        island = islandB;
    } else {
        island = islandA;
    }
    int agentType;
    int isFlipped;
    hkProcessCollisionInput& in = const_cast<hkProcessCollisionInput&>(input);
    hkAgentNnMachine_GetAgentType(collA, collB, in, &agentType, &isFlipped);
    if (isFlipped) {
        hkLinkedCollidable* tmp = collA;
        collA = collB;
        collB = tmp;
    }
    hkMaterial::ResponseType typeA = (hkMaterial::ResponseType)entityA->m_material.m_responseType;
    hkMaterial::ResponseType typeB = (hkMaterial::ResponseType)entityB->m_material.m_responseType;
    hkContactMgr* mgr = input.m_dispatcher->m_contactMgrFactory[typeA][typeB]->createContactMgr(*collA, *collB, input);
    return hkAgentNnMachine_CreateAgent(island->m_agentTrack, collA, collB, agentType, in, mgr);
}

void hkWorldAgentUtil::removeAgent(hkAgentNnEntry* entry) {
    hkLinkedCollidable* collidableA = entry->m_collidable[0];
    hkLinkedCollidable* collidableB = entry->m_collidable[1];
    hkEntity* entityA = (hkEntity*)((char*)collidableA + collidableA->m_ownerOffset);
    hkEntity* entityB = (hkEntity*)((char*)collidableB + collidableB->m_ownerOffset);
    hkSimulationIsland* island;
    if (entityA->m_simulationIsland == entityB->m_simulationIsland) {
        island = entityA->m_simulationIsland;
        island->m_flags.m_stateA = 1;
    } else if (entityA->isFixed()) {
        island = entityB->m_simulationIsland;
    } else if (entityB->isFixed()) {
        island = entityA->m_simulationIsland;
    } else {
        island = getIslandFromAgentEntry(entry, entityA->m_simulationIsland, entityB->m_simulationIsland);
        entityA->m_simulationIsland->m_flags.m_stateA = 1;
        entityB->m_simulationIsland->m_flags.m_stateA = 1;
    }
    hkContactMgr* mgr = entry->m_contactMgr;
    hkAgentNnMachine_DestroyAgent(island->m_agentTrack, entry, island->m_world->m_collisionDispatcher);
    mgr->cleanup();
}

void hkWorldAgentUtil::removeAgentAndItsToiEvents(hkAgentNnEntry* entry) {
    hkLinkedCollidable* collidable = entry->m_collidable[0];
    hkEntity* entity = (hkEntity*)((char*)collidable + collidable->m_ownerOffset);
    entity->m_simulationIsland->m_world->m_simulation->removeCollisionInformationForAgent(entry);
    removeAgent(entry);
}

hkSimulationIsland* hkWorldAgentUtil::getIslandFromAgentEntry(hkAgentNnEntry* entry, hkSimulationIsland* candidateA,
                                                              hkSimulationIsland* candidateB) {
    hkBool searchA = candidateA->m_agentTrack.getNumSectors() <= candidateB->m_agentTrack.getNumSectors();
    hkSimulationIsland* island = searchA ? candidateA : candidateB;
    hkBool found = false;
    for (int i = 0; i < island->m_agentTrack.getNumSectors(); i++) {
        hkAgentNnSector* sector = island->m_agentTrack.getSector(i);
        if ((void*)sector <= (void*)entry && (void*)entry < (void*)((char*)sector + island->m_agentTrack.m_sectorSize)) {
            found = true;
            break;
        }
    }
    if (searchA ^ found) {
        return candidateB;
    }
    return candidateA;
}

void hkWorldAgentUtil::invalidateTim(hkEntity* entity, hkProcessCollisionInput& input) {
    hkLinkedCollidable* collidable = &entity->m_collidable;
    for (int i = 0; i < ((const CollisionEntryArray&)collidable->m_collisionEntries).getSize(); i++) {
        hkAgentNnMachine_InvalidateTimInAgent(
            ((const CollisionEntryArray&)collidable->m_collisionEntries)[i].m_agentEntry, input);
    }
}

void hkWorldAgentUtil::warpTime(hkSimulationIsland* island, hkReal oldTime, hkReal newTime,
                                hkProcessCollisionInput& input) {
    for (int i = 0; i < island->m_agentTrack.getNumSectors();) {
        hkAgentNnEntry* entry = (hkAgentNnEntry*)island->m_agentTrack.getSector(i);
        i++;
        hkAgentNnEntry* end = (i == island->m_agentTrack.getNumSectors())
                                  ? (hkAgentNnEntry*)((char*)entry + island->m_agentTrack.m_bytesUsedInLastSector)
                                  : (hkAgentNnEntry*)((char*)entry + island->m_agentTrack.m_sectorSize);
        for (; entry < end; entry = (hkAgentNnEntry*)((char*)entry + entry->m_size)) {
            hkAgentNnMachine_WarpTimeInAgent(entry, oldTime, newTime, input);
        }
    }
}

template <typename T>
void hkWorldCallbackUtil::removeNullListeners(hkArray<T*>& list) {
    for (int i = list.m_size - 1; i >= 0; i--) {
        if (list.begin()[i] == 0) {
            list.removeAtAndCopy(i);
        }
    }
}

void hkWorldCallbackUtil::fireActionAdded(hkWorld* world, hkAction* action) {
    hkArray<ActionListener*>& list = listenersAt<ActionListener>(world, 0xD8);
    for (int i = list.m_size - 1; i >= 0; i--) {
        ActionListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->actionAdded(action);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireActionRemoved(hkWorld* world, hkAction* action) {
    hkArray<ActionListener*>& list = listenersAt<ActionListener>(world, 0xD8);
    for (int i = list.m_size - 1; i >= 0; i--) {
        ActionListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->actionRemoved(action);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireEntityAdded(hkWorld* world, hkEntity* entity) {
    hkArray<EntityListener*>& list = listenersAt<EntityListener>(world, 0xE4);
    for (int i = list.m_size - 1; i >= 0; i--) {
        EntityListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->entityAdded(entity);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireEntityRemoved(hkWorld* world, hkEntity* entity) {
    hkArray<EntityListener*>& list = listenersAt<EntityListener>(world, 0xE4);
    for (int i = list.m_size - 1; i >= 0; i--) {
        EntityListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->entityRemoved(entity);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireEntityShapeSet(hkWorld* world, hkEntity* entity) {
    hkArray<EntityListener*>& list = listenersAt<EntityListener>(world, 0xE4);
    for (int i = list.m_size - 1; i >= 0; i--) {
        EntityListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->entityShapeSet(entity);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::firePhantomAdded(hkWorld* world, hkPhantom* phantom) {
    hkArray<PhantomListener*>& list = listenersAt<PhantomListener>(world, 0xF0);
    for (int i = list.m_size - 1; i >= 0; i--) {
        PhantomListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->phantomAdded(phantom);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::firePhantomRemoved(hkWorld* world, hkPhantom* phantom) {
    hkArray<PhantomListener*>& list = listenersAt<PhantomListener>(world, 0xF0);
    for (int i = list.m_size - 1; i >= 0; i--) {
        PhantomListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->phantomRemoved(phantom);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireConstraintAdded(hkWorld* world, hkConstraintInstance* constraint) {
    hkArray<ConstraintListener*>& list = listenersAt<ConstraintListener>(world, 0xFC);
    for (int i = list.m_size - 1; i >= 0; i--) {
        ConstraintListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->constraintAdded(constraint);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireConstraintRemoved(hkWorld* world, hkConstraintInstance* constraint) {
    hkArray<ConstraintListener*>& list = listenersAt<ConstraintListener>(world, 0xFC);
    for (int i = list.m_size - 1; i >= 0; i--) {
        ConstraintListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->constraintRemoved(constraint);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireContactPointAdded(hkWorld* world, ContactPointEvent* event) {
    event->m_unk0C = 0;
    hkArray<ContactListener*>& list = listenersAt<ContactListener>(world, 0x15C);
    for (int i = list.m_size - 1; i >= 0; i--) {
        ContactListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->contactPointAdded(event);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireContactPointConfirmed(hkWorld* world, ContactPointEvent* event) {
    event->m_unk08 = 0;
    hkArray<ContactListener*>& list = listenersAt<ContactListener>(world, 0x15C);
    for (int i = list.m_size - 1; i >= 0; i--) {
        ContactListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->contactPointConfirmed(event);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireContactPointRemoved(hkWorld* world, ContactPointEvent* event) {
    event->m_unk10 = 0;
    hkArray<ContactListener*>& list = listenersAt<ContactListener>(world, 0x15C);
    for (int i = list.m_size - 1; i >= 0; i--) {
        ContactListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->contactPointRemoved(event);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireContactProcess(hkWorld* world, ContactPointEvent* event) {
    event->m_unk08 = 0;
    hkArray<ContactListener*>& list = listenersAt<ContactListener>(world, 0x15C);
    for (int i = list.m_size - 1; i >= 0; i--) {
        ContactListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->contactProcess(event);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireWorldDeleted(hkWorld* world) {
    hkArray<WorldDeletionListener*>& list = listenersAt<WorldDeletionListener>(world, 0x108);
    for (int i = list.m_size - 1; i >= 0; i--) {
        WorldDeletionListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->worldDeleted(world);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireIslandActivated(hkWorld* world, hkSimulationIsland* island) {
    world->m_lockCount++;
    hkArray<IslandActivationListener*>& list = listenersAt<IslandActivationListener>(world, 0x114);
    for (int i = list.m_size - 1; i >= 0; i--) {
        IslandActivationListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->islandActivated(island);
        }
    }
    removeNullListeners(list);
    for (int i = 0; i < island->m_entities.m_size; i++) {
        hkEntity* entity = island->m_entities.begin()[i];
        hkArray<EntityActivationListener*>& entityList = *(hkArray<EntityActivationListener*>*)&entity->m_activationListeners;
        for (int j = entityList.m_size - 1; j >= 0; j--) {
            EntityActivationListener* listener = entityList.begin()[j];
            if (listener != 0) {
                hkEntity*& callbackEntity = island->m_entities[i];
                listener->entityActivated(callbackEntity);
            }
        }
        removeNullListeners(entityList);
    }
    world->m_lockCount--;
    if (world->m_lockCount == 0 && world->m_pendingOperationsCount != 0 && !(bool)world->m_unk84) {
        world->internal_executePendingOperations();
    }
}

void hkWorldCallbackUtil::fireIslandDeactivated(hkWorld* world, hkSimulationIsland* island) {
    world->m_lockCount++;
    hkArray<IslandActivationListener*>& list = listenersAt<IslandActivationListener>(world, 0x114);
    for (int i = list.m_size - 1; i >= 0; i--) {
        IslandActivationListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->islandDeactivated(island);
        }
    }
    removeNullListeners(list);
    for (int i = 0; i < island->m_entities.m_size; i++) {
        hkEntity* entity = island->m_entities.begin()[i];
        hkArray<EntityActivationListener*>& entityList = *(hkArray<EntityActivationListener*>*)&entity->m_activationListeners;
        for (int j = entityList.m_size - 1; j >= 0; j--) {
            EntityActivationListener* listener = entityList.begin()[j];
            if (listener != 0) {
                hkEntity*& callbackEntity = island->m_entities[i];
                listener->entityDeactivated(callbackEntity);
            }
        }
        removeNullListeners(entityList);
    }
    world->m_lockCount--;
    if (world->m_lockCount == 0 && world->m_pendingOperationsCount != 0 && !(bool)world->m_unk84) {
        world->internal_executePendingOperations();
    }
}

void hkWorldCallbackUtil::firePostSimulationCallback(hkWorld* world) {
    hkArray<PostSimulationListener*>& list = listenersAt<PostSimulationListener>(world, 0x120);
    for (int i = list.m_size - 1; i >= 0; i--) {
        PostSimulationListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->postSimulationCallback(world);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::firePostIntegrateCallback(hkWorld* world, void* arg) {
    hkArray<PostIntegrateListener*>& list = listenersAt<PostIntegrateListener>(world, 0x12C);
    for (int i = list.m_size - 1; i >= 0; i--) {
        PostIntegrateListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->postIntegrateCallback(world, arg);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::firePostCollideCallback(hkWorld* world, void* arg) {
    hkArray<PostCollideListener*>& list = listenersAt<PostCollideListener>(world, 0x138);
    for (int i = list.m_size - 1; i >= 0; i--) {
        PostCollideListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->postCollideCallback(world, arg);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireIslandPostIntegrateCallback(hkWorld* world, void* a, void* b) {
    hkArray<IslandPostListener*>& list = listenersAt<IslandPostListener>(world, 0x144);
    for (int i = list.m_size - 1; i >= 0; i--) {
        IslandPostListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->islandPostCallback(a, b);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireIslandPostCollideCallback(hkWorld* world, void* a, void* b) {
    hkArray<IslandPostListener*>& list = listenersAt<IslandPostListener>(world, 0x150);
    for (int i = list.m_size - 1; i >= 0; i--) {
        IslandPostListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->islandPostCallback(a, b);
        }
    }
    removeNullListeners(list);
}

void hkWorldCallbackUtil::fireInactiveEntityMoved(hkWorld* world, hkEntity* entity) {
    hkArray<PostSimulationListener*>& list = listenersAt<PostSimulationListener>(world, 0x120);
    for (int i = list.m_size - 1; i >= 0; i--) {
        PostSimulationListener* listener = list.begin()[i];
        if (listener != 0) {
            listener->inactiveEntityMoved(entity);
        }
    }
    removeNullListeners(list);
}

// Typed view of hkConstraintInternal (the shared header keeps the unknown names). HYPOTHESIS: the names (Havok's
// hkConstraintInternal). TODO: clean up (fold into hkConstraintInternal.h once its users agree on the types).
struct hkConstraintInternalView {
    hkConstraintInstance* m_constraint;                           // 0x00
    hkEntity* m_entities[2];                                      // 0x04
    const hkConstraintAtom* m_atoms;                              // 0x0C
    u16 m_atomsSize;                                              // 0x10
    hkEnum<hkConstraintInstance::ConstraintPriority, u8> m_priority; // 0x12
    u16 m_sizeOfJacobians;                                        // 0x14
    u16 m_sizeOfSchemas;                                          // 0x16
    u16 m_numSolverResults;                                       // 0x18
    u8 m_whoIsMaster;                                             // 0x1A
    u8 m_flags;                                                   // 0x1B
    u16 m_slaveIndex;                                             // 0x1C
    u16 m_runtimeSize;                                            // 0x1E
    char* m_runtime;                                              // 0x20

    hkEntity* getMasterEntity() { return m_entities[m_whoIsMaster]; }
};

// HYPOTHESIS: Havok's hkBool::operator==(bool) (not in hkBase.h: it would change every hkBool comparison).
static inline hkBool hkBoolEquals(const hkBool& a, bool b) {
    return hkBool(a.m_bool == b);
}

// Makes room for the runtime data of one more constraint and returns the size before it (the caller sets the new size).
static inline int reserveRuntime(hkArray<char>& runtimes, int numBytes) {
    int oldSize = runtimes.m_size;
    int newSize = oldSize + numBytes;
    if (runtimes.getCapacity() < newSize) {
        hkArrayUtil::_reserve(&runtimes, newSize, 1);
    }
    return oldSize;
}

// Adds the constraint to the master entity's constraint list (sorted by priority) and to the slave entity's slave
// list, merging the islands of two movable entities first.
#pragma auto_inline off
void hkWorldConstraintUtil::addConstraint(hkWorld* world, hkConstraintInstance* constraint) {
    constraint->addReference();

    hkConstraintData::ConstraintInfo info;
    ((hkConstraintDataInfoView*)constraint->m_data)->getConstraintInfo(info);

    hkConstraintInternalView tmpInternal;
    {
        tmpInternal.m_constraint = constraint;
        tmpInternal.m_entities[0] = constraint->m_entities[0];
        tmpInternal.m_entities[1] = constraint->m_entities[1];
        hkModifierConstraintAtom* modifiers = constraint->m_constraintModifiers;
        tmpInternal.m_atoms = modifiers ? modifiers : info.m_atoms;
        tmpInternal.m_atomsSize = modifiers ? modifiers->m_modifierAtomSize : (u16)info.m_sizeOfAllAtoms;
        tmpInternal.m_priority.m_storage = constraint->m_priority;
    }
    hkConstraintInternalView* intern = &tmpInternal;

    {
        hkEntity* entityA = intern->m_entities[0];
        hkEntity* entityB = intern->m_entities[1];
        bool needMerge = bool(entityA->isFixed() == false && entityB->isFixed() == false) &&
                         entityA->m_simulationIsland != entityB->m_simulationIsland;
        if (needMerge) {
            hkWorldOperationUtil::mergeIslands(entityA->m_world, entityA, entityB);
        }
    }

    {
        hkEntity* entityA = intern->m_entities[0];
        hkEntity* entityB = intern->m_entities[1];
        if (hkBoolEquals(entityA->isFixed(), entityB->isFixed())) {
            int sizeA = entityA->m_constraintsMaster.m_size;
            int sizeB = entityB->m_constraintsMaster.m_size;
            if (sizeA + sizeB < 8) {
                intern->m_whoIsMaster = sizeA >= sizeB;
            } else {
                intern->m_whoIsMaster = sizeB >= sizeA;
            }
        } else {
            intern->m_whoIsMaster = entityA->isFixed();
        }
    }

    hkEntity* master = intern->getMasterEntity();
    {
        hkSimulationIsland* island = master->m_simulationIsland;
        constraint->m_owner = island;
        island->m_unk1C++;
    }

    intern->m_flags = 0;
    if (intern->m_atoms->getType() == hkConstraintAtom::TYPE_BRIDGE) {
        intern->m_flags |= 2;
    }
    if (constraint->m_constraintModifiers) {
        intern->m_flags |= constraint->m_constraintModifiers->addAllModifierDataToConstraintInfo(&info);
    }

    {
        hkConstraintInfo& owner = ((hkConstraintOwner*)constraint->m_owner)->m_constraintInfo;
        // hkConstraintInfo::add written out (the inline call keeps the owner's word loaded first). TODO: clean up
        owner.m_maxSizeOfJacobians = owner.m_maxSizeOfJacobians > info.m_maxSizeOfJacobians ? owner.m_maxSizeOfJacobians
                                                                                            : info.m_maxSizeOfJacobians;
        owner.m_maxSizeOfJacobians = owner.m_maxSizeOfJacobians > info.m_sizeOfJacobians ? owner.m_maxSizeOfJacobians
                                                                                         : info.m_sizeOfJacobians;
        owner.m_sizeOfJacobians += info.m_sizeOfJacobians;
        owner.m_sizeOfSchemas += info.m_sizeOfSchemas;
        owner.m_numSolverResults += info.m_numSolverResults;
        hkConstraintInternalView* ci = (hkConstraintInternalView*)constraint->m_internal;
        if (ci) {
            u16 results = ci->m_numSolverResults + info.m_numSolverResults;
            u16 schemas = ci->m_sizeOfSchemas + info.m_sizeOfSchemas;
            u16 jacobians = ci->m_sizeOfJacobians + info.m_sizeOfJacobians;
            ci->m_numSolverResults = results;
            ci->m_sizeOfJacobians = jacobians;
            ci->m_sizeOfSchemas = schemas;
        }
    }

    {
        u16 schemas = info.m_sizeOfSchemas;
        u16 jacobians = info.m_sizeOfJacobians;
        u16 results = info.m_numSolverResults;
        intern->m_numSolverResults = results;
        intern->m_sizeOfJacobians = jacobians;
        intern->m_sizeOfSchemas = schemas;
    }

    int insertIndex = 0;
    hkArray<hkConstraintInternalView>& masterList = *(hkArray<hkConstraintInternalView>*)&master->m_constraintsMaster;
    for (; insertIndex < masterList.m_size; insertIndex++) {
        if (masterList.begin()[insertIndex].m_priority > intern->m_priority) {
            break;
        }
    }
    // the elements from the insert point move (all of them when the storage is reallocated)
    int fixupStart = (masterList.m_size < masterList.getCapacity()) ? insertIndex : 0;
    ((hkArray<hkConstraintInternal>&)masterList).insertAt(insertIndex, *(hkConstraintInternal*)intern);
    for (; fixupStart < masterList.m_size; fixupStart++) {
        hkConstraintInternalView& c = masterList[fixupStart];
        c.m_constraint->m_internal = &c;
    }

    intern = (hkConstraintInternalView*)constraint->m_internal;
    {
        hkConstraintRuntimeInfo runtimeInfo;
        intern->m_constraint->m_data->getRuntimeInfo(constraint->m_wantRuntime, runtimeInfo);
        runtimeInfo.unk00 = (runtimeInfo.unk00 + 15) & ~15;
        intern->m_runtimeSize = runtimeInfo.unk00;
        if (runtimeInfo.unk00) {
            hkArray<char>& runtimes = *(hkArray<char>*)&master->m_constraintRuntime;
            char* oldBase = runtimes.begin();
            int oldSize = reserveRuntime(runtimes, runtimeInfo.unk00);
            runtimes.m_size = oldSize + runtimeInfo.unk00;
            hkArray<hkConstraintInternalView>& list = *(hkArray<hkConstraintInternalView>*)&master->m_constraintsMaster;
            char* insertPos = runtimes.begin();
            int delta = insertPos - oldBase;
            int j;
            for (j = 0; j < insertIndex; j++) {
                hkConstraintInternalView* c = &list[j];
                if (c->m_runtime) {
                    c->m_runtime = c->m_runtime + delta;
                    insertPos = c->m_runtime + c->m_runtimeSize;
                }
            }
            hkString::memMove(insertPos + intern->m_runtimeSize, insertPos,
                              runtimes.begin() + runtimes.m_size - intern->m_runtimeSize - insertPos);
            intern->m_runtime = insertPos;
            j++;
            delta += intern->m_runtimeSize;
            for (; j < list.m_size; j++) {
                hkConstraintInternalView* c = &list[j];
                c->m_runtime = c->m_runtime ? c->m_runtime + delta : 0;
            }
        } else {
            intern->m_runtime = 0;
        }
    }

    intern->m_constraint->m_data->addInstance(constraint, (hkConstraintRuntime*)intern->m_runtime, intern->m_runtimeSize);

    hkEntity* slave = intern->m_entities[1 - intern->m_whoIsMaster];
    intern->m_slaveIndex = slave->m_constraintsSlave.m_size;
    slave->m_constraintsSlave.pushBack(constraint);
}
#pragma auto_inline reset



// TODO: clean up, give variables real names
namespace jj_802F5624 {
extern "C" void memMove__8hkStringFPvPCvi(void*, const void*, unsigned int);
extern "C" void deallocateChunk__14hkThreadMemoryFPvii(void*, void*, unsigned int, int);
extern "C" void* s_instance__14hkThreadMemory;

struct Rec;
struct Obj;
struct P;
struct Node {
    u16 type, size;
    u8 pad[4];
    Node* next;
};
struct A {
    u8 pad0[0xC];
    s32 f0C, f10, f14, f18, f1C;
    u8 pad20[6];
    u8 flags : 2;
    u8 rest : 6;
};
struct Rec {
    Obj* f00;
    P* f04[2];
    Node* f0C;
    u16 f10;
    u8 f12;
    u16 f14, f16, f18;
    u8 f1A, f1B;
    u16 f1C, f1E;
    char* f20;
};
struct P {
    u8 pad0[0x6C];
    Rec* f6C;
    s32 f70;
    u8 pad74[4];
    Obj** f78;
    s32 f7C;
    u8 pad80[4];
    char* f84;
    s32 f88;
};
class Obj {
public:
    virtual void slot0(int);
    u16 f04;
    s16 f06;
    A* f08;
    u8 pad0C[0x1C];
    Rec* f28;
};

inline void subtract(Rec* p, u16 x, u16 y, u16 z) {
    if (p) {
        int a = p->f18 - z;
        int b = p->f16 - y;
        int c = p->f14 - x;
        p->f18 = a;
        p->f14 = c;
        p->f16 = b;
    }
}

extern "C" void removeConstraint__21hkWorldConstraintUtilFP20hkConstraintInstance(Obj* self) {
    P* p;
    s32 negE;
    u16 x, y, z;
    Rec* m;
    A* a;
    A* b;
    a = self->f08;
    Rec* n = self->f28;
    a->flags = 1;
    x = n->f14;
    y = n->f16;
    z = n->f18;
    b = self->f08;
    b->f0C -= x;
    b->f10 -= y;
    b->f14 -= z;
    m = self->f28;
    subtract(m, x, y, z);
    a->f1C--;
    self->f08 = 0;

    P* q;
    Obj** arr;
    u16 idx = n->f1C;
    q = n->f04[1 - n->f1A];
    arr = q->f78;
    u32 last = q->f7C - 1;
    Obj* item = arr[last];
    arr[idx] = item;
    q->f7C--;
    item->f28->f1C = idx;

    p = n->f04[n->f1A];
    negE = 0;
    if (n->f20) {
        u16 size = n->f1E;
        char* end = n->f20 + size;
        negE = -size;
        memMove__8hkStringFPvPCvi(n->f20, end, (p->f84 + p->f88) - end);
        p->f88 -= n->f1E;
        n->f20 = 0;
    }
    Node* it = n->f0C;
    while (1) {
        if ((int)it->type < 0x17) break;
        Node* cur = it;
        it = it->next;
        deallocateChunk__14hkThreadMemoryFPvii(s_instance__14hkThreadMemory, cur, cur->size, 0x2a);
    }
    *(s32*)((u8*)n->f00 + 0x10) = 0;
    n->f0C = 0;
    self->f28 = 0;

    Rec* end = p->f6C + (p->f70 - 1);
    for (; n < end; ++n) {
        *n = *(n + 1);
        n->f00->f28 = n;
        n->f20 = n->f20 ? n->f20 + negE : 0;
    }
    p->f70--;
    if (self->f04) {
        if (--self->f06 == 0 && self != 0) {
            self->slot0(1);
        }
    }
}
}

// fn_802F58CC: body from https://github.com/jj-link/brawl src/havok/fn_802F58CC.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_802F58CC {
struct Node { u32 pad0; s16 value; u16 pad6; Node* next; Node* other; s16 otherValue; };
struct Object { char pad0[0x10]; Node* head; char pad14[0x14]; Node* tail; };
// TODO: cleanup (shape from jj-link/brawl fn_802F58CC)
extern "C" void fn_802F58CC(Object* obj, Node* oldNode, Node* newNode, s16 value) {
    Node* tail;
    Node* node;
    node = obj->head;
    tail = obj->tail;
    if (node == 0) {
        if (tail != 0) { tail->other = newNode; tail->otherValue = value; }
    } else if (node == oldNode) {
        obj->head = newNode;
        if (tail != 0) { tail->other = newNode; tail->otherValue = value; }
    } else {
    loop:
        Node* next = node->next;
        if (next != oldNode) {
            node = next;
            goto loop;
        }
        node->next = newNode;
        node->value = value;
    }
}
} // namespace jj_fn_802F58CC

// Instantiations of the hkArray<hkConstraintInternal> insertion helpers.
template void hkArray<hkConstraintInternal>::insertAt(int i, const hkConstraintInternal& t);
template void hkArray<hkConstraintInternal>::insertAt(int i, const hkArray<hkConstraintInternal>& other);
