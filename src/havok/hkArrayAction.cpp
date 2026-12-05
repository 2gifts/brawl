// Havok translation unit hkArrayAction.o (main.dol 0x802D75E0-0x802D766C).
// Not yet decompiled. Functions in address order:
//   0x802D75E0   140  __dt
#include <havok/hkArray.h>
#include <havok/hkString.h>

struct hkEntity;

// The entity array's destructor, out of line here; the hkArrayAction functions that called it were dead-stripped
// from the image. HYPOTHESIS: hkArrayAction's m_entities array (any pointer element type gives the same code).
// TODO: clean up (stand-in for the stripped caller: an explicit instantiation of the inline destructor emits nothing).
#pragma push
#pragma dont_inline on
void hkArrayAction_deleteEntityArray(hkArray<hkEntity*>* entities) {
    delete entities;
}
#pragma pop
