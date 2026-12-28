#pragma force_active off
#pragma RTTI off
#define SO_ARRAY_LIST_EXTERNAL_INDEX_MEMBERS
#define SO_ARRAY_LIST_ENUMERATOR_EXTERN
#include <so/so_array.h>
class wnPikminPikmin;

// MATCH-ONLY: stand-in enumerator; unitKey is defined nowhere, so the vtable stays external.
template <>
struct soArrayListEnumerator<wnPikminPikmin*, s8> {
    virtual void unitKey();
    bool m_isNull;
    soArrayListUnit<wnPikminPikmin*, s8>* m_units;
    s32 m_next;
    soArrayListEnumerator(soArrayListUnit<wnPikminPikmin*, s8>* units, s32 next) : m_isNull(false), m_units(units), m_next(next) { }
};

typedef soArrayList<wnPikminPikmin*, 10> VelaList;

template <>
soArrayListEnumerator<wnPikminPikmin*, s8> VelaList::getEnumerator() {
    return soArrayListEnumerator<wnPikminPikmin*, s8>(m_units, m_topIndex);
}
