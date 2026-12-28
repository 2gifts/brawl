#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>

class soEventUnit;
template <class T>
class soInstanceUnit;
// MATCH-ONLY: stand-ins of the real shape; the members of the records are defined elsewhere.
template <>
class soInstanceUnit<soEventUnit*> {
    u32 m_data[2];

public:
    soInstanceUnit();
    ~soInstanceUnit();
};

typedef soInstanceUnit<soEventUnit*> VelaElm;
typedef soArrayVector<VelaElm, 19> VelaVector;

template <>
class soArrayVector<VelaElm, 19> : public soArrayVectorDtorUnitBase, public soArrayVectorDtorUnitCalc {
    s32 m_topIndex : 6;
    s32 m_lastIndex : 6;
    s32 m_size : 6;
    u32 m_isFull : 1;
    VelaElm m_elements[19];

public:
    soArrayVector() : m_topIndex(0), m_lastIndex(0), m_size(0), m_isFull(false) { }
    virtual void unitKey();
    ~soArrayVector();
};

inline soArrayVector<VelaElm, 19>::~soArrayVector() { }

struct VelaManager {
    virtual void unitKey();
    bool m_unk0;
    VelaManager() : m_unk0(false) { }
};

template <class T, class U, class V>
class soInstanceManagerFixedSimple;
template <class T>
class soArray;
template <>
class soInstanceManagerFixedSimple<soEventUnit*, VelaElm, soArray<VelaElm> > : public VelaManager {
public:
    void* m_array;
    soInstanceManagerFixedSimple(void* array) : m_array(array) { }
    virtual void unitKey();
};

// The fixed manager is built before the entity stores its own vtable.
struct VelaHolder : public VelaManager {
    virtual void unitKey();
    soInstanceManagerFixedSimple<soEventUnit*, VelaElm, soArray<VelaElm> > m_fixedSimple;
    VelaHolder(void* array) : m_fixedSimple(array) { }
};

template <class T, class U>
class soInstanceManagerSimpleEntity;
template <>
class soInstanceManagerSimpleEntity<soEventUnit*, VelaVector> : public VelaHolder {
public:
    VelaVector m_arrayVector;

    soInstanceManagerSimpleEntity();
    ~soInstanceManagerSimpleEntity();
    virtual void unitKey();
};

soInstanceManagerSimpleEntity<soEventUnit*, VelaVector>::soInstanceManagerSimpleEntity() : VelaHolder(&m_arrayVector) { }

soInstanceManagerSimpleEntity<soEventUnit*, VelaVector>::~soInstanceManagerSimpleEntity() { }
