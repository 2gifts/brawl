#pragma force_active off
#define WN_PIKMIN_OWNER_INFO_CTOR
#define FT_PIKMIN_OWNER_INFO_DTOR
#include <so/so_array.h>
#include <so/templates/so_array_value_wnPikminPikminOwnerInfo.h>
#include <new>

typedef soArrayVector<wnPikminPikminOwnerInfo, 36> VelaVec;

// MATCH-ONLY: constructing and deleting the vector forces its special members into this unit.
#pragma dont_inline on
void vela_a(void* p) { new (p) VelaVec(); }
void vela_del(VelaVec* p) { delete p; }
#pragma dont_inline reset
