// Brawl physics wrapper translation unit ph_world.o (main.dol 0x8009A048-0x8009A104).
// Not yet decompiled. Functions in address order with their map names:
//   0x8009A048    24  __ct
//   0x8009A060    64  __dt
//   0x8009A0A0    92  __dt
//   0x8009A0FC     8  stepTime
#define HK_WORLD_CINFO_INLINE_DTOR
#include <ph/ph_world.h>
#include <havok/hkWorldCinfo.h>
#include <havok/hkMemory.h>

// Local declaration (MARKED): hkWorld::stepDeltaTime is not declared in include/havok/hkWorld.h yet.
struct hkWorld : hkReferencedObject {
    void stepDeltaTime(hkReal dt);
};

phWorld::phWorld() {
    m_hkWorld = NULL;
}

phWorld::~phWorld() {
}

inline void hkWorldCinfo::operator delete(void* p) {
    hkMemory::s_instance->deallocateChunk(p, static_cast<hkWorldCinfo*>(p)->m_memSizeAndFlags, 0x13);
}

// HYPOTHESIS: the unit holds a weak copy of hkWorldCinfo's destructor between its own functions and nothing that
// calls it: a function that built a world from a local hkWorldCinfo was here and the linker dropped it as unused.
#pragma push
#pragma dont_inline on
void phWorldUnusedCreate() {
    hkWorldCinfo info;
}
#pragma pop

void phWorld::stepTime(hkReal dt) {
    m_hkWorld->stepDeltaTime(dt);
}
