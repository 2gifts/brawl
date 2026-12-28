#pragma force_active off
#include <so/so_array.h>
class soKineticEnergy;
class soAnimCmdControlUnit;
template <class T>
class soInstanceUnitFullProperty;

// MATCH-ONLY: stand-ins of the real shape; the members of the records are defined elsewhere.
typedef soInstanceUnitFullProperty<soKineticEnergy*> VelaEnergy;
typedef soInstanceUnitFullProperty<soAnimCmdControlUnit> VelaElm;

template <>
struct soArrayListUnit<VelaEnergy, s8> {
    ~soArrayListUnit();
};

soArrayListUnit<VelaEnergy, s8>::~soArrayListUnit() { }

template <>
struct soArrayListUnit<VelaElm, s8> {
    u32 m_data[6];

    soArrayListUnit();
    ~soArrayListUnit();
};

template <>
class soArrayList<VelaElm, 11> {
public:
    virtual void entry0();
    virtual void entry1();
    virtual void entry2();
    virtual void entry3();
    virtual void entry4();
    virtual void entry5();
    virtual void entry6();
    virtual void entry7();
    virtual void clear();
    s32 m_freeIndex : 5;
    s32 m_topIndex : 5;
    s32 m_lastIndex : 5;
    s32 m_size : 5;
    soArrayListUnit<VelaElm, s8> m_units[11];

    soArrayList(s32 flag);
    virtual ~soArrayList();
};

soArrayList<VelaElm, 11>::soArrayList(s32) : m_freeIndex(-1), m_topIndex(-1), m_lastIndex(-1) {
    clear();
}

soArrayList<VelaElm, 11>::~soArrayList() { }
