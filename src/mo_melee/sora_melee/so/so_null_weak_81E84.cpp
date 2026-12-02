#pragma force_active off
#define SO_NULL_WEAK_DTORS
#define WN_ARTICLE_NATIVE_BUILDERS
#include <so/kinetic/so_kinetic_mediator_null.h>
#include <so/so_array.h>
#include <so/null/so_article_null.h>
#include <so/null/so_event_manage_module_null.h>
#include <new>
class acAnimCmdConv;

// MATCH-ONLY: each helper forces one weak destructor into this unit, in target address order.
#pragma dont_inline on
void vela_a(soKineticModuleNull* p) { delete p; }
void vela_b(soEventManageModuleNull* p) { delete p; }
void vela_c(soArrayFixedNull<const acAnimCmdConv*>* p) { delete p; }
void vela_d(soArrayFixedNull<soAnimCmdAddressPackConv>* p) { delete p; }
void vela_e(soKineticMediatorNull* p) { p->~soKineticMediatorNull(); }
#pragma dont_inline reset
