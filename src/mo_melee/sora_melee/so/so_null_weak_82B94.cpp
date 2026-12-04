#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_array_value_soPhysicsIKHandle.h>
#include <so/templates/so_array_value_soTargetSearchRayCheckCache.h>
#include <so/templates/so_array_value_soAreaWind.h>
#include <so/templates/so_array_value_soEffectTime.h>
#include <new>
class efScreenHandle;

// MATCH-ONLY: each helper forces one weak destructor into this unit, in target address order.
#pragma dont_inline on
void vela_a(soArrayNull<soPhysicsIKHandle>* p) { delete p; }
void vela_b(soArrayNull<soTargetSearchRayCheckCache>* p) { delete p; }
void vela_c(soArrayNull<soAreaWind>* p) { delete p; }
void vela_d(soArrayNull<soEffectTime>* p) { delete p; }
void vela_e(soArrayNull<efScreenHandle>* p) { delete p; }
#pragma dont_inline reset
