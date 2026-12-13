// Havok translation unit hkGskfAgent.o (main.dol 0x802B2870-0x802B3694).
// Functions in address order:
//   0x802B2870    68  __ct
//   0x802B28B4   220  createGskfAgent
//   0x802B2990    84  cleanup
//   0x802B29E4    64  removePoint
//   0x802B2A24    68  commitPotential
//   0x802B2A68    60  createZombie
//   0x802B2AA4  2392  processCollisionNoTim
//   0x802B33FC   664  processCollision

#include <havok/hkGskfAgent.h>

// Stand-ins for the point list helpers (other units, not recovered yet). The list is the object at 0x30.
extern "C" void fn_8031830C(void* list, hkContactMgr* contactMgr);
extern "C" void fn_8031590C(void* list, int index);

#pragma dont_inline on
hkGskfAgent::hkGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkContactMgr* contactMgr)
    : hkGskBaseAgent(bodyA, bodyB, contactMgr) {
    unk30 = 0;
}
#pragma dont_inline reset

hkGskBaseAgent* hkGskfAgent::createGskfAgent(const hkCdBody& bodyA, const hkCdBody& bodyB, hkCollisionInput& input,
                                             hkContactMgr* contactMgr) {
    hkGskBaseAgent* agent;
    if (contactMgr != 0) {
        agent = new hkGskfAgent(bodyA, bodyB, contactMgr);
    } else {
        agent = new hkGskBaseAgent(bodyA, bodyB, contactMgr);
    }
    return agent;
}

void hkGskfAgent::cleanup() {
    fn_8031830C(&unk30, (hkContactMgr*)unk8);
    delete this;
}

void hkGskfAgent::removePoint(u16 key) {
    int count = pointCount();
    u8* p = (u8*)this;
    for (int i = 0; i < count; p += 8, i++) {
        if (key == *(u16*)(p + 0x36)) {
            fn_8031590C(&unk30, i);
            return;
        }
    }
}

void hkGskfAgent::commitPotential(u16 key) {
    int count = pointCount();
    u8* p = (u8*)this;
    for (int i = 0; i < count; p += 8, i++) {
        if (*(u16*)(p + 0x36) == 0xFFFF) {
            *(u16*)((u8*)this + i * 8 + 0x36) = key;
            return;
        }
    }
}

void hkGskfAgent::createZombie(u16 key) {
    int count = pointCount();
    hkGskfPoint* p = points();
    for (int i = 0; i < count; i++, p++) {
        if (p->key == key) {
            p->unk0 = 0;
            p->unk1 = 0;
            return;
        }
    }
}

#include <havok/hkCollisionInput.h>
#include <havok/hkMonitorStream.h>
#include <havok/hkMotionState.h>
#include <havok/hkSweptTransformUtil.h>

// The collision without the separating-normal shortcut (defined below, called out of line).
extern "C" void fn_802B2AA4(hkGskfAgent* agent, const hkCdBody& bodyA, const hkCdBody& bodyB,
                            hkProcessCollisionInput& input, void* output) __attribute__((never_inline));

// TODO: clean up: a copy of hkSweptTransformUtil::calcTimInfo with the products through set() (w lane first) and the
// step factors in the other order; the header form is proven exact by its out-of-line copy in hkBvTreeAgent.o but
// schedules worse here (76.8 vs 86.2).
static inline void gskfCalcTimInfo(const hkMotionState& ms0, const hkMotionState& ms1, hkReal deltaTime,
                                   hkVector4& timInfo) {
    const hkSweptTransform& st0 = ms0.m_sweptTransform;
    const hkSweptTransform& st1 = ms1.m_sweptTransform;
    hkVector4 diff0;
    diff0.setSub4(st0.m_centerOfMass0, st0.m_centerOfMass1);
    hkVector4 diff1;
    diff1.setSub4(st1.m_centerOfMass1, st1.m_centerOfMass0);
    hkReal f1 = deltaTime * st1.m_centerOfMass1.w;
    hkReal f0 = deltaTime * st0.m_centerOfMass1.w;
    timInfo.set(f0 * diff0.x + f1 * diff1.x, f0 * diff0.y + f1 * diff1.y, f0 * diff0.z + f1 * diff1.z,
                f0 * diff0.w + f1 * diff1.w);
    timInfo.w = f0 * ms0.m_deltaAngle.w * ms0.m_objectRadius + f1 * ms1.m_deltaAngle.w * ms1.m_objectRadius;
}

// TODO: clean up: draft; the target schedules the time of impact info lanes w first with fewer saved FPRs.
// Time of impact shortcut: while the separating normal is from another step, the distance it keeps is reduced by the
// worst case motion of the pair; the full collision runs only once that distance is within the tolerance.
void hkGskfAgent::processCollision(const hkCdBody& bodyA, const hkCdBody& bodyB, hkProcessCollisionInput& input,
                                   void* output) {
    HK_TIMER_BEGIN_LIST("GskAgent", "Tim");
    hkVector4& separatingNormal = *(hkVector4*)&unk20;
    if (unk18 != input.m_stepInfo.m_startTime) {
        hkVector4 timInfo;
        gskfCalcTimInfo(*(const hkMotionState*)bodyA.m_motion, *(const hkMotionState*)bodyB.m_motion,
                        input.m_stepInfo.m_deltaTime, timInfo);
        if (separatingNormal.w > input.getTolerance()) {
            separatingNormal.w -= timInfo.x * separatingNormal.x + timInfo.y * separatingNormal.y +
                                  timInfo.z * separatingNormal.z + timInfo.w;
            if (separatingNormal.w > input.getTolerance()) {
                goto END;
            }
        }
    }
    HK_TIMER_SPLIT_LIST("Gsk");
    unk18 = input.m_stepInfo.m_endTime;
    fn_802B2AA4(this, bodyA, bodyB, input, output);
END:
    HK_TIMER_END_LIST();
}

#include <havok/hkGskAgentUtil.h>

// The collision without the separating-normal shortcut: the agent3 GSK collision on the agent's own cache, separating
// normal and manifold (no agent entry, so no potential contacts). HYPOTHESIS: Havok's processCollisionNoTim.
extern "C" void fn_802B2AA4(hkGskfAgent* agent, const hkCdBody& bodyA, const hkCdBody& bodyB,
                            hkProcessCollisionInput& input, void* output) {
    hkAgent3ProcessInput in3;
    in3.m_bodyA = &bodyA;
    in3.m_bodyB = &bodyB;
    in3.m_contactMgr = (hkContactMgr*)agent->unk8;
    in3.m_input = &input;
    in3.m_aTb.setMulInverseMul(bodyA.getTransform(), bodyB.getTransform());
    hkGskAgentUtil_processCollisionNoTimInline(in3, NULL, NULL, *(hkGskCache*)((u8*)agent + 0xC),
                                               *(hkGskManifold*)((u8*)agent + 0x30), *(hkVector4*)((u8*)agent + 0x20),
                                               *(hkProcessCollisionOutput*)output);
}
