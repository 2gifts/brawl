#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_array_value_ftInstanceManager_InstanceInfo.h>
#include <new>

typedef ftInstanceManager::InstanceInfo VelaElm;
typedef soArrayVector<VelaElm, 16> VelaVec;

// MATCH-ONLY: constructing/deleting the vector forces its base-class members into this unit.
#pragma dont_inline on
void vela_a(void* p) { new (p) VelaVec(); }
void vela_del(VelaVec* p) { delete p; }
#pragma dont_inline reset

// The element's constructor (sora_melee 0x124DA0, empty); the vector constructor in sora_melee passes it to __construct_array.
ftInstanceManager::InstanceInfo::InstanceInfo() { }
