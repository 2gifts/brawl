#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_instance_unit.h>
#include <new>
class soKineticEnergy;

typedef soArrayListUnit<soInstanceUnitFullProperty<soKineticEnergy*>, s8> VelaUnit;

// MATCH-ONLY: constructing the list unit forces its constructor into this unit (sora_melee 0xC8684).
#pragma dont_inline on
void vela_a(void* p) { new (p) VelaUnit(); }
#pragma dont_inline reset

template soInstanceUnitFullProperty<soKineticEnergy*>::~soInstanceUnitFullProperty();
