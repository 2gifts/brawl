#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_array_value_ftInstanceManager_InstanceInfo.h>
#include <new>

typedef soArrayVector<ftInstanceManager::InstanceInfo, 16> VelaVec;

// MATCH-ONLY: constructing the vector forces the vtable and its adjustor thunks into this unit.
__declspec(weak) void thunkUnitEmit(void* p);
void thunkUnitEmit(void* p) { new (p) VelaVec(); }
