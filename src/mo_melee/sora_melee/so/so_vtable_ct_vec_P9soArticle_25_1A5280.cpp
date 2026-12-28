#pragma force_active off
// BYTES: the size constructor is defined out of the class (see so_array.h); sora_melee owns it and the callers pass 0.
#include <so/so_array_vector_ctor_unit.h>
class soArticle;

typedef soArticle* VelaElm;
SO_ARRAY_VECTOR_CTOR_UNIT(VelaElm, 25);
typedef soArrayVector<VelaElm, 25> VelaVec;

// The constructor takes a size and ignores it: the vector always starts empty.
VelaVec::soArrayVector(s32) : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
