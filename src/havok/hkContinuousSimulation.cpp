// Havok translation unit hkContinuousSimulation.o (main.dol 0x80325FDC-0x8032BBE8).
// Not yet decompiled. Functions in address order:
//   0x80325FDC   156  __ct
//   0x80326078    32  __dl
//   0x80326124   208  __dt
//   0x803261F4   736  handleAllToisTill
//   0x803264D4   600  advanceTime
//   0x8032672C   500  reintegrateAndRecollideEntities
//   0x80326920   120  resetCollisionInformationForEntities
//   0x80326998     4  assertThereIsNoCollisionInformationForEntities
//   0x8032699C   196  removeCollisionInformationForAgent
//   0x80326A60     4  assertThereIsNoCollisionInformationForAgent
//   0x80326A64    60  warpTime
//   0x80326AA0  1100  collideInternal
//   0x80326EEC  2432  collideEntitiesBroadPhaseContinuous
//   0x8032786C   752  collideIslandNarrowPhaseContinuous
//   0x80327B5C    68  collideEntitiesNarrowPhaseContinuous
//   0x80327BA0   316  processAgentCollideContinuous
//   0x80327CDC   272  addToiEvent
//   0x80327DEC   500  removeToiEventsOfEntities
//   0x80327FE0   324  removeToiEventsOfEntity
//   0x80328124  2900  simulateToi
//   0x80328E50  1228  hkLs_doSimpleCollisionResponse
//   0x8032931C   660  hkLs_updateEntityManifolds
//   0x803295B0   108  hkLs_areVelocitiesOk
//   0x8032961C  1076  hkLs_toiCheckValidityOfConstraints
//   0x80329A50   976  hkLs_toiActivateEntitiesAndCheckConstraints
//   0x80329E20   296  hkLs_toiActivateConstraintsLinkingToFixedAndKeyframedEnti
//   0x80329F48   192  hkLs_toiActivateConstraintsLinkingActivatedEntities
//   0x8032A008   228  hkLs_toiResetVelocityAccumulatorsForEntities
//   0x8032A0EC   320  hkLs_backstepAndFreezeEntireIsland
//   0x8032A22C   320  hkLs_restoreTransformOnBodiesWithUpdatedTransform
//   0x8032A36C   392  hkLs_toiCheckFinalValidityOfCriticalConstraints
//   0x8032A4F4  4468  hkLs_localizedSolveToi
//   0x8032B8DC   672  insertAt
//   0x8032BB7C    96  insertAt
//   0x8032BBDC    12  __sinit_\hkContinuousSimulation_cpp

#include <havok/hkContinuousSimulation.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkAgentNnMachine.h>
#include <havok/hkLinkedCollidable.h>
#include <havok/hkEntity.h>
#include <havok/hkCollisionAgent.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkConstraintSolverSetup.h>
#include <havok/hkString.h>
#include <havok/hkVelocityAccumulator.h>
#include <havok/hkAgent1nTrack.h>
#include <havok/hkRotation.h>
#include <havok/hkPointerMapBase.h>
#include <havok/hkSimulationIsland.h>
#include <havok/hkSweptTransformUtil.h>
#include <havok/hkWorld.h>
#include <havok/hkStepInfo.h>
#include <havok/hkRigidMotionUtil.h>
#include <havok/hkWorldOperationQueue.h>
#include <havok/hkDefaultToiResourceMgr.h>
#include <havok/hkWorld.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkConstraintInstance.h>
#include <havok/hkLocalArray.h>
#include <havok/hkBroadPhase.h>
#include <havok/hkTypedBroadPhaseDispatcher.h>
#include <havok/hkCollisionFilter.h>
#include <havok/hkShape.h>
#include <havok/hkAabb.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkCollisionInput.h>

hkContinuousSimulation::hkContinuousSimulation(hkWorld* world) : hkSimulation(world) {
    m_unk0C = 1;
    hkDefaultToiResourceMgr* mgr = new hkDefaultToiResourceMgr();
    m_toiResourceMgr = mgr;
    m_unk38 = 0;
}

hkContinuousSimulation::~hkContinuousSimulation() {
    delete m_toiResourceMgr;
}

// Handles the pending time-of-impact events in time order, up to minTime: each step takes the earliest event out
// of the list, moves the time to it and simulates it with the world locked. Stops with result 3 when the memory
// system ran out during an event.
// HYPOTHESIS: the meaning of result 3 (the step failed inside the TOI pass); m_unk38 counts the handled events.
int hkContinuousSimulation::handleAllToisTill(hkReal minTime) {
    while (true) {
        hkReal earliestTime = minTime;
        int earliest = -1;
        for (int i = 0; i < m_toiEvents.getSize(); i++) {
            if (m_toiEvents[i].unk00 < earliestTime) {
                earliest = i;
                earliestTime = m_toiEvents[i].unk00;
            }
        }
        if (earliest < 0) {
            return 0;
        }
        hkToiEvent event = m_toiEvents[earliest];
        m_toiEvents.removeAt(earliest);
        m_unk10 = event.unk00;
        hkStepInfo stepInfo(m_unk10, m_unk14);
        m_world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
        m_world->m_collisionInput->m_stepInfo = stepInfo;
        m_world->m_lockCount++;
        simulateToi(m_world, event, m_unk18);
        m_world->unlockAndAttemptToExecutePendingOperations();
        m_unk38++;
        if (hkMemory::getInstance().unk4 == 1) {
            return 3;
        }
    }
}

// Advances the time like hkSimulation::advanceTime, after re-colliding a failed step and handling the pending
// time-of-impact events up to the time to advance to (both inside the "Simulate" timer). A failure in either
// returns its result; a failed TOI pass is also kept as the step result.
int hkContinuousSimulation::advanceTime() {
    {
        HK_TIME_CODE_BLOCK("Simulate");
        if (m_unk24 != 0) {
            int result = reCollideAfterStepFailure();
            if (result != 0) {
                return result;
            }
        }
        hkReal timeToAdvanceTo = snapSimulateTimeAndGetTimeToAdvanceTo();
        if (m_toiEvents.getSize() != 0) {
            int result = handleAllToisTill(timeToAdvanceTo);
            if (result != 0) {
                m_unk24 = result;
                return result;
            }
        }
        m_unk10 = timeToAdvanceTo;
    }
    if (m_unk10 >= m_unk1C) {
        if (m_world->m_postSimulationListeners.m_size != 0) {
            HK_TIMER_BEGIN("PostSimCb");
            hkWorldCallbackUtil::firePostSimulationCallback(m_world);
            HK_TIMER_END();
        }
    }
    m_unk24 = 0;
    return 0;
}

extern "C" void fn_80326EEC(hkContinuousSimulation* simulation, hkEntity** entities, int numEntities, hkWorld* world);
extern "C" void fn_8032786C(hkContinuousSimulation* sim, hkSimulationIsland* island, hkProcessCollisionInput& input);

// Defined before the broad/narrow phase functions so the timer strings land in the target pool order. Collides one step with continuous agents (hkSimulation::collideInternal plus the TOI parts): the
// events left by a failed step are dropped first (their contact managers told, last first), then the broad and
// narrow phases run per active island like the discrete version. HYPOTHESIS: the name (collideInternal).
void hkContinuousSimulation::collideInternal(const hkStepInfo& stepInfo) {
    HK_TIMER_BEGIN("Collide");
    if (m_unk24 != 0) {
        for (int i = m_toiEvents.getSize() - 1; i >= 0; i--) {
            hkToiEvent& event = m_toiEvents[i];
            ((hkContactMgr*)event.unk18)
                ->removeToi(((hkEntity*)event.unk04[0])->m_collidable, ((hkEntity*)event.unk04[1])->m_collidable,
                            *(hkContactPointMaterial*)&event.unk10);
        }
        m_toiEvents.m_size = 0;
    }
    hkWorld* world = m_world;
    world->m_dynamicsStepInfo.m_stepInfo = stepInfo;
    m_world->m_collisionInput->m_stepInfo = stepInfo;
    hkSolverInfo& solverInfo = m_world->m_dynamicsStepInfo.m_solverInfo;
    solverInfo.m_unk124 = stepInfo.m_deltaTime * solverInfo.m_unk138;
    solverInfo.m_unk128 = stepInfo.m_invDeltaTime * solverInfo.m_unk12C;
    m_world->m_lockCount++;
    for (int i = 0; i < m_world->m_unk28.m_size; i++) {
        hkArray<hkEntity*>& entities = ((hkSimulationIsland**)m_world->m_unk28.m_data)[i]->m_entities;
        fn_80326EEC(this, entities.begin(), entities.getSize(), m_world);
        if (hkMemory::getInstance().unk4 == 1) {
            m_world->unlockAndAttemptToExecutePendingOperations();
            HK_TIMER_END();
            return;
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();

    m_world->m_lockCount++;
    for (int i = 0; i < m_world->m_unk28.m_size; i++) {
        hkSimulationIsland* island = ((hkSimulationIsland**)m_world->m_unk28.m_data)[i];
        fn_8032786C(this, island, *m_world->m_collisionInput);
        if (hkMemory::getInstance().unk4 == 1) {
            m_world->unlockAndAttemptToExecutePendingOperations();
            HK_TIMER_END();
            return;
        }
        if (m_world->m_islandPostCollideListeners.m_size != 0) {
            HK_TIMER_BEGIN("IslandPostCollideCb");
            hkWorldCallbackUtil::fireIslandPostCollideCallback(m_world, island, (void*)&stepInfo);
            HK_TIMER_END();
        }
    }
    m_world->unlockAndAttemptToExecutePendingOperations();
    HK_TIMER_END();
}

// Debug-only consistency checks: empty in this build.
void hkContinuousSimulation::assertThereIsNoCollisionInformationForEntities(const void* entities) {}

void hkContinuousSimulation::assertThereIsNoCollisionInformationForAgent(const void* agent) {}

// Adds dt to the time of every pending TOI event of the continuous simulation owned by the world.
void hkContinuousSimulation::warpTime(hkReal dt) {
    hkContinuousSimulation* sim = (hkContinuousSimulation*)m_world->m_simulation;
    for (int i = 0; i < sim->m_toiEvents.m_size; i++) {
        sim->m_toiEvents.begin()[i].unk00 += dt;
    }
}

// Removes every TOI event whose key (0x18) matches the agent key (0x10 of the agent). Walks backwards and
// replaces a removed event with the last one. HYPOTHESIS: agent key is the word at 0x10.
void hkContinuousSimulation::removeCollisionInformationForAgent(const void* agent) {
    // MATCH-ONLY: the aligned local turns copy propagation off.
    int dummy __attribute__((aligned(16))) = 0;
    for (int i = m_toiEvents.m_size - 1; i >= 0; i--) {
        hkToiEvent& e = m_toiEvents[i];
        if (e.unk18 == ((const u32*)agent)[4]) {
            m_toiEvents.removeAt(i);
        }
    }
}

// Unnamed static flag (lbl_805A0F30); initialised through hkBool(bool) so the TU gets a __sinit.
// HYPOTHESIS: a debug/config switch of the unit; nothing in the written code reads it yet.
static hkBool s_hkContinuousSimulation_unk(false);

// hkArray<hkEntity*>::insertAt instances (weak; their callers are in the unwritten hkLs_localizedSolveToi).
template void hkArray<hkEntity*>::insertAt(int, hkEntity* const&);
template void hkArray<hkEntity*>::insertAt(int, const hkArray<hkEntity*>&);

// Shape from https://github.com/jj-link/brawl src/havok/fn_803295B0.cpp.
// hkLs_areVelocitiesOk (map name, owner hkConstraintSchemaInfo): index of the largest |value| * scale above the
// limit m_8 * dispatcher table entry, or -1.
// TODO: cleanup (shape from jj-link/brawl fn_803295B0)
// never_inline: hkLs_toiCheckValidityOfConstraints calls it.
extern "C" int fn_803295B0(const char* self, const float* values, int count, char* const* data, float scale)
    __attribute__((never_inline));
extern "C" int fn_803295B0(const char* self, const float* values, int count, char* const* data, float scale) {
    int result = -1;
    float max = *(const float*)(self + 8) *
                *(const float*)(*data + *(const signed char*)(*(const char* const*)self + 0x1c) * 0x3c + 0x1a58);
    for (int i = 0; i < count; i++) {
        float value = scale * (float)__fabs(*values);
        if (value > max) {
            max = value;
            result = i;
        }
        values++;
    }
    return result;
}

// fn_80329E20: body from https://github.com/jj-link/brawl src/havok/fn_80329E20.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_80329E20 {
struct Flag { s8 value; Flag(bool b) : value(b) {} operator s8() const { return value; } };
struct Object {
    char pad[0xA8]; u8 type;
    Flag is7() const { return type == 7; }
    Flag is6() const { return type == 6; }
    bool valid() const { return is7() || is6(); }
};
struct Pair { char pad[4]; Object* a; Object* b; bool valid() const { return a->valid() || b->valid(); } };
struct Item { char pad[0x28]; Pair* pair; };
struct Entry { Item* item; int x; float y; };
struct Array { Entry* entries; int count; };
// TODO: cleanup (shape from jj-link/brawl fn_80329E20)
// never_inline: hkLs_localizedSolveToi calls it.
extern "C" void fn_80329E20(Array* self, int* out, int n) __attribute__((never_inline));
extern "C" void fn_80329E20(Array* self, int* out, int n) {
    Entry* e;
    for (int i = self->count - n; i < self->count; i++) {
        e = &self->entries[i];
        if (e->item->pair->valid()) {
            int index = (*out)++;
            Entry* dst = &self->entries[index];
            Entry tmp = *dst;
            *dst = *e;
            *e = tmp;
        }
    }
}
} // namespace jj_fn_80329E20

// fn_8032A36C: body from https://github.com/jj-link/brawl src/havok/fn_8032A36C.cpp (namespaced; memory singletons rebound to our names).
#include <types.h>
#include <havok/hkMemory.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkArray.h>
namespace jj_fn_8032A36C {
extern "C" int fn_802A04EC(int, int, int, int, int, void*);
extern "C" int fn_803295B0(void*, void*, int, int, float);
struct Hdr { unsigned char pad[6]; unsigned short h6; };
class Object_vptr_0 {
public:
 virtual void slot0();
 virtual void slot1();
 virtual void slot2();
 virtual int slot3();
 unsigned char pad[0x28];
 Hdr* hdr;
};
struct Obj { int a0,a4,a8; Object_vptr_0* sub; unsigned char pad[0xC]; char type; };
struct Entry { Obj* obj; int b,c; };
struct List { Entry* data; int count; };
struct Arr { Entry* data; int count,cap; };
struct Inner { unsigned char pad[8]; float f8; };
struct Ctx { Inner* inner; int a4,a8,aC,a10,a14,a18,a1C; };
struct Result { unsigned char value; Result(int v) : value(v) {} };
// TODO: cleanup (shape from jj-link/brawl fn_8032A36C)
extern "C" Result fn_8032A36C(Ctx* arg0, List* arg1, int arg2, Arr* arg3) {
 char sp8[0x400];
 Entry* out;
 Entry* e;
 int off;
 int i;
 Result ret(1);
 int r31;
 i=0; off=0;
 for (; i<arg1->count; off+=12,i++) {
  e=(Entry*)((char*)arg1->data+off);
  if(e->obj->type==4) {
   r31=fn_803295B0(e,sp8,fn_802A04EC(arg0->a4,e->b,arg0->aC,arg0->a1C,0x100,sp8),arg2,arg0->inner->f8);
   if(r31>=0) {
    if(!arg3) return Result(0);
    ret.value=0;
    if(arg3->count==(arg3->cap&0x3FFFFFFF)) hkArrayUtil::_reserveMore((hkArrayBase*)(arg3),12);
    int n=arg3->count;
    out=arg3->data+n;
    arg3->count=n+1;
    out->obj=e->obj;
    if(e->obj->sub->slot3()==11) {
     Object_vptr_0* s=e->obj->sub;
     out->b=(((int)s->hdr+0x37)&~0xF)+(r31<<5);
     out->c=((((int)s->hdr+0x37)&~0xF)+(s->hdr->h6<<5))+r31*20;
    } else { out->b=0; out->c=0; }
   }
  }
 }
 return ret;
}
} // namespace jj_fn_8032A36C

// fn_8032A22C: body from https://github.com/jj-link/brawl src/havok/fn_8032A22C.cpp (namespaced; callee rebound to our C++ name).
#include <types.h>
#include <havok/hkRotation.h>
namespace jj_fn_8032A22C {
#pragma fp_contract on
extern "C" float lbl_805A4800;
struct Vec4 { float x,y,z,w; } __attribute__((aligned(16)));
struct Data { Vec4 a,b,c,d,e,f,g,h,i; };
struct Entry { char pad[0xb0]; Data data; };
struct Container { char pad[0x38]; Entry** entries; int count; };
struct Flags { unsigned char* values; };
// TODO: cleanup (shape from jj-link/brawl fn_8032A22C)
extern "C" void fn_8032A22C(Container* self, Flags* flags) {
    float zero = lbl_805A4800;
    int offset;
    int i = 0;
    offset = 0;
    for (; i < self->count; ++i, offset += 4) {
        if (flags->values[i] != 1 && flags->values[i] != 2) continue;
        {
            Data* p = &(*(Entry**)((char*)self->entries + offset))->data;
            ((hkRotation*)(p))->set(*(const hkQuaternion*)(&p->h));
            Vec4 v;
            float nz = p->i.z, ny = p->i.y, nx = p->i.x;
            v.x = nx * p->a.x + ny * p->b.x + nz * p->c.x;
            v.y = nx * p->a.y + ny * p->b.y + nz * p->c.y;
            v.z = nx * p->a.z + ny * p->b.z + nz * p->c.z;
            v.w = zero;
            p->d.x = p->f.x - v.x;
            p->d.y = p->f.y - v.y;
            p->d.z = p->f.z - v.z;
            p->d.w = p->f.w - v.w;
        }
    }
}
} // namespace jj_fn_8032A22C

// TODO: cleanup (shape from jj-link/brawl fn_80326920)
// fn_80326920: body from https://github.com/jj-link/brawl src/havok/fn_80326920.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
#include <havok/hkSimulation.h>
namespace jj_fn_80326920 {
extern "C" {

void fn_80326920(s32 arg0, s32 *arg1, s32 arg2, unsigned char *arg3, const unsigned char *arg4) {
    s8 flag = *arg4;
    ((hkSimulation*)(arg0))->hkSimulation::resetCollisionInformationForEntities((hkEntity**)((s32)arg1), (int)(arg2), (hkWorld*)(arg3), *(hkBool*)(&flag));
    if (arg2 != 1) {
        ((hkContinuousSimulation*)arg0)->removeToiEventsOfEntities((hkEntity**)arg1, arg2);
    } else {
        ((hkContinuousSimulation*)arg0)->removeToiEventsOfEntity((hkEntity*)*arg1);
    }
}
}
} // namespace jj_fn_80326920

// TODO: cleanup (shape from jj-link/brawl fn_80327B5C)
// fn_80327B5C: body from https://github.com/jj-link/brawl src/havok/fn_80327B5C.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
#include <havok/hkSimulation.h>
namespace jj_fn_80327B5C {
typedef struct {
    int a;
    int b;
    int c;
} Tmp;

extern "C" Tmp lbl_80488CE8;

extern "C" void fn_80327B5C(int p1, int p2, int p3, int p4) {
    ((hkSimulation*)(p1))->processAgentsOfEntities((hkEntity**)(p2), (int)(p3), *(hkProcessCollisionInput*)(p4), *(hkSimulation::AgentEntryProcessFunction*)(&lbl_80488CE8), 0);
}
} // namespace jj_fn_80327B5C

// The property words of a time-of-impact event by field (the event copies them as two words).
struct hkToiEventProperties {
    u32 m_properties;
    u16 m_propertiesB;
    u8 m_propertiesC;
    u8 m_propertiesD;
};

// Queues the time of impact the agent of entry reported: when, the contact, both entities, the impact's properties
// and the contact manager (removeCollisionInformationForAgent finds the agent's events by it).
// Called out of line by the narrow phase below.
#pragma push
#pragma auto_inline off
#pragma opt_propagation off
void hkContinuousSimulation::addToiEvent(const hkProcessCollisionOutput& output, const hkAgentNnEntry& entry) {
    hkToiEvent& event = m_toiEvents.expandOne();
    event.unk00 = output.m_toi.m_time;
    event.unk0C = output.m_toi.unk24;
    event.unk20 = output.m_toi.m_contact.m_position;
    event.unk30 = output.m_toi.m_contact.m_normal;
    event.unk04[0] = (int)const_cast<hkLinkedCollidable*>(entry.m_collidable[0])->getOwner();
    event.unk04[1] = (int)const_cast<hkLinkedCollidable*>(entry.m_collidable[1])->getOwner();
    hkToiEventProperties* properties = (hkToiEventProperties*)event.unk10;
    properties->m_properties = output.m_toi.m_properties;
    properties->m_propertiesB = output.m_toi.m_propertiesB;
    properties->m_propertiesC = output.m_toi.m_propertiesC;
    properties->m_propertiesD = output.m_toi.m_propertiesD;
    event.unk18 = (u32)entry.m_contactMgr;
}
#pragma pop

// One agent of the continuous narrow phase: runs it with its own collision quality, hands new contact points to its
// contact manager and queues a reported time of impact (skipped once memory ran out).
void hkContinuousSimulation::processAgentCollideContinuous(hkAgentNnEntry* entry, hkProcessCollisionInput& input,
                                                           hkProcessCollisionOutput& output) {
    output.reset();
    input.m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[entry->m_collisionQualityIndex];
    input.m_createPredictiveAgents = input.m_collisionQualityInfo->unk10;
    hkAgentNnMachine_ProcessAgent(entry, input, output);
    if (hkMemory::getAvailableMemory() == 0) {
        hkMemory::getInstance().unk4 = 1;
    }
    if (hkMemory::getInstance().unk4 != 1) {
        if (output.isEmpty() == false) {
            entry->m_contactMgr->processContact(*entry->m_collidable[0], *entry->m_collidable[1], input, output);
        }
        if (hkBool(output.m_toi.m_time != HK_REAL_MAX)) {
            addToiEvent(output, *entry);
        }
    }
}

// TODO: clean up: the island lock calls pass the island (hkWorld declares them without parameters).
extern "C" void lockIslandForConstraintUpdate__7hkWorldFv(hkWorld* world, hkSimulationIsland* island);
extern "C" void unlockIslandForConstraintUpdate__7hkWorldFv(hkWorld* world, hkSimulationIsland* island);

// TODO: draft. The broad phase of a batch of entities with continuous agents: like the discrete one, but each aabb
// is clipped to the sphere around the end center of mass and grown by the step's center of mass motion, the broad
// phase is locked around the update and the island is locked for constraint changes while agents are removed/added.
extern "C" void fn_80326EEC(hkContinuousSimulation* simulation, hkEntity** entities, int numEntities, hkWorld* world) {
    if (numEntities != 0) {
        HK_TIMER_BEGIN_LIST("BroadPhase", "InitMem");
        hkLocalArray<hkBroadPhaseHandlePair> newPairs(world->m_unk2E8);
        hkLocalArray<hkBroadPhaseHandlePair> delPairs(world->m_unk2E8);
        {
            hkAabb* aabbs = (hkAabb*)hkThreadMemory::s_instance->allocateStack(numEntities * sizeof(hkAabb));
            hkBroadPhaseHandle** handles = (hkBroadPhaseHandle**)hkThreadMemory::s_instance->allocateStack(
                numEntities * sizeof(hkBroadPhaseHandle*));
            hkSimdReal halfTolerance = hkSimdReal(0.5f) * hkSimdReal(world->m_collisionInput->unk8);
            HK_TIMER_SPLIT_LIST_DECL("CalcAabbs");
            {
                hkMotionState* motion;
                hkEntity** entityIt = entities;
                hkAabb* aabb = aabbs;
                hkBroadPhaseHandle** handle = handles;
                for (int i = numEntities - 1; i >= 0; i--) {
                    hkEntity* entity = *entityIt;
                    motion = (hkMotionState*)entity->m_collidable.m_motion;
                    hkReal tolerance = motion->m_objectRadius * motion->m_deltaAngle.w + halfTolerance;
                    *handle = &entity->m_collidable.m_broadPhaseHandle;
                    entity->m_collidable.m_shape->getAabb(*(const hkTransform*)entity->m_collidable.m_motion,
                                                          tolerance, *aabb);
                    hkVector4 radius;
                    radius.setAll(motion->m_objectRadius + halfTolerance);
                    hkVector4 sphereMax;
                    sphereMax.setAdd4(motion->m_sweptTransform.m_centerOfMass1, radius);
                    hkVector4 sphereMin;
                    sphereMin.setSub4(motion->m_sweptTransform.m_centerOfMass1, radius);
                    aabb->m_min.setMax4(aabb->m_min, sphereMin);
                    aabb->m_max.setMin4(aabb->m_max, sphereMax);
                    hkVector4 diff;
                    diff.setSub4(motion->m_sweptTransform.m_centerOfMass0, motion->m_sweptTransform.m_centerOfMass1);
                    hkVector4 zero;
                    zero.setZero4();
                    hkVector4 minDiff;
                    minDiff.setMin4(zero, diff);
                    hkVector4 maxDiff;
                    maxDiff.setMax4(zero, diff);
                    aabb->m_min.add4(minDiff);
                    aabb->m_max.add4(maxDiff);
                    aabb++;
                    handle++;
                    entityIt++;
                }
            }
            HK_TIMER_SPLIT_LIST("3AxisSweep");
            hkBroadPhase* broadPhase = world->m_broadPhase;
            if (broadPhase->m_criticalSection != 0) {
                broadPhase->lockImplementation();
            }
            world->m_broadPhase->updateAabbs(handles, aabbs, numEntities, newPairs, delPairs);
            if (world->m_broadPhase->m_criticalSection != 0) {
                world->m_broadPhase->unlockImplementation();
            }
            hkThreadMemory::s_instance->deallocateStack(handles);
            hkThreadMemory::s_instance->deallocateStack(aabbs);
        }
        if (newPairs.getSize() + delPairs.getSize() > 0) {
            HK_TIMER_SPLIT_LIST("RemoveDup");
            hkTypedBroadPhaseDispatcher::removeDuplicates(newPairs, delPairs);
            HK_TIMER_SPLIT_LIST("RemoveAgt");
            lockIslandForConstraintUpdate__7hkWorldFv(world, entities[0]->m_simulationIsland);
            world->m_broadPhaseDispatcher->removePairs(delPairs.begin(), delPairs.getSize());
            if ((u32)(newPairs.getSize() << 10) > (u32)hkMemory::getAvailableMemory()) {
                hkMemory::getInstance().unk4 = 1;
                unlockIslandForConstraintUpdate__7hkWorldFv(world, entities[0]->m_simulationIsland);
            } else {
                HK_TIMER_SPLIT_LIST("AddAgt");
                world->m_broadPhaseDispatcher->addPairs(newPairs.begin(), newPairs.getSize(), world->m_collisionFilter);
                unlockIslandForConstraintUpdate__7hkWorldFv(world, entities[0]->m_simulationIsland);
            }
        }
        HK_TIMER_END_LIST();
    }
}

// The narrow phase of one island with continuous agents: every agent entry of the island's track is
// processed with its own quality settings; contacts go to its contact manager and times of impact become events.
// Running the heap dry stops the island. HYPOTHESIS: the name (collideIslandNarrowPhaseContinuous).
struct hkContinuousCollisionOutput : hkProcessCollisionData {
    hkContinuousCollisionOutput() { m_toi.m_time = HK_REAL_MAX; }
};
extern "C" void fn_8032786C(hkContinuousSimulation* sim, hkSimulationIsland* island, hkProcessCollisionInput& input) {
    HK_TIMER_BEGIN("NarrowPhase");
    hkContinuousCollisionOutput output;
    hkAgentNnTrack& track = island->m_agentTrack;
    for (int s = 0; s < track.m_sectors.m_size;) {
        hkAgentNnEntry* entry = (hkAgentNnEntry*)track.m_sectors[s];
        s++;
        hkAgentNnEntry* end = (s == track.m_sectors.m_size)
                                  ? (hkAgentNnEntry*)((u8*)entry + track.m_bytesUsedInLastSector)
                                  : (hkAgentNnEntry*)((u8*)entry + track.m_sectorSize);
        while (entry < end) {
            hkLinkedCollidable* collA = entry->m_collidable[0];
            hkLinkedCollidable* collB = entry->m_collidable[1];
            input.m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[entry->m_collisionQualityIndex];
            input.m_createPredictiveAgents = input.m_collisionQualityInfo->unk10;
            output.reset();
            hkAgentNnMachine_ProcessAgent(entry, input, (hkProcessCollisionOutput&)output);
            if (hkMemory::getAvailableMemory() == 0) {
                hkMemory::getInstance().unk4 = 1;
            }
            if (hkMemory::getInstance().unk4 == 1) {
                HK_TIMER_END();
                return;
            }
            if (output.isEmpty() == false) {
                entry->m_contactMgr->processContact(*collA, *collB, input, (hkProcessCollisionOutput&)output);
            }
            // TODO: clean up: the hkSimdReal local turns copy propagation off like in the target.
            hkSimdReal toiTime = output.m_toi.m_time;
            if (hkBool(toiTime != HK_REAL_MAX)) {
                sim->addToiEvent((hkProcessCollisionOutput&)output, *entry);
            }
            entry = (hkAgentNnEntry*)((u8*)entry + entry->m_size);
        }
    }
    HK_TIMER_END();
}

// Drops every pending time-of-impact event of the entity; each event's contact manager is told first.
#pragma push
#pragma auto_inline off
void hkContinuousSimulation::removeToiEventsOfEntity(hkEntity* entity) {
    for (int i = 0; i < m_toiEvents.getSize(); i++) {
        if ((hkEntity*)m_toiEvents[i].unk04[0] == entity || (hkEntity*)m_toiEvents[i].unk04[1] == entity) {
            // MATCH-ONLY: the aligned pointer turns copy propagation off as in the original (the event is reloaded).
            hkToiEvent* event __attribute__((aligned(16))) = &m_toiEvents[i];
            hkCollidable& collidableB = ((hkEntity*)event->unk04[1])->m_collidable;
            hkEntity* entityA = (hkEntity*)event->unk04[0];
            ((hkContactMgr*)event->unk18)
                ->removeToi(entityA->m_collidable, collidableB, *(hkContactPointMaterial*)&event->unk10);
            m_toiEvents.removeAt(i);
            i--;
        }
    }
}
#pragma pop

// Drops the pending time-of-impact events of a set of entities (through a pointer map of them); each event's
// contact manager is told first.
#pragma push
#pragma auto_inline off
void hkContinuousSimulation::removeToiEventsOfEntities(hkEntity** entities, int numEntities) {
    // MATCH-ONLY: a separate count keeps the insertion loop index in r31.
    const int count = numEntities;
    if (m_toiEvents.getSize() != 0) {
        hkPointerMapBase<hkUlong> entitySet;
        entitySet.reserve(count);
        for (int i = 0; i < count; i++) {
            entitySet.insert((hkUlong)entities[i], 0);
        }
        for (int i = 0; i < m_toiEvents.getSize(); i++) {
            hkToiEvent* event __attribute__((aligned(16))) = &m_toiEvents[i];
            int keyA = entitySet.findKey((hkUlong)event->unk04[0]);
            int keyB = entitySet.findKey((hkUlong)event->unk04[1]);
            bool remove = hkBool(keyA <= entitySet.m_hashMod) || hkBool(keyB <= entitySet.m_hashMod);
            if (remove) {
                hkEntity* entityB = (hkEntity*)event->unk04[1];
                hkEntity* entityA = (hkEntity*)event->unk04[0];
                ((hkContactMgr*)event->unk18)
                    ->removeToi(entityA->m_collidable, entityB->m_collidable,
                                *(hkContactPointMaterial*)&event->unk10);
                m_toiEvents.removeAt(i);
                i--;
            }
        }
    }
}
#pragma pop

// Stack scratch buffer of n elements (8 bytes; only the pointer is written). Its deleting destructor is the weak
// copy at 0x803115AC (hk3AxisSweep.o). HYPOTHESIS: the name (Havok's hkLocalBuffer) and the second word.
template <typename T>
struct hkLocalBuffer {
    static void operator delete(void* p, unsigned long nbytes) {
        hkMemory::getInstance().deallocateChunk(p, nbytes, 0x15);
    }
    hkLocalBuffer(int n) {
        m_p = (T*)hkThreadMemory::s_instance->allocateStack(n * sizeof(T));
    }
    ~hkLocalBuffer() {
        hkThreadMemory::s_instance->deallocateStack(m_p);
    }
    T& operator[](int i) { return m_p[i]; }
    T* begin() { return m_p; }
    T* m_p;      // 0x00
    int m_unk04; // 0x04 HYPOTHESIS: the size (not written in this build)
};

extern "C" bool fn_8029F0C8(int product);

// TODO: clean up: hkSolverInfo::setTauAndDamping with the stores in this function's target order (the constants
// fold through the inline's parameters). HYPOTHESIS: Havok's own order; hkWorld's constructor uses the member.
static inline void hkSolverInfo_setTauAndDamping(hkSolverInfo& info, hkReal tau, hkReal damping) {
    info.m_unk04 = tau;
    info.m_frictionTau = 0.5f * tau;
    info.m_unk08 = damping;
    info.m_dampDivTau = damping / tau;
    info.m_dampDivFrictionTau = damping / info.m_frictionTau;
    info.m_unk54 = tau / damping;
    info.m_unk5C = info.m_frictionTau / damping;
    info.m_integrateVelocityFactor.setAll(info.m_unk54);
    info.m_invIntegrateVelocityFactor.setAll(info.m_dampDivTau);
}

// hkLs_localizedSolveToi (map name, defined below): solves the bodies touched by the event locally; 1 when nothing moved.
// HYPOTHESIS: the parameter types.
extern "C" int fn_8032A4F4(const hkToiResources& toiResources, hkConstraintSolverResources& solverResources,
                           hkToiEvent& event, hkToiResourceMgr* toiResourceMgr, hkWorld* world,
                           hkArray<hkEntity*>& activatedEntities, hkLocalBuffer<u8>& entityState);

// HYPOTHESIS: the solver step values filled from the solver and step infos in an inline.
static inline void hkSolverStepValues_init(hkSolverStepValues& values, const hkSolverInfo& si, const hkStepInfo& stepInfo) {
    // HYPOTHESIS: the derived values are computed before any field is stored (the target's load order).
    hkReal unk00 = si.m_unk124;
    hkReal unk04 = si.m_unk124 * si.m_unk130;
    hkReal unk18 = si.m_unk138 * si.m_unk134;
    hkReal unk1C = si.m_unk54 * si.m_unk128;
    hkReal unk24 = si.m_unk5C * si.m_unk128;
    hkReal deltaTime = stepInfo.m_deltaTime;
    hkReal invDeltaTime = stepInfo.m_invDeltaTime;
    values.m_unk00 = unk00;
    values.m_unk04 = unk04;
    values.m_unk08 = si.m_unk128;
    values.m_unk14 = si.m_unk138;
    values.m_unk18 = unk18;
    values.m_unk38 = si.m_unk04;
    values.m_unk3C = si.m_unk08;
    values.m_unk1C = unk1C;
    values.m_unk20 = si.m_unk08;
    values.m_unk24 = unk24;
    values.m_deltaTime = deltaTime;
    values.m_invDeltaTime = invDeltaTime;
}

// HYPOTHESIS: the entity's island getter (the returned value is coloured after the other locals).
static inline hkSimulationIsland* hkEntity_getSimulationIsland(hkEntity* e) { return e->m_simulationIsland; }

// The narrow phase of the entities moved by a TOI: every agent between two entities of their island once.
// HYPOTHESIS: split into its own inline (its early return is the jump out of the nested loops) and its name.
static inline void hkContinuousSimulation_collideEntitiesNarrowPhase(hkContinuousSimulation* sim, hkEntity** activated,
    int numActivated, hkProcessCollisionInput* input) {
    hkSimulationIsland* activatedIsland = hkEntity_getSimulationIsland(activated[0]);
    int n = activatedIsland->m_entities.getSize();
    hkLocalArray<hkBool> entityDone(n);
    entityDone.m_size = n;
    hkString::memSet(entityDone.begin(), 0, n);
    hkContinuousCollisionOutput output;
    for (int i = 0; i < numActivated; i++) {
        hkEntity* entity = activated[i];
        entityDone[entity->m_storageIndex] = true;
        hkArray<hkLinkedCollidable::CollisionEntry>& entries = entity->m_collidable.m_collisionEntries;
        for (int j = 0; j < entries.getSize(); j++) {
            hkLinkedCollidable::CollisionEntry& ce = entries[j];
            hkEntity* partner = (hkEntity*)((char*)ce.m_partner + ce.m_partner->m_ownerOffset);
            if (partner->m_simulationIsland == activatedIsland &&
                entityDone[partner->m_storageIndex]) {
                continue;
            }
            hkAgentNnEntry* entry = ce.m_agentEntry;
            output.reset();
            input->m_collisionQualityInfo =
                &input->m_dispatcher->m_collisionQualityInfo[entry->m_collisionQualityIndex];
            input->m_createPredictiveAgents = input->m_collisionQualityInfo->unk10;
            hkAgentNnMachine_ProcessAgent(entry, *input, (hkProcessCollisionOutput&)output);
            if (hkMemory::getAvailableMemory() == 0) {
                hkMemory::getInstance().unk4 = 1;
            }
            if (hkMemory::getInstance().unk4 == 1) {
                return;
            }
            if (output.isEmpty() == false) {
                entry->m_contactMgr->processContact(*entry->m_collidable[0], *entry->m_collidable[1],
                                                    *input, (hkProcessCollisionOutput&)output);
            }
            if (hkBool(output.m_toi.m_time != HK_REAL_MAX)) {
                sim->addToiEvent((hkProcessCollisionOutput&)output, *entry);
            }
        }
    }
}

// HYPOTHESIS: inline and name: broad phase of the moved entities, then their narrow phase unless memory ran out.
static inline void hkContinuousSimulation_collideEntities(hkContinuousSimulation* sim, hkEntity** activated,
    int numActivated, hkProcessCollisionInput* input, hkWorld* world) {
    if (numActivated != 0) {
        fn_80326EEC(sim, activated, numActivated, world);
        if (hkMemory::getInstance().unk4 != 1) {
            hkContinuousSimulation_collideEntitiesNarrowPhase(sim, activated, numActivated, input);
        }
    }
}

// Drops the pending events of the island's entities moved by the local solver. HYPOTHESIS: inline and name.
static inline void hkContinuousSimulation_removeSolvedToiEvents(hkArray<hkToiEvent>& toiEvents, hkSimulationIsland* island,
    hkLocalBuffer<u8>& entityState) {
    for (int i = toiEvents.getSize() - 1; i >= 0; i--) {
        hkToiEvent& ev = toiEvents[i];
        hkEntity* a = (hkEntity*)ev.unk04[0];
        hkEntity* b;
        if ((a->m_simulationIsland == island && entityState[a->m_storageIndex] == 8) ||
            ((b = (hkEntity*)ev.unk04[1])->m_simulationIsland == island && entityState[b->m_storageIndex] == 8)) {
            hkToiEvent& e = toiEvents[i];
            hkEntity* entityB = (hkEntity*)e.unk04[1];
            hkEntity* entityA = (hkEntity*)e.unk04[0];
            ((hkContactMgr*)e.unk18)
                ->removeToi(entityA->m_collidable, entityB->m_collidable, *(hkContactPointMaterial*)&e.unk10);
            toiEvents[i] = toiEvents[--toiEvents.m_size];
        }
    }
}

// Steps the world through one time-of-impact event: the bodies of the event's island are solved locally with a
// one-step solver (tau 0.5, damping 1.4), the events of the bodies that moved are dropped, and the moved bodies are
// collided again (continuous broad and narrow phase over their collision entries) up to the current time.
// HYPOTHESIS: the entity state value 8 marks a body moved by the local solver (fn_80329F48 tests the same value).
// TODO: draft.
void hkContinuousSimulation::simulateToi(hkWorld* world, hkToiEvent& event, hkReal physicsDeltaTime) {
    if (!(bool)s_hkContinuousSimulation_unk) {
        s_hkContinuousSimulation_unk = fn_8029F0C8(3);
        if (!(bool)s_hkContinuousSimulation_unk) {
            return;
        }
    }
    hkToiResources toiResources;
    toiResources.unk00 = 2;
    toiResources.unk04 = 1000;
    toiResources.unk08 = 1000;
    toiResources.unk0C = 1000;
    toiResources.unk10 = 4;
    toiResources.unk14 = 4;
    toiResources.m_stackBlock = 0;
    toiResources.m_stackBlockSize = 0;
    if (m_toiResourceMgr->beginToiAndSetupResources(&event, &m_toiEvents, toiResources) == HK_FAILURE) {
        return;
    }
    world->m_lockCount++;

    hkStepInfo stepInfo;
    stepInfo.m_startTime = event.unk00;
    stepInfo.m_endTime = world->m_simulation->m_unk14;
    stepInfo.m_deltaTime = stepInfo.m_endTime - stepInfo.m_startTime;
    stepInfo.m_invDeltaTime = 1.0f / stepInfo.m_deltaTime;

    hkSolverInfo solverInfo = world->m_dynamicsStepInfo.m_solverInfo;
    solverInfo.m_unk12C = 1;
    solverInfo.m_unk130 = 1;
    solverInfo.m_unk138 = 1.0f;
    solverInfo.m_unk124 = physicsDeltaTime;
    solverInfo.m_unk128 = 1.0f / physicsDeltaTime;
    solverInfo.m_unk10.setZero4();
    solverInfo.m_unk20.setZero4();
    hkSolverInfo_setTauAndDamping(solverInfo, 0.5f, 1.4f);

    hkSolverStepValues values;
    hkSolverStepValues_init(values, solverInfo, stepInfo);
    hkConstraintSolverResources solverResources;
    hkConstraintSolverSetup::initializeSolverState(stepInfo, solverInfo, (const hkConstraintQueryIn&)values,
                                                   toiResources.m_stackBlock, toiResources.m_stackBlockSize,
                                                   solverResources);

    HK_TIMER_BEGIN_LIST("TOI", "SolveToi");
    hkEntity* entityA = (hkEntity*)event.unk04[0];
    hkSimulationIsland* island =
        entityA->isFixed() == false ? entityA->m_simulationIsland : ((hkEntity*)event.unk04[1])->m_simulationIsland;
    {
    int numIslandEntities = island->m_entities.getSize();
    hkLocalBuffer<u8> entityState(numIslandEntities);
    hkString::memSet(entityState.begin(), 0, numIslandEntities);
    hkInplaceArray<hkEntity*, 64> activatedEntities;

    int result = fn_8032A4F4(toiResources, solverResources, event, m_toiResourceMgr, world, activatedEntities,
                             entityState);
    ((hkConstraintSolverSetup*)&solverResources)->shutdownSolver();
    {
        hkEntity* entityB = (hkEntity*)event.unk04[1];
        hkEntity* entityA = (hkEntity*)event.unk04[0];
        ((hkContactMgr*)event.unk18)
            ->removeToi(entityA->m_collidable, entityB->m_collidable, *(hkContactPointMaterial*)&event.unk10);
    }

    if (result == 0) {
        HK_TIMER_SPLIT_LIST("EvtCleanup");
        hkContinuousSimulation_removeSolvedToiEvents(m_toiEvents, island, entityState);
        HK_TIMER_SPLIT_LIST("Collide");
        hkStepInfo collideStepInfo(event.unk00, m_unk14);
        world->m_collisionInput->m_stepInfo = collideStepInfo;
        hkContinuousSimulation_collideEntities(this, activatedEntities.begin(), activatedEntities.getSize(),
                                               world->m_collisionInput, world);
    }
    }
    m_toiResourceMgr->endToiAndFreeResources(&event, &m_toiEvents, toiResources);
    world->unlockAndAttemptToExecutePendingOperations();
    HK_TIMER_END_LIST();
}

namespace fn_80329F48_types {
struct BodyPair { char pad[4]; hkEntity* a; hkEntity* b; };
struct Item { char pad[0x28]; BodyPair* pair; };
struct Entry { Item* item; int x; float y; };
struct Array { Entry* entries; int count; };
// Moves the entries from *out on whose two bodies are both marked 8 (activated) in the state table to the front
// (at *out, which is advanced). HYPOTHESIS: the types (the shapes of fn_80329E20's).
// Stand-in for hkAlgorithm::swap (HYPOTHESIS: the original swaps through a reference-taking helper like this one).
template <typename T> inline void swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

// never_inline: hkLs_localizedSolveToi calls it.
extern "C" void fn_80329F48(Array* self, int* out, hkArray<u8>* entityState) __attribute__((never_inline));
extern "C" void fn_80329F48(Array* self, int* out, hkArray<u8>* entityState) {
    Entry* e;
    for (int i = *out; i < self->count; i++) {
        e = &self->entries[i];
        if ((*entityState)[e->item->pair->a->m_storageIndex] == 8 && (*entityState)[e->item->pair->b->m_storageIndex] == 8) {
            int index = (*out)++;
            swap(self->entries[index], *e);
        }
    }
}
} // namespace fn_80329F48_types

// The part of the local solver's state read here: the base of its velocity accumulators. HYPOTHESIS: the type.
struct hkLsSolverState {
    u8 unk00[0xC];        // 0x00
    char* m_accumulators; // 0x0C
};

// hkLs_setAccumulatorVelocities: copies each entity's velocities into its solver accumulator; the angular velocity
// is rotated into the accumulator's frame unless that frame is the identity. HYPOTHESIS: the parameter types.
// never_inline: hkLs_localizedSolveToi calls it.
extern "C" void fn_8032A008(hkLsSolverState* state, hkArray<hkEntity*>& entities) __attribute__((never_inline));
extern "C" void fn_8032A008(hkLsSolverState* state, hkArray<hkEntity*>& entities) {
    for (int i = 0; i < entities.getSize(); i++) {
        hkEntity* entity = entities[i];
        // MATCH-ONLY: the aligned pointer turns copy propagation off as in the original.
        hkVelocityAccumulator* acc __attribute__((aligned(16))) =
            (hkVelocityAccumulator*)hkAddByteOffset(state->m_accumulators, entity->m_solverData);
        acc->m_linearVel = entity->m_motion.m_linearVelocity;
        if (acc->m_matrixIsIdentity) {
            acc->m_angularVel = entity->m_motion.m_angularVelocity;
        } else {
            hkRotation& coreFromWorld = *(hkRotation*)&acc->unk50;
            acc->m_angularVel.setRotatedDir(coreFromWorld, entity->m_motion.m_angularVelocity);
        }
    }
}

// hkLs_backstepAndFreezeEntireIsland: moves every entity of the island back to the given time and freezes its swept
// transform there (start = end, the step running from that time to the simulation's end time); entities not yet
// marked 8 (activated) in the state table are added to the activated list and marked. HYPOTHESIS: parameter types.
extern "C" void fn_8032A0EC(hkSimulationIsland* island, hkArray<u8>* entityState, hkArray<hkEntity*>& activated, hkReal time) {
    // MATCH-ONLY: the aligned local turns copy propagation off.
    int dummy __attribute__((aligned(16))) = 0;
    hkMotionState* msp; // TODO: clean up (declared first for the register order; pushBack compare left)
    hkEntity* entity;
    for (int i = 0; i < island->m_entities.getSize(); i++) {
        entity = island->m_entities[i];
        msp = &entity->m_motion.m_motionState;
        hkMotionState& ms = *msp;
        hkSweptTransformUtil::backStepMotionState(time, ms);
        if ((*entityState)[i] != 8) {
            activated.pushBack(entity);
            (*entityState)[i] = 8;
        }
        hkSweptTransform& st = ms.m_sweptTransform;
        st.m_centerOfMass0(0) = st.m_centerOfMass1(0);
        st.m_centerOfMass0(1) = st.m_centerOfMass1(1);
        st.m_centerOfMass0(2) = st.m_centerOfMass1(2);
        st.m_rotation0 = st.m_rotation1;
        st.m_centerOfMass0(3) = time;
        st.m_centerOfMass1(3) = 1.0f / (island->m_world->m_simulation->m_unk14 - time);
    }
}









// hkLs_updateEntityManifolds: re-runs, at the given time, the agents of the entity whose collision quality is at most
// the given one, skipping partners already activated (state 8); a movable partner not yet touched (state 0) is first
// moved to that time and marked 1. The input's step is changed for this and restored at the end.
// HYPOTHESIS: the parameter types and the meaning of the states.
extern "C" void fn_8032931C(hkEntity* entity, int maxQuality, hkProcessCollisionInput& input, hkArray<u8>* entityState,
                            hkReal time) {
    hkStepInfo savedStepInfo = input.m_stepInfo;
    input.m_stepInfo.m_endTime = time;
    input.m_stepInfo.m_deltaTime = input.m_stepInfo.m_endTime - input.m_stepInfo.m_startTime;
    if (input.m_stepInfo.m_deltaTime > 0.0f) {
        input.m_stepInfo.m_invDeltaTime = 1.0f / input.m_stepInfo.m_deltaTime;
    } else {
        input.m_stepInfo.m_invDeltaTime = 0.0f;
    }
    for (int i = 0; i < entity->m_collidable.m_collisionEntries.getSize(); i++) {
        hkLinkedCollidable::CollisionEntry& entry = entity->m_collidable.m_collisionEntries[i];
        if (hkBool(maxQuality <= (u8)entry.m_agentEntry->m_collisionQualityIndex)) {
            hkEntity* partner = (hkEntity*)((char*)entry.m_partner + entry.m_partner->m_ownerOffset);
            bool process = partner->isFixed() || (*entityState)[partner->m_storageIndex] != 8;
            if (process) {
                if (!(bool)partner->isFixed()) {
                    u8& state = (*entityState)[partner->m_storageIndex];
                    if (state == 0) {
                        state = 1;
                        hkMotionState& ms = partner->m_motion.m_motionState;
                        hkSweptTransformUtil::lerp2(ms.m_sweptTransform, time, ms.m_transform);
                    }
                }
                hkAgentNnEntry* agent = entry.m_agentEntry;
                hkProcessCollisionData output;
                output.reset();
                input.m_collisionQualityInfo = &input.m_dispatcher->m_collisionQualityInfo[5];
                input.m_createPredictiveAgents = input.m_dispatcher->m_collisionQualityInfo[agent->m_collisionQualityIndex].unk10;
                hkAgentNnMachine_ProcessAgent(agent, input, (hkProcessCollisionOutput&)output);
                if (!(bool)output.isEmpty()) {
                    // TODO: clean up: collidable B read first (the target's load order).
                    hkCollidable* cb = agent->m_collidable[1];
                    agent->m_contactMgr->processContact(*agent->m_collidable[0], *cb, input,
                                                        (hkProcessCollisionOutput&)output);
                }
            }
        }
    }
    input.m_stepInfo = savedStepInfo;
}

// Adds the constraint of ci to the constraints to check unless its partner of entity is already activated (8); a
// movable partner not yet activated (state below 2) is activated (moved to the time first if untouched) and marked 2.
// Fixed partners always add the constraint.
static inline void hkLs_toiActivateConstraint(hkEntity* entity, hkConstraintInternal* const ci, int maxPriority, hkArray<u8>* entityState,
                                              hkArray<hkEntity*>& activatedEntities,
                                              hkArray<hkConstraintInstance*>& constraintsToCheck, hkReal time) {
    // TODO: clean up: the pushes bind to the constraint field itself (m_unk00 is untyped), so it is read after the
    // capacity check; the comparison goes through (u8) and (char) before the hkBool test.
    hkConstraintInstance* instance = (hkConstraintInstance*)ci->m_unk00;
    if (hkBool((char)(u8)((u8)instance->m_priority >= maxPriority))) {
        hkEntity* other = (hkEntity*)(ci->m_unk04[0] ^ ci->m_unk04[1] ^ (hkUlong)entity);
        if (other->isFixed()) {
            constraintsToCheck.pushBack(*(hkConstraintInstance**)&ci->m_unk00);
        } else if ((*entityState)[other->m_storageIndex] != 8) {
            constraintsToCheck.pushBack(*(hkConstraintInstance**)&ci->m_unk00);
            if ((*entityState)[other->m_storageIndex] < 2) {
                activatedEntities.pushBack(other);
                if ((*entityState)[other->m_storageIndex] == 0) {
                    (*entityState)[other->m_storageIndex] = 1;
                    hkMotionState& ms = other->getMotion()->m_motionState;
                    hkSweptTransformUtil::lerp2(ms.m_sweptTransform, time, ms.m_transform);
                }
                (*entityState)[other->m_storageIndex] = 2;
            }
        }
    }
}

extern "C" int fn_802A04EC(int, int, int, int, int, void*);

// TODO: draft. hkLs_toiCheckValidityOfConstraints: the velocity accumulators of the entities are set to their
// motion over the step (saved and restored around the check); each constraint entry from *firstUnchecked on whose
// constraint priority is at least maxPriority and whose partner is not activated yet (state 4: moved to the front
// right away) is checked through its jacobians; a violated one activates the partner (state 4, appended) and is
// moved to the front. HYPOTHESIS: the names and the parameter types.
struct hkLsConstraintEntry {
    hkConstraintInstance* m_constraint; // 0x00
    int m_unk04;                        // 0x04
    hkReal m_unk08;                     // 0x08
};
struct hkLsToiContext {
    struct Info {
        u8 pad[8];
        hkReal m_unk08;
    }* m_info;     // 0x00
    int m_unk04;   // 0x04
    int m_unk08;   // 0x08
    u8* m_accumulators; // 0x0C
    int m_unk10[3];
    int m_unk1C;   // 0x1C
};
extern "C" void fn_8032961C(hkLsToiContext* context, int velocityLimit, hkArray<hkLsConstraintEntry>& constraints,
                            int* firstUnchecked, int maxPriority, hkArray<u8>* entityState, hkArray<hkEntity*>& entities,
                            hkArray<hkEntity*>& activatedEntities) {
    char jacobians[0x400];
    hkVector4* saved = (hkVector4*)hkThreadMemory::s_instance->allocateStack(entities.getSize() * 0x20);
    {
        hkVector4* s = saved;
        for (int i = 0; i < entities.getSize(); i++) {
            hkEntity* entity = entities[i];
            hkVector4* acc = (hkVector4*)hkAddByteOffset(context->m_accumulators, entity->m_solverData);
            s[0] = acc[1];
            s[1] = acc[2];
            s += 2;
            hkMotionState& ms = entity->getMotion()->m_motionState;
            acc[1].setSub4(ms.m_sweptTransform.m_centerOfMass1, ms.m_sweptTransform.m_centerOfMass0);
            acc[1].mul4(ms.m_sweptTransform.m_centerOfMass1.w);
            hkReal invDt = ms.m_sweptTransform.m_centerOfMass1.w;
            acc[2].x = invDt * ms.m_deltaAngle.x;
            acc[2].y = invDt * ms.m_deltaAngle.y;
            acc[2].z = invDt * ms.m_deltaAngle.z;
            acc[2].w = invDt * ms.m_deltaAngle.w;
        }
    }
    for (int i = *firstUnchecked; i < constraints.getSize(); i++) {
        hkLsConstraintEntry& entry = constraints[i];
        if (hkBool((u8)entry.m_constraint->m_priority >= maxPriority)) {
            hkEntity** pair = (hkEntity**)((u8*)entry.m_constraint->m_internal + 4);
            hkEntity* other = pair[(*entityState)[pair[0]->m_storageIndex] == 8];
            if ((*entityState)[other->m_storageIndex] == 4) {
                hkLsConstraintEntry& first = constraints[(*firstUnchecked)++];
                hkLsConstraintEntry tmp = first;
                first = entry;
                entry = tmp;
            } else {
                int n = fn_802A04EC(context->m_unk04, entry.m_unk04, (int)context->m_accumulators, context->m_unk1C,
                                    0x100, jacobians);
                hkBool ok = fn_803295B0((const char*)&entry, (const float*)jacobians, n, (char* const*)velocityLimit, context->m_info->m_unk08) == -1;
                if (ok == false) {
                    (*entityState)[other->m_storageIndex] = 4;
                    activatedEntities.pushBack(other);
                    hkLsConstraintEntry* first;
                    hkLsConstraintEntry* cur = &constraints[i];
                    first = &constraints[(*firstUnchecked)++];
                    hkLsConstraintEntry tmp = *first;
                    *first = *cur;
                    *cur = tmp;
                }
            }
        }
    }
    {
        hkVector4* s = saved;
        for (int i = 0; i < entities.getSize(); i++) {
            hkVector4* acc = (hkVector4*)hkAddByteOffset(context->m_accumulators, entities[i]->m_solverData);
            acc[1] = s[0];
            acc[2] = s[1];
            s += 2;
        }
    }
    hkThreadMemory::s_instance->deallocateStack(saved);
}

// TODO: draft. hkLs_toiActivateEntitiesAndCheckConstraints: each entity is moved to the time (if untouched),
// marked activated (8) and its manifolds updated; the constraints linking it to other entities are collected and
// their movable partners activated. HYPOTHESIS: the parameter types.
extern "C" void fn_80329A50(hkProcessCollisionInput& input, int maxPriority, hkArray<hkEntity*>& entities,
                            hkArray<u8>* entityState, hkArray<hkEntity*>& activatedEntities,
                            hkArray<hkConstraintInstance*>& constraintsToCheck, hkReal time) {
    for (int i = 0; i < entities.getSize(); i++) {
        hkEntity* entity = entities[i];
        if ((*entityState)[entity->m_storageIndex] == 0) {
            (*entityState)[entity->m_storageIndex] = 1;
            hkMotionState& ms = entity->getMotion()->m_motionState;
            hkSweptTransformUtil::lerp2(ms.m_sweptTransform, time, ms.m_transform);
        }
        (*entityState)[entity->m_storageIndex] = 8;
        fn_8032931C(entity, maxPriority, input, entityState, time);
        for (int j = 0; j < entity->m_constraintsMaster.getSize(); j++) {
            hkLs_toiActivateConstraint(entity, &entity->m_constraintsMaster[j], maxPriority, entityState,
                                       activatedEntities, constraintsToCheck, time);
        }
        for (int j = 0; j < entity->m_constraintsSlave.getSize(); j++) {
            hkLs_toiActivateConstraint(entity, (hkConstraintInternal*)entity->m_constraintsSlave[j]->m_internal,
                                       maxPriority, entityState, activatedEntities, constraintsToCheck, time);
        }
    }
}

// collideEntitiesBroadPhaseContinuous (fn_80326EEC, below). HYPOTHESIS: the parameter types.
extern "C" void fn_80326EEC(hkContinuousSimulation* simulation, hkEntity** entities, int numEntities, hkWorld* world);

extern "C" void fn_80327B5C(int p1, int p2, int p3, int p4);

// Moves the entities back to the simulation time, re-integrates them over the current step and collides them again
// (broad phase, then the continuous narrow phase), with the collision input's step set to this simulation's step for
// the duration. Queued while the world is locked.
void hkContinuousSimulation::reintegrateAndRecollideEntities(hkEntity** entities, int numEntities, hkWorld* world) {
    if (world->areCriticalOperationsLocked()) {
        hkWorldOperation::BatchOperation op;
        op.m_type = hkWorldOperation::ENTITY_BATCH_REINTEGRATE_AND_RECOLLIDE;
        op.m_objects = (void**)entities;
        op.m_count = numEntities;
        world->queueOperation(&op);
        return;
    }
    world->lockCriticalOperations();
    hkStepInfo savedStepInfo = world->m_collisionInput->m_stepInfo;
    hkStepInfo stepInfo(m_unk10, m_unk14);
    world->m_collisionInput->m_stepInfo = stepInfo;
    for (int i = 0; i < numEntities; i++) {
        hkSweptTransformUtil::backStepMotionState(m_unk10, entities[i]->m_motion.m_motionState);
    }
    hkRigidMotionUtil::hkRigidMotionUtilStep(stepInfo, entities, numEntities, HK_OFFSET_OF(hkEntity, m_motion));
    resetCollisionInformationForEntities(entities, numEntities, world, false);
    fn_80326EEC(this, entities, numEntities, world);
    fn_80327B5C((int)this, (int)entities, numEntities, (int)world->m_collisionInput);
    world->unlockAndAttemptToExecutePendingOperations();
    world->m_collisionInput->m_stepInfo = savedStepInfo;
}

#include <havok/hkContactPoint.h>
#include <havok/hkDynamicsContactMgr.h>
#include <havok/hkSimpleConstraintUtil.h>

// Same declaration as in hkConstraintInstance.cpp (the class has no header yet).
struct hkSimpleCollisionResponse {
    struct SolveSingleOutput {
        hkReal m_impulse;            // 0x00
        hkReal m_velocityKeyframedA; // 0x04
        hkReal m_velocityKeyframedB; // 0x08
    };

    static void solveSingleContact(const hkContactPoint& cp, hkReal time, hkSimpleConstraintUtilCollideParams& params,
                                   hkMotion* bodyA, hkMotion* bodyB, hkDynamicsContactMgr* contactMgr,
                                   SolveSingleOutput& output);
};

extern "C" const float lbl_805A4800;
extern "C" const float lbl_805A4828;
extern "C" const float lbl_805A482C;
extern "C" const float lbl_805A4830;

static inline hkBool hkLs_isFixedOrKeyframed(hkEntity* e) {
    return e->getMotion()->m_type == hkMotion::MOTION_FIXED || e->getMotion()->m_type == hkMotion::MOTION_KEYFRAMED;
}

// hkLs_doSimpleCollisionResponse (map name): resolves the event with one contact impulse and queues the bodies to
// activate. HYPOTHESIS: the first parameter (unused; Havok passes the world).
// TODO: clean up: the hkSimdReal local turns copy propagation off (the target materialises every hkBool test) and
// the aligned params local gives the target's 16-byte aligned frame.
extern "C" void fn_80328E50(void* world, const hkToiEvent& event, hkReal rotateNormal, hkArray<hkEntity*>& toBeActivated) {
    hkSimpleCollisionResponse::SolveSingleOutput out;
    hkEntity* body[2];
    hkMotion* motion[2];
    body[0] = (hkEntity*)event.unk04[0];
    body[1] = (hkEntity*)event.unk04[1];
    motion[0] = body[0]->getMotion();
    motion[1] = body[1]->getMotion();

    hkSimpleConstraintUtilCollideParams params __attribute__((aligned(16)));
    // TODO: clean up: the contact normal is copied into the first 0x10 bytes.
    *(hkVector4*)params.unk00 = event.unk30;
    hkSimdReal friction = lbl_805A482C * ((const u16*)event.unk10)[2];
    hkReal restitution = lbl_805A4830 * ((const u8*)event.unk10)[6];
    params.m_maxApproachSpeed = event.unk0C;
    params.m_extraSeparatingVelocity = lbl_805A4828;
    params.m_friction = friction;
    params.m_restitution = restitution;
    params.m_rollingFriction = rotateNormal;

    hkSimpleCollisionResponse::solveSingleContact((const hkContactPoint&)event.unk20, event.unk00, params, motion[0],
                                                  motion[1], (hkDynamicsContactMgr*)event.unk18, out);

    if (out.m_velocityKeyframedA < lbl_805A4800 && out.m_velocityKeyframedB < lbl_805A4800) {
        if (!(bool)hkLs_isFixedOrKeyframed(body[0])) {
            toBeActivated.pushBackUnchecked(body[0]);
        }
        if (!(bool)hkLs_isFixedOrKeyframed(body[1])) {
            toBeActivated.pushBackUnchecked(body[1]);
        }
    } else if (out.m_velocityKeyframedA < lbl_805A4800 && out.m_velocityKeyframedB >= lbl_805A4800) {
        if (!(bool)hkLs_isFixedOrKeyframed(body[0])) {
            toBeActivated.pushBackUnchecked(body[0]);
        } else {
            toBeActivated.pushBackUnchecked(body[1]);
        }
    } else if (out.m_velocityKeyframedA >= lbl_805A4800 && out.m_velocityKeyframedB < lbl_805A4800) {
        if (!(bool)hkLs_isFixedOrKeyframed(body[1])) {
            toBeActivated.pushBackUnchecked(body[1]);
        } else {
            toBeActivated.pushBackUnchecked(body[0]);
        }
    } else {
        if (hkLs_isFixedOrKeyframed(body[0]) ||
            (!(bool)hkLs_isFixedOrKeyframed(body[1]) && out.m_velocityKeyframedA > out.m_velocityKeyframedB)) {
            toBeActivated.pushBackUnchecked(body[1]);
        } else {
            toBeActivated.pushBackUnchecked(body[0]);
        }
    }
}

#include <havok/hkWorldAgentUtil.h>
#include <havok/hkSolver.h>

// One entry per constraint handed to the solver (12 bytes; same declaration as in hkConstraintSolverSetup.cpp).
struct hkConstraintSchemaInfo {
    hkConstraintInstance* m_constraint; // 0x00
    void* m_schema;                     // 0x04
    hkReal m_allowedPenetrationDepth;   // 0x08
};

// The two answers of the TOI resource manager the local solver asks (slots 0x14 and 0x18; 2 means give up and back
// step the island). HYPOTHESIS: the parameter (the violated constraints) and the return type; the header declares
// the slots after the map names, without parameters.
struct hkLsToiResourceMgrView : hkReferencedObject {
    virtual int slot10();
    virtual int cannotSolve(hkArray<hkConstraintSchemaInfo>& violatedConstraints); // 0x14
    virtual int resourcesDepleted();                                               // 0x18
};

// hkSolver's solve over the regions of the solver resources (hkSolver.o). HYPOTHESIS: the parameter types.
extern "C" void fn_802987AC(const hkSolverInfo* info, char* a, char* b, char* c, char* d);
// hkConstraintSolverSetup::internalIsMemoryOkForNewAccumulators (hkConstraintSolverSetup.o).
extern "C" hkBool fn_802E09D8(hkConstraintSolverResources& s, hkEntity** entities, int numEntities);
// hkConstraintSolverSetup.o: resets the solver's result region (1: keep the current results). HYPOTHESIS: the role.
extern "C" void fn_802E0D84(hkConstraintSolverResources& s, int arg);

// hkLs_toiCheckFinalValidityOfCriticalConstraints (fn_8032A36C, above, declared there with other types): whether
// the forced constraints hold; the violated ones are appended to the last argument when given.
typedef hkBool (*hkLs_toiCheckFinalValidityFunc)(hkConstraintSolverResources* s,
                                                 hkArray<hkConstraintSchemaInfo>* constraintStatus,
                                                 hkProcessCollisionInput* input,
                                                 hkArray<hkConstraintSchemaInfo>* violatedConstraints);
#define hkLs_toiCheckFinalValidityOfCriticalConstraints ((hkLs_toiCheckFinalValidityFunc)jj_fn_8032A36C::fn_8032A36C)

// Puts the transform of the motion state at the end of its swept transform.
static inline void hkLs_setTransformAtT1(hkMotionState& ms) {
    ms.m_transform.m_rotation.set(ms.m_sweptTransform.m_rotation1);
    hkVector4 centerShift;
    centerShift._setRotatedDir(ms.m_transform.m_rotation, ms.m_sweptTransform.m_centerOfMassLocal);
    ms.m_transform.m_translation.setSub4(ms.m_sweptTransform.m_centerOfMass1, centerShift);
}

// hkLs_localizedSolveToi (map name): the contact manager of the event picks the bodies to activate; when it picks
// none the two bodies are put at the end of the step and 1 is returned. Otherwise the system to solve grows round
// by round (entities and constraints touched by the activated bodies, checked against the resource limits) and is
// solved; the forced constraints are solved again until they hold. The bodies that moved are integrated over the
// rest of the step and returned in activatedEntities. Gives up (backsteps the whole island, 0) when the resource
// manager says so. HYPOTHESIS: the parameter types and the state values (2: picked, 1: touched, 8: activated).
// TODO: draft (98.9%: register numbers in the round loop).
extern "C" int fn_8032A4F4(const hkToiResources& toiResources, hkConstraintSolverResources& solverResources,
                           hkToiEvent& event, hkToiResourceMgr* toiResourceMgr, hkWorld* world,
                           hkArray<hkEntity*>& activatedEntities, hkLocalBuffer<u8>& entityState) {
    hkInplaceArray<hkConstraintSchemaInfo, 64> constraintStatus;
    hkEntity* firstActivated[2];
    int numCheckedConstraints = 0;
    hkSimulationIsland* island;
    if (((hkEntity*)event.unk04[0])->isFixed() == false) {
        island = ((hkEntity*)event.unk04[0])->m_simulationIsland;
    } else {
        island = ((hkEntity*)event.unk04[1])->m_simulationIsland;
    }

    HK_TIMER_SPLIT_LIST("2BodyCollide");
    hkLocalArray<hkEntity*> entities(island->m_entities.getSize());
    // TODO: clean up (match-only: the const view keeps the test from sharing the entity load with the push)
    if (((hkEntity*)((const hkToiEvent&)event).unk04[0])->isFixed() == false) {
        entities.pushBackUnchecked((hkEntity*)event.unk04[0]);
        hkMotionState& ms = ((hkEntity*)event.unk04[0])->m_motion.m_motionState;
        hkSweptTransformUtil::lerp2(ms.m_sweptTransform, event.unk00, ms.m_transform);
        entityState[((hkEntity*)event.unk04[0])->m_storageIndex] = 2;
    }
    if (((hkEntity*)((const hkToiEvent&)event).unk04[1])->isFixed() == false) {
        entities.pushBackUnchecked((hkEntity*)event.unk04[1]);
        hkMotionState& ms = ((hkEntity*)event.unk04[1])->m_motion.m_motionState;
        hkSweptTransformUtil::lerp2(ms.m_sweptTransform, event.unk00, ms.m_transform);
        entityState[((hkEntity*)event.unk04[1])->m_storageIndex] = 2;
    }

    hkInplaceArray<hkEntity*, 64> toBeActivated;
    ((hkContactMgr*)event.unk18)->processToi(&event, world->m_toiCollisionResponseRotateNormal, &toBeActivated);
    if (toBeActivated.getSize() == 0) {
        if (((hkEntity*)event.unk04[0])->isFixed() == false) {
            hkLs_setTransformAtT1(((hkEntity*)event.unk04[0])->m_motion.m_motionState);
        }
        if (((hkEntity*)event.unk04[1])->isFixed() == false) {
            hkLs_setTransformAtT1(((hkEntity*)event.unk04[1])->m_motion.m_motionState);
        }
        return 1;
    }

    firstActivated[0] = toBeActivated[0];
    firstActivated[1] = toBeActivated.getSize() > 1 ? toBeActivated[1] : 0;

    hkSolver::hkSolveUpload();
    hkConstraintSolverSetup::internalAddAccumulators(solverResources, entities.begin(), entities.getSize());

    hkInplaceArray<hkEntity*, 64> newEntities;
    int tooMany3;
    int tooMany2;
    int tooMany;
    int tooMuch;
    int numRounds = toiResources.unk10;
    hkInplaceArray<hkConstraintInstance*, 64> newConstraints;
    hkBool firstRound = true;
    for (; numRounds > 0; numRounds--) {
        do {
            HK_TIMER_SPLIT_LIST("ExpandSystem");
            newConstraints.clear();
            newEntities.clear();
            int firstUnchecked = numCheckedConstraints;
            if (firstRound == false) {
                if (firstUnchecked >= constraintStatus.getSize()) {
                    break;
                }
                toBeActivated.clear();
                fn_8032961C((hkLsToiContext*)&solverResources, (int)world->m_collisionInput,
                            (hkArray<hkLsConstraintEntry>&)constraintStatus, &firstUnchecked, toiResources.unk00,
                            (hkArray<u8>*)&entityState, entities, toBeActivated);
                if (toBeActivated.getSize() == 0) {
                    break;
                }
            }
            fn_80329A50(*world->m_collisionInput, toiResources.unk00, toBeActivated, (hkArray<u8>*)&entityState,
                        newEntities, newConstraints, event.unk00);
            firstRound = false;

            HK_TIMER_SPLIT_LIST("buildAcc+Jac");
            // TODO: clean up (match-only: four flags, each set when the check before it passed)
            tooMany3 = 1;
            tooMany2 = 1;
            tooMany = 1;
            tooMuch = 1;
            if (fn_802E09D8(solverResources, newEntities.begin(), newEntities.getSize())) {
                if (hkConstraintSolverSetup::internalIsMemoryOkForNewJacobianElements(
                        solverResources, newConstraints.begin(), newConstraints.getSize())) {
                    tooMuch = 0;
                }
            }
            if (!tooMuch && toiResources.unk0C >= constraintStatus.getSize() + newConstraints.getSize()) {
                tooMany = 0;
            }
            if (!tooMany && toiResources.unk04 >= activatedEntities.getSize() + entities.getSize() + newEntities.getSize()) {
                tooMany2 = 0;
            }
            if (!tooMany2 && toiResources.unk08 >= activatedEntities.getSize() + toBeActivated.getSize()) {
                tooMany3 = 0;
            }
            if (tooMany3) {
                for (int i = 0; i < toBeActivated.getSize(); i++) {
                    entityState[toBeActivated[i]->m_storageIndex] = 2;
                }
                for (int i = 0; i < newEntities.getSize(); i++) {
                    entityState[newEntities[i]->m_storageIndex] = 1;
                }
                if (((hkLsToiResourceMgrView*)toiResourceMgr)->resourcesDepleted() != 2) {
                    break;
                }
                HK_TIMER_SPLIT_LIST("Backstep");
                fn_8032A0EC(island, (hkArray<u8>*)&entityState, activatedEntities, event.unk00);
                HK_TIMER_SPLIT_LIST("InvalidTIMs");
                for (int i = 0; i < activatedEntities.getSize(); i++) {
                    hkWorldAgentUtil::invalidateTim(activatedEntities[i], *world->m_collisionInput);
                }
                activatedEntities.clear();
                return 0;
            }

            hkConstraintSolverSetup::internalAddAccumulators(solverResources, newEntities.begin(),
                                                             newEntities.getSize());
            hkConstraintSolverSetup::internalAddJacobianElements(solverResources, newConstraints.begin(),
                                                                 newConstraints.getSize(), constraintStatus);
            numCheckedConstraints = firstUnchecked;
            for (int i = 0; i < entities.getSize(); i++) {
                if (entityState[entities[i]->m_storageIndex] == 8) {
                    entities.removeAt(i);
                    i--;
                }
            }
            activatedEntities.insertAt(activatedEntities.getSize(), toBeActivated);
            entities.reserveSmart(entities.getSize() + newEntities.getSize());
            for (int i = 0; i < newEntities.getSize(); i++) {
                if ((hkMotion::MotionType)newEntities[i]->getMotion()->m_type != hkMotion::MOTION_KEYFRAMED) {
                    entities.pushBackUnchecked(newEntities[i]);
                }
            }
            jj_fn_80329E20::fn_80329E20((jj_fn_80329E20::Array*)&constraintStatus, &numCheckedConstraints,
                                        newConstraints.getSize());
            fn_80329F48_types::fn_80329F48((fn_80329F48_types::Array*)&constraintStatus, &numCheckedConstraints,
                                           (hkArray<u8>*)&entityState);
            fn_802E0D84(solverResources, 1);
        } while (newConstraints.getSize() != 0 || newEntities.getSize() != 0);
        HK_TIMER_SPLIT_LIST("Solver");
        fn_802E0D84(solverResources, 0);
    }

    HK_TIMER_SPLIT_LIST("ForcedConstr");
    if (solverResources.m_region5Begin != solverResources.m_region5Cursor) {
        fn_8032A008((hkLsSolverState*)&solverResources, entities);
        hkBool ok = hkLs_toiCheckFinalValidityOfCriticalConstraints(&solverResources, &constraintStatus, world->m_collisionInput, 0);
        if (ok == false) {
            int n = toiResources.unk14;
            while (ok == false && --n >= 0) {
                fn_802987AC(solverResources.m_solverInfo, solverResources.m_region5Begin,
                            solverResources.m_region0Begin, solverResources.m_region2Begin,
                            solverResources.m_region3Begin);
                fn_8032A008((hkLsSolverState*)&solverResources, entities);
                ok = hkLs_toiCheckFinalValidityOfCriticalConstraints(&solverResources, &constraintStatus, world->m_collisionInput, 0);
            }
        }
        if (ok == false) {
            hkInplaceArray<hkConstraintSchemaInfo, 32> violated;
            hkLs_toiCheckFinalValidityOfCriticalConstraints(&solverResources, &constraintStatus, world->m_collisionInput, &violated);
            if (((hkLsToiResourceMgrView*)toiResourceMgr)->cannotSolve(violated) == 2) {
                HK_TIMER_SPLIT_LIST("Backstep");
                fn_8032A0EC(island, (hkArray<u8>*)&entityState, activatedEntities, event.unk00);
                HK_TIMER_SPLIT_LIST("InvalidTims");
                for (int i = 0; i < activatedEntities.getSize(); i++) {
                    hkWorldAgentUtil::invalidateTim(activatedEntities[i], *world->m_collisionInput);
                }
                activatedEntities.clear();
                return 0;
            }
        }
    }

    if (activatedEntities.getSize() == 0) {
        activatedEntities.insertAt(0, firstActivated[0]);
        entityState[activatedEntities[0]->m_storageIndex] = 8;
        if (firstActivated[1]) {
            activatedEntities.insertAt(1, firstActivated[1]);
            entityState[activatedEntities[1]->m_storageIndex] = 8;
        }
    }

    HK_TIMER_SPLIT_LIST("IntegMotions");
    for (int i = 0; i < activatedEntities.getSize(); i++) {
        hkSweptTransformUtil::backStepMotionState(event.unk00, activatedEntities[i]->m_motion.m_motionState);
    }
    ((hkConstraintSolverSetup*)solverResources.m_stepInfo)
        ->oneStepIntegrate(activatedEntities.begin(), activatedEntities.getSize(), (u8*)solverResources.m_region0Begin);
    jj_fn_8032A22C::fn_8032A22C((jj_fn_8032A22C::Container*)island, (jj_fn_8032A22C::Flags*)&entityState);
    HK_TIMER_SPLIT_LIST("InvalidTims");
    for (int i = 0; i < activatedEntities.getSize(); i++) {
        hkWorldAgentUtil::invalidateTim(activatedEntities[i], *world->m_collisionInput);
    }
    return 0;
}
