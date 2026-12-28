#pragma force_active off
#include <so/so_array.h>
class soAnimCmdControlUnit;
template <class T>
class soInstanceUnitFullProperty;

// MATCH-ONLY: stand-in record with the default values of the real one; its destructor is defined elsewhere.
template <>
class soInstanceUnitFullProperty<soAnimCmdControlUnit> {
public:
    u32 m_data0;
    u32 m_data1;
    s32 m_id;
    u16 m_attribute;
    s16 m_priority;

    soInstanceUnitFullProperty() : m_data0(0), m_data1(0), m_id(-1), m_attribute(0), m_priority(-1) { }
};

typedef soInstanceUnitFullProperty<soAnimCmdControlUnit> VelaElm;

template <>
struct soArrayListUnit<VelaElm, s8> {
    u8 m_inUse : 1;
    VelaElm m_element;
    s8 m_prev;
    s8 m_next;

    soArrayListUnit();
};

soArrayListUnit<VelaElm, s8>::soArrayListUnit() : m_inUse(false), m_prev(-1), m_next(-1) { }
