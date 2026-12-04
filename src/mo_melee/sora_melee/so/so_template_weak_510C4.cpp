#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_TEMPLATE_WEAK_510C4
#include <so/so_instance_manager.h>
#include <so/templates/so_instance_manager_simple_impl.h>
class soEventUnit;
typedef soInstanceUnit<soEventUnit*> EvU;
typedef soInstanceManagerSimple<soEventUnit*, EvU> EvSimple;
typedef soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> > EvFixed;
template class soInstanceManagerFixedSimple<soEventUnit*, EvU, soArray<EvU> >;
template class soInstanceManagerSimple<soEventUnit*, EvU>;
