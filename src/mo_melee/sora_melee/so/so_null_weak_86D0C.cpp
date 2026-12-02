#pragma force_active off
#define SO_NULL_ELEMENT_DTOR_INLINE
#define YK_STAGE_FULL
#define YK_STAGE_INLINE
#define YK_CLTARGET_4_FIRST
#include <so/so_array.h>
#include <so/so_array_vector_abstract_null.h>
#include <so/templates/so_array_value_soTransitionTermPack.h>
#include <so/damage/so_damage.h>
#include <so/collision/so_collision_attack_part.h>
#include <so/collision/so_collision.h>
#include <new>

#pragma dont_inline on
void so86D0C_d0(soCollisionAttackAbsolute* p) { p->soCollisionAttackAbsolute::~soCollisionAttackAbsolute(); }
void so86D0C_d1(soDamage* p) { p->soDamage::~soDamage(); }
void so86D0C_d2(soTransitionTermPack* p) { p->soTransitionTermPack::~soTransitionTermPack(); }
void so86D0C_use(void* p) { new (p) soArrayVectorAbstractNull<clTarget>(); }
#pragma dont_inline reset
