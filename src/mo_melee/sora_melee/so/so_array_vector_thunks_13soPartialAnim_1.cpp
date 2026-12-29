#define SO_ARRAY_VECTOR_NATIVE
#pragma force_active off
#include <so/so_array.h>
#include <so/templates/so_array_value_soPartialAnim.h>

// BYTES: both capacities precede the shared substitution thunk.
template soArrayVector<soPartialAnim, 1>::soArrayVector();
template soArrayVector<soPartialAnim, 2>::soArrayVector();
