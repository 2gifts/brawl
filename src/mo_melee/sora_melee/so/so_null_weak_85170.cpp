#pragma force_active off
#define YK_STAGE_INLINE
#define YK_CLTARGET_4_FIRST
#include <so/so_array.h>
#include <so/so_array_vector_abstract_null.h>
#include <so/collision/so_collision.h>
#include <mt/mt_vector.h>
#include <new>

class acAnimCmdConv;

#pragma dont_inline on
void so85170_use0(void* p) { new (p) soArrayVectorAbstractNull<clTarget>(); }
void so85170_use1(void* p) { new (p) soArrayContractibleNull<const acAnimCmdConv*>(); }
void so85170_use2(void* p) { new (p) soArrayNull<Vec3f>(); }
#pragma dont_inline reset
