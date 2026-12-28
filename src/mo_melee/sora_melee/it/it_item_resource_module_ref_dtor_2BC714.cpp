// The soResourceModuleRef destructor sits in its own text range, right before the itResourceModuleImpl unit.
#define IT_RESOURCE_MODULE_REF_BASE
#define SO_RESOURCE_MODULE_REF_DTOR_HERE
#include <so/resource/so_resource_module_ref.h>

soResourceModuleRef::~soResourceModuleRef() { }
