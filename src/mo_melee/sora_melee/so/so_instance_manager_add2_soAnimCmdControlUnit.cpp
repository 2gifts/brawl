#pragma force_active off
#include <types.h>

class soAnimCmdControlUnit;
// MATCH-ONLY: stand-in that names only the virtual the two-argument add forwards to (vtable offset 0x50).
struct soInstanceManagerUnitAttribute {
    u16 m_value;
    soInstanceManagerUnitAttribute() : m_value(0) { }
};

template <class T>
class soInstanceManagerFullProperty;
template <>
class soInstanceManagerFullProperty<soAnimCmdControlUnit> {
public:
    virtual void entry0();
    virtual void entry1();
    virtual void entry2();
    virtual void entry3();
    virtual void entry4();
    virtual void entry5();
    virtual void entry6();
    virtual void entry7();
    virtual void entry8();
    virtual void entry9();
    virtual void entry10();
    virtual void entry11();
    virtual void entry12();
    virtual void entry13();
    virtual void entry14();
    virtual void entry15();
    virtual void entry16();
    virtual void entry17();
    virtual void add(soAnimCmdControlUnit& element, s32 id, const soInstanceManagerUnitAttribute& attribute, s32 index);
    void add(soAnimCmdControlUnit& element, s32 id);
};

void soInstanceManagerFullProperty<soAnimCmdControlUnit>::add(soAnimCmdControlUnit& element, s32 id) {
    add(element, id, soInstanceManagerUnitAttribute(), -1);
}
