#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_array_value_soArticleEventObserver.h>

typedef soArticleEventObserver VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 12);

soArrayVector<VelaElm, 12>::~soArrayVector() { }
