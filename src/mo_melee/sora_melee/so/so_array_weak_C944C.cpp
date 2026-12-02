#pragma force_active off
#define SO_COLLISION_ATTACK_ABSOLUTE_CTOR
#define SO_ARRAY_NULL_TWO_ARG_CTOR
#include <so/so_array.h>
#include <so/so_instance_unit.h>
#include <so/templates/so_array_value_soEffectTime.h>
#include <so/templates/so_array_value_soCollisionAttackAbsolute.h>
#include <so/templates/so_array_value_soAnimCmdControlUnit.h>
#include <so/camera/so_camera_subject.h>
#include <new>

typedef soArrayListUnit<soInstanceUnitFullProperty<soAnimCmdControlUnit>, s8> VelaUnit;

// MATCH-ONLY: each helper forces its weak members into this unit, in target address order.
#pragma dont_inline on
void vela_a(VelaUnit* p) { delete p; }
void vela_b(void* p) { new (p) soArrayNull<soEffectTime>(); }
void vela_c(void* p) { new (p) soArrayNull<soCameraSubject>(); }
void vela_d(void* p, const soCollisionAttackAbsolute& e) { new (p) soArrayNull<soCollisionAttackAbsolute>(1, e); }
void vela_e(void* p) { new (p) soCollisionAttackAbsolute(); }
#pragma dont_inline reset
