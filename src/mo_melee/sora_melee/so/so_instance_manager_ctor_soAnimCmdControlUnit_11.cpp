#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

class soAnimCmdControlUnit;
// MATCH-ONLY: stand-ins with the real layout. Their first virtuals are defined nowhere, so the unit emits the
// constructor alone, without vtables or weak members.
template <class T>
class soInstanceUnitFullProperty;
template <>
class soInstanceUnitFullProperty<soAnimCmdControlUnit> {
    u32 m_data[4];

public:
    soInstanceUnitFullProperty();
    ~soInstanceUnitFullProperty();
};

template <>
class soArrayVector<soInstanceUnitFullProperty<soAnimCmdControlUnit>, 11> : public soArrayVectorCtorUnitBase, public soArrayVectorCtorUnitCalc {
    s32 m_topIndex : sizeof(bit_width<11>) + 1;
    s32 m_lastIndex : sizeof(bit_width<11>) + 1;
    s32 m_size : sizeof(bit_width<11>) + 1;
    u32 m_isFull : 1;
    soInstanceUnitFullProperty<soAnimCmdControlUnit> m_elements[11];

public:
    soArrayVector() : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
    virtual void unitKey();
    virtual ~soArrayVector();
};

struct soInstanceManagerUnitBase {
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
    u8 m_unk4;
    soInstanceManagerUnitBase() : m_unk4(0) { }
};
struct soInstanceManagerUnitPart {
    virtual void part0();
};
struct soInstanceManagerUnitTail {
    virtual void tail0();
};

template <class T, s32 C>
class soInstanceManagerFullPropertyVector;
template <>
class soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 11> : public soInstanceManagerUnitBase, public soInstanceManagerUnitPart, public soInstanceManagerUnitTail {
    soArrayVector<soInstanceUnitFullProperty<soAnimCmdControlUnit>, 11> m_arrayVector;
    bool m_unk1;

public:
    soInstanceManagerFullPropertyVector(bool p1);
    virtual void unitKey();
};

soInstanceManagerFullPropertyVector<soAnimCmdControlUnit, 11>::soInstanceManagerFullPropertyVector(bool p1) : m_unk1(p1) { }
