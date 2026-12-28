#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <so/templates/so_camera_subject.h>

typedef soCameraSubject VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 1);

soArrayVector<VelaElm, 1>::~soArrayVector() { }
