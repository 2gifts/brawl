#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
class soEventUnit;
template <class T>
class soInstanceUnit;
// MATCH-ONLY: stand-in element of the real size whose members are defined elsewhere.
template <>
class soInstanceUnit<soEventUnit*> {
    u32 m_data[2];

public:
    soInstanceUnit();
    ~soInstanceUnit();
};

typedef soInstanceUnit<soEventUnit*> VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 19);

soArrayVector<VelaElm, 19>::~soArrayVector() { }
