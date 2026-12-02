#pragma force_active off
#include <so/so_array.h>
#include <so/collision/so_collision.h>
#include <ac/ac_anim_cmd_impl.h>
#include <new>

typedef soArrayContractibleTable<const acCmdArgConv> VelaTable;

// MATCH-ONLY: each helper forces its weak members into this unit, in target address order.
#pragma dont_inline on
void vela_a(soArrayVectorAbstract<clTarget>* p) { p->clear(); }
void vela_b(VelaTable* p) { delete p; }
void vela_c(VelaTable* p) { p->VelaTable::shift(); }
bool vela_d(VelaTable* p) { return p->soArrayFixed<const acCmdArgConv>::isEmpty(); }
#pragma dont_inline reset
