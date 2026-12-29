#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_instance_unit.h>
class ftEntryEventObserver;
#include <new>

typedef soArrayVector<soInstanceUnitFullProperty<ftEntryEventObserver*>, 4> Vec;

// MATCH-ONLY: constructing the vector forces the vtable and its adjustor thunks into this unit.
__declspec(weak) void thunkUnitEmit(void* p);
void thunkUnitEmit(void* p) { new (p) Vec(); }
