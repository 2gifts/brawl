#pragma force_active on
#define SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#define SO_ARRAY_LIST_CTOR_FLAG
#include <so/so_array.h>
class wnPikminPikmin;

typedef soArrayList<wnPikminPikmin*, 10> VelaList;

template <>
void VelaList::erase(const soArrayListEnumerator<wnPikminPikmin*, s8>& enm) {
    eraseSub(enm.getNext());
}
