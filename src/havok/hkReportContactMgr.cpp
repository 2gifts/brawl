// Havok translation unit hkReportContactMgr.o (main.dol 0x802D7708-0x802D7FC8).
// Functions in address order. Only the functions listed below are
// written so far; the contact point, TOI and processing functions are not done yet.
//   0x802D7708    60  __ct
//   0x802D7744    92  __dt
//   0x802D7F20    28  __ct
//   0x802D7F3C   132  createContactMgr
//   0x802D7FC0     8  getConstraintInstance

#define HK_VECTOR4_LANE_VARIANTS // MATCH-ONLY: addContactPoint
#include <havok/hkReportContactMgr.h>

// BYTES: not an inline candidate (the factory calls it out of line).
static inline u16 getMax(const void* o) {
    return *(const u16*)((const char*)o + 0x92);
}

static inline u16 minU16(u16 a, u16 b) {
    return a < b ? a : b;
}

#pragma push
#pragma auto_inline off
#pragma scheduling once
#pragma scheduling 801
hkReportContactMgr::hkReportContactMgr(hkWorld* world, const void* ownerA, const void* ownerB) {
    m_maxContacts = minU16(getMax(ownerA), getMax(ownerB));
    m_world = world;
    m_ownerA = ownerA;
    m_ownerB = ownerB;
}
#pragma pop

hkReportContactMgr::~hkReportContactMgr() {}

hkReportContactMgr::Factory::Factory(hkWorld* world) {
    m_factoryWorld = world;
}

hkContactMgr* hkReportContactMgr::Factory::createContactMgr(const hkCollidable& a, const hkCollidable& b,
                                                            const hkCollisionInput& input) {
    const void* ownerA = (const char*)&a + a.m_ownerOffset;
    const void* ownerB = (const char*)&b + b.m_ownerOffset;
    return new hkReportContactMgr(m_factoryWorld, ownerA, ownerB);
}

hkConstraintInstance* hkDynamicsContactMgr::getConstraintInstance() {
    return 0;
}

#include <havok/hkRigidBody.h>
#include <havok/hkContactPoint.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkEntityCallbackUtil.h>

// The manifold form of the contact-point-added event (0x2C bytes). HYPOTHESIS: names beyond the stores; the TOI form
// (hkEntityCallbackUtil.h) holds the output and the contact point at 0x10/0x14 and the toi at 0x28.
struct hkManifoldContactPointAddedEvent {
    const hkCdBody* m_bodyA;              // 0x00
    const hkCdBody* m_bodyB;              // 0x04
    int m_type;                           // 0x08 (1 = manifold, 0 = toi)
    hkEntity* m_callbackFiredFrom;        // 0x0C
    hkContactPoint* m_contactPoint;       // 0x10
    const hkGskCache* m_gskCache;         // 0x14
    void* m_properties;                   // 0x18
    hkReal m_projectedVelocity;           // 0x1C
    int m_status;                         // 0x20 (0 = accept)
    hkContactMgr* m_contactMgr;           // 0x24
    u16 m_unk28;                          // 0x28
    s16 m_nextProcessCallbackDelay;       // 0x2A
};

// Velocity of the body's material at a world point.
static inline void hkGetPointVelocity(hkEntity* body, const hkVector4& p, hkVector4& velOut) {
    const hkVector4& com = body->m_motion.m_motionState.m_sweptTransform.m_centerOfMass1;
    hkVector4 relPos;
    relPos.setSub4Lanes(p, com);
    velOut.setCross(body->m_motion.m_angularVelocity, relPos);
    velOut.add4(body->m_motion.m_linearVelocity);
}

// TODO: clean up: 96.9%: the target keeps the centre of mass pointers on another base register and orders three
// float instructions differently.
u16 hkReportContactMgr::addContactPoint(const hkCdBody& a, const hkCdBody& b, const hkProcessCollisionInput& input,
                                        hkProcessCollisionOutput& output, const hkGskCache* cache, hkContactPoint& cp) {
    hkEntity* bodyA = (hkEntity*)m_ownerA;
    hkEntity* bodyB = (hkEntity*)m_ownerB;
    u16 contactPointId = 0; // HYPOTHESIS: the name (event field 0x28)
    hkVector4 velA;
    hkGetPointVelocity(bodyA, cp.m_position, velA);
    hkVector4 velB;
    hkGetPointVelocity(bodyB, cp.m_position, velB);
    hkVector4 deltaVel;
    deltaVel.setSub4(velB, velA);
    hkSimdReal projectedVel = deltaVel.dot3(cp.m_normal);

    hkManifoldContactPointAddedEvent event;
    event.m_bodyA = &a;
    event.m_bodyB = &b;
    event.m_type = 1;
    event.m_contactPoint = &cp;
    event.m_gskCache = cache;
    event.m_properties = 0;
    event.m_projectedVelocity = projectedVel;
    event.m_contactMgr = this;
    event.m_status = 0;
    event.m_unk28 = contactPointId;
    event.m_nextProcessCallbackDelay = 0;
    hkWorldCallbackUtil::fireContactPointAdded(m_world, (hkWorldCallbackUtil::ContactPointEvent*)&event);
    if (bodyA->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal(bodyA, (hkContactPointAddedEvent*)&event);
    }
    if (bodyB->m_collisionListeners.m_size != 0) {
        hkEntityCallbackUtil::fireContactPointAddedInternal(bodyB, (hkContactPointAddedEvent*)&event);
    }
    if (event.m_status == 0) {
        m_maxContacts = event.m_nextProcessCallbackDelay;
        return 0;
    }
    return 0xFFFF;
}

// fn_802D7BD0: body from https://github.com/jj-link/brawl src/havok/fn_802D7BD0.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkEntityCallbackUtil.h>
namespace jj_fn_802D7BD0 {
struct Ctx {
    int a, b;
    int pad;
    int c, d;
    float e, f;
    int g, h;
};
struct Inner {
    char pad[8];
    int unk8;
    char pad2[0x1B8 - 0xC];
    int unk1B8;
};
struct Arg {
    int unk0;
    Inner* unk4;
    Inner* unk8;
    float unkC;
};

// TODO: cleanup (shape from jj-link/brawl fn_802D7BD0)
extern "C" void fn_802D7BD0(int, Arg* p, float f) {
    Ctx c;
    int b = (int)p->unk8 + 0x1c;
    int a = (int)p->unk4 + 0x1c;
    float u = p->unkC;
    c.a = a;
    c.b = b;
    c.c = (int)p + 0x20;
    c.d = (int)p + 0x10;
    c.e = f;
    c.f = u;
    c.g = 0;
    c.h = 0;
    hkWorldCallbackUtil::fireContactPointConfirmed((hkWorld*)(p->unk4->unk8), (hkWorldCallbackUtil::ContactPointEvent*)(&c));
    if (p->unk4->unk1B8) hkEntityCallbackUtil::fireContactPointConfirmedInternal((hkEntity*)(p->unk4), (hkCollisionEventConfirmed*)(&c));
    if (p->unk8->unk1B8) hkEntityCallbackUtil::fireContactPointConfirmedInternal((hkEntity*)(p->unk8), (hkCollisionEventConfirmed*)(&c));
}
} // namespace jj_fn_802D7BD0

// fn_802D7A54: body from https://github.com/jj-link/brawl src/havok/fn_802D7A54.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkEntityCallbackUtil.h>
namespace jj_fn_802D7A54 {
struct Inner { char pad[0x1b8]; int v; };
struct Obj { char pad[8]; void* a; Inner* b; Inner* c; };
struct Out { char pad[4]; short s; char c6; char c7; };
struct Ctx {
    int a, b, c, pad;
    int d, e;
    Out* out;
    float f;
    int g;
    Obj* self;
    float h;
};
// hkEntityCallbackUtil::fireContactPointAddedInternal

// TODO: cleanup (shape from jj-link/brawl fn_802D7A54)
extern "C" int fn_802D7A54(Obj* self, int a, int b, int, int d, int e, float* p, Out* out, float h) {
    Ctx x;
    out->s = 0;
    out->c6 = 0;
    out->c7 = 1;
    float t = *p;
    x.a = a;
    x.b = b;
    x.c = 0;
    x.d = d;
    x.e = e;
    x.out = out;
    x.f = t;
    x.self = self;
    x.g = 0;
    x.h = h;
    hkWorldCallbackUtil::fireContactPointAdded((hkWorld*)(self->a), (hkWorldCallbackUtil::ContactPointEvent*)(&x));
    if (self->b->v != 0) hkEntityCallbackUtil::fireContactPointAddedInternal((hkEntity*)self->b, (hkContactPointAddedEvent*)&x);
    if (self->c->v != 0) hkEntityCallbackUtil::fireContactPointAddedInternal((hkEntity*)self->c, (hkContactPointAddedEvent*)&x);
    *p = x.f;
    return x.g;
}
} // namespace jj_fn_802D7A54

// fn_802D7C78: body from https://github.com/jj-link/brawl src/havok/fn_802D7C78.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkEntityCallbackUtil.h>
namespace jj_fn_802D7C78 {
typedef unsigned short u16;

struct Root {
    unsigned char pad[0x1B8];
    int count;
};

struct Manager;

struct Context {
    u16 flag;
    unsigned char pad2[2];
    int value;
    Root* root1;
    Root* root2;
    int pad14;
    void* owner;
};

class Self {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int v10();

    unsigned char pad[4];
    Manager* manager;
    Root* root1;
    Root* root2;
};


// TODO: cleanup (shape from jj-link/brawl fn_802D7C78)
extern "C" void fn_802D7C78(Self* self, u16 arg1) {
    Root* root1 = self->root1;
    Root* root2 = self->root2;
    Context context;

    context.flag = arg1;
    context.value = 0;
    context.root1 = root1;
    context.root2 = root2;
    context.owner = self;

    if (arg1 != 0xFFFF) {
        int value = self->v10();
        if (value != 0) {
            value += 8;
        }
        context.value = value;
    }

    hkWorldCallbackUtil::fireContactPointRemoved((hkWorld*)(self->manager), (hkWorldCallbackUtil::ContactPointEvent*)(&context));

    if (root1->count != 0) {
        hkEntityCallbackUtil::fireContactPointRemovedInternal((hkEntity*)(root1), (hkCollisionEventRemoved*)(&context));
    }

    if (root2->count != 0) {
        hkEntityCallbackUtil::fireContactPointRemovedInternal((hkEntity*)(root2), (hkCollisionEventRemoved*)(&context));
    }
}
} // namespace jj_fn_802D7C78

// fn_802D7B10: body from https://github.com/jj-link/brawl src/havok/fn_802D7B10.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
#include <havok/hkWorldCallbackUtil.h>
#include <havok/hkEntityCallbackUtil.h>
namespace jj_fn_802D7B10 {
typedef unsigned short u16;
struct Manager;
struct Root { char pad0[8]; Manager* manager; char padC[0x1AC]; int count; };
struct Input { char pad0[0x10]; int offset; char pad14[4]; unsigned char type; };
struct Context { u16 flag; char pad2[2]; int value; Root* root1; Root* root2; int pad14; void* owner; };
// TODO: cleanup (shape from jj-link/brawl fn_802D7B10)
extern "C" void fn_802D7B10(void* owner, Input* a, Input* b, int value) {
    Root* root1;
    Root* root2;
    if ((int)a->type == 1) root1 = (Root*)((char*)a + a->offset);
    else root1 = 0;
    if ((int)b->type == 1) root2 = (Root*)((char*)b + b->offset);
    else root2 = 0;
    Manager* manager = root1->manager;
    Context context;
    context.flag = 0xFFFF;
    context.value = value;
    context.root1 = root1;
    context.root2 = root2;
    context.owner = owner;
    hkWorldCallbackUtil::fireContactPointRemoved((hkWorld*)(manager), (hkWorldCallbackUtil::ContactPointEvent*)(&context));
    if (root1->count != 0) hkEntityCallbackUtil::fireContactPointRemovedInternal((hkEntity*)(root1), (hkCollisionEventRemoved*)(&context));
    if (root2->count != 0) hkEntityCallbackUtil::fireContactPointRemovedInternal((hkEntity*)(root2), (hkCollisionEventRemoved*)(&context));
}
} // namespace jj_fn_802D7B10

#include <havok/hkDynamicsContactMgr.h>

// The default TOI collision response callbacks do nothing.
void hkDynamicsContactMgr::toiCollisionResponseEndCallback(const hkContactPoint& cp, hkReal impulseApplied,
                                                           hkSimpleConstraintInfoInitInput& inA, hkBodyVelocity& velA,
                                                           hkSimpleConstraintInfoInitInput& inB, hkBodyVelocity& velB) {}

void hkDynamicsContactMgr::toiCollisionResponseBeginCallback(const hkContactPoint& cp, hkSimpleConstraintInfoInitInput& inA,
                                                             hkBodyVelocity& velA, hkSimpleConstraintInfoInitInput& inB,
                                                             hkBodyVelocity& velB) {}

#include <types.h>

// fn_802D7FD0: body from https://github.com/jj-link/brawl src/havok/fn_802D7FD0.cpp (namespaced).
namespace jj_fn_802D7FD0 {
// TODO: cleanup (shape from jj-link/brawl fn_802D7FD0)
extern "C" s32 fn_802D7FD0(void) {
    return 0x0;
}
} // namespace jj_fn_802D7FD0

// fn_802D7FD8: body from https://github.com/jj-link/brawl src/havok/fn_802D7FD8.cpp (namespaced).
namespace jj_fn_802D7FD8 {
// TODO: cleanup (shape from jj-link/brawl fn_802D7FD8)
extern "C" s32 fn_802D7FD8(void) {
    return 0x1;
}
} // namespace jj_fn_802D7FD8

// fn_802D7FE0: body from https://github.com/jj-link/brawl src/havok/fn_802D7FE0.cpp (namespaced).
namespace jj_fn_802D7FE0 {
class Foo {
public:
    virtual void a(int);
    virtual void b();
    virtual void c();
};

// TODO: cleanup (shape from jj-link/brawl fn_802D7FE0)
extern "C" void fn_802D7FE0(Foo* p) {
    if (!p) return;
    p->a(1);
}
} // namespace jj_fn_802D7FE0

// fn_802D8000: body from https://github.com/jj-link/brawl src/havok/fn_802D8000.cpp (namespaced).
namespace jj_fn_802D8000 {
// TODO: cleanup (shape from jj-link/brawl fn_802D8000)
extern "C" s32 fn_802D8000(void) {
    return 0x0;
}
} // namespace jj_fn_802D8000

// fn_802D8008: body from https://github.com/jj-link/brawl src/havok/fn_802D8008.cpp (namespaced).
#include <havok/hkMemory.h>
namespace jj_fn_802D8008 {
class Object_vptr_0 {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void*, u16, s32);
};

struct DtorObj {
    void* vtable;
    u16 type;
};

// TODO: cleanup (shape from jj-link/brawl fn_802D8008)
extern "C" void* fn_802D8008(void* arg0, s32 arg1) {
    DtorObj* self = (DtorObj*)arg0;
    if (self != 0 && arg1 > 0) {
        ((Object_vptr_0*)hkMemory::s_instance)->slot5(self, self->type, 0x20);
    }
    return self;
}
} // namespace jj_fn_802D8008

// TODO: clean up, give variables real names
namespace jj_802D7D34 {
extern "C" {
void fn_802F4558(void*, void*);
void fn_802E423C(void*, void*);
}

struct Elem { char d[48]; };

struct List {
    Elem* end;
    char pad[12];
    Elem begin[1];
};

struct Context {
    void* a;
    void* b;
    void* unused;
    void* list;
    void* items[256];
    void* owner;
};

extern "C" void fn_802D7D34(void* arg0, void* arg1, void* arg2, void* unused, List* arg3) {
    Context sp;
    signed short* timer = (signed short*)((char*)arg0 + 0x14);
    signed short oldTimer = *timer;
    *timer = oldTimer - 1;

    if (oldTimer == 0) {
        char* p1 = (char*)arg1 + *(int*)((char*)arg1 + 0x10);
        char* p2 = (char*)arg2 + *(int*)((char*)arg2 + 0x10);
        unsigned short b = *(unsigned short*)(p2 + 0x92);
        unsigned short a = *(unsigned short*)(p1 + 0x92);
        if (a < b) b = a;
        *timer = b;

        sp.a = arg1;
        sp.b = arg2;
        sp.list = arg3;
        sp.owner = arg0;

        int n = arg3->end - arg3->begin;
        int i = n - 1;
        while (i >= 0) {
            sp.items[i] = 0;
            --i;
        }

        fn_802F4558(*(void**)((char*)arg0 + 8), &sp);
        if (*(int*)(p1 + 0x1B8) != 0) fn_802E423C(p1, &sp);
        if (*(int*)(p2 + 0x1B8) != 0) fn_802E423C(p2, &sp);
    }
}
}

