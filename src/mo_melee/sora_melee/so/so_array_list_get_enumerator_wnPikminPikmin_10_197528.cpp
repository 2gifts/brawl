#pragma force_active on
#define SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#define SO_ARRAY_LIST_ENUMERATOR_EXTERN
#include <so/so_array.h>
class wnPikminPikmin;

typedef soArrayList<wnPikminPikmin*, 10> VelaList;

template <>
soArrayListEnumerator<wnPikminPikmin*, s8> VelaList::getEnumerator() {
    return soArrayListEnumerator<wnPikminPikmin*, s8>(m_units, m_topIndex);
}
