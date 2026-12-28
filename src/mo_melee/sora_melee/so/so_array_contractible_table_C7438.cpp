#define SO_ARRAY_LIST_CTOR_FLAG_DEFINE
#pragma force_active off
#include <types.h>
#include <so/so_array.h>

struct acCmdArgConv;
struct soMotionData;
struct soStatusData { u32 m_data[4]; };
struct acAnimCmdConv;
class soKineticEnergy;
template <class T>
class soInstanceUnitFullProperty;

// MATCH-ONLY: stand-ins with the real layout. Their key virtuals are defined nowhere in this unit, so no vtable or
// weak member comes out here.
class VelaTableSlotsconstacCmdArgConv {
public:
    virtual bool isNull() const;
    virtual const acCmdArgConv& at(s32 index);
    virtual const acCmdArgConv& at(s32 index) const;
    virtual s32 size() const;
    virtual bool isEmpty() const;
    virtual void dtorSlot();
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual const acCmdArgConv& atSub(s32 index) const;
};

template <>
class soArrayContractibleTable<const acCmdArgConv> : public VelaTableSlotsconstacCmdArgConv, public soConnectable<soArrayContractibleTable<const acCmdArgConv> > {
    const acCmdArgConv* m_elements;
    s32 m_size;

public:
    virtual void unitKey();
    soArrayContractibleTable(const soArrayContractibleTable& other);
};

class VelaTableSlotsconstsoMotionData {
public:
    virtual bool isNull() const;
    virtual const soMotionData& at(s32 index);
    virtual const soMotionData& at(s32 index) const;
    virtual s32 size() const;
    virtual bool isEmpty() const;
    virtual void dtorSlot();
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual const soMotionData& atSub(s32 index) const;
};

template <>
class soArrayContractibleTable<const soMotionData> : public VelaTableSlotsconstsoMotionData, public soConnectable<soArrayContractibleTable<const soMotionData> > {
    const soMotionData* m_elements;
    s32 m_size;

public:
    virtual void unitKey();
    soArrayContractibleTable(const soMotionData* elmnts, s32 size);
};

class VelaTableSlotsconstsoStatusData {
public:
    virtual bool isNull() const;
    virtual const soStatusData& at(s32 index);
    virtual const soStatusData& at(s32 index) const;
    virtual s32 size() const;
    virtual bool isEmpty() const;
    virtual void dtorSlot();
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual const soStatusData& atSub(s32 index) const;
};

template <>
class soArrayContractibleTable<const soStatusData> : public VelaTableSlotsconstsoStatusData, public soConnectable<soArrayContractibleTable<const soStatusData> > {
    const soStatusData* m_elements;
    s32 m_size;

public:
    virtual void unitKey();
    soArrayContractibleTable();
    soArrayContractibleTable(const soStatusData* elmnts, s32 size);
    virtual ~soArrayContractibleTable();
    virtual const soStatusData& at(s32 index);
    virtual const soStatusData& at(s32 index) const;
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual bool isNull() const;
    virtual const soStatusData& atSub(s32 index) const;
};

template <>
class soArrayFixed<const soStatusData> {
public:
    virtual bool isNull() const;
    virtual const soStatusData& at(s32 index);
    virtual const soStatusData& at(s32 index) const;
    virtual s32 size() const;
    bool isEmpty() const;
};

class VelaTableSlotsconstacAnimCmdConv {
public:
    virtual bool isNull() const;
    virtual const acAnimCmdConv*& at(s32 index);
    virtual const acAnimCmdConv* const& at(s32 index) const;
    virtual s32 size() const;
    virtual bool isEmpty() const;
    virtual void dtorSlot();
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual const acAnimCmdConv*& atSub(s32 index) const;
};

template <>
class soArrayContractibleTable<const acAnimCmdConv*> : public VelaTableSlotsconstacAnimCmdConv, public soConnectable<soArrayContractibleTable<const acAnimCmdConv*> > {
    const acAnimCmdConv** m_elements;
    s32 m_size;

public:
    virtual void unitKey();
    soArrayContractibleTable();
    soArrayContractibleTable(const acAnimCmdConv** elmnts, s32 size);
    virtual ~soArrayContractibleTable();
    soArrayContractibleTable& operator=(const soArrayContractibleTable& other);
    virtual const acAnimCmdConv*& at(s32 index);
    virtual const acAnimCmdConv* const& at(s32 index) const;
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual s32 size() const;
    virtual bool isNull() const;
    virtual const acAnimCmdConv*& atSub(s32 index) const;
};

template <>
class soArrayListUnit<soInstanceUnitFullProperty<soKineticEnergy*>, s8> {
    u32 m_data[5];

public:
    soArrayListUnit();
    ~soArrayListUnit();
};

template <>
class soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 10> {
public:
    virtual bool isNull() const;
    virtual void entry1();
    virtual void entry2();
    virtual void entry3();
    virtual void entry4();
    virtual void entry5();
    virtual void entry6();
    virtual void entry7();
    virtual void clear();

private:
    s32 m_freeIndex : sizeof(bit_width<10>) + 1;
    s32 m_topIndex : sizeof(bit_width<10>) + 1;
    s32 m_lastIndex : sizeof(bit_width<10>) + 1;
    s32 m_size : sizeof(bit_width<10>) + 1;
    soArrayListUnit<soInstanceUnitFullProperty<soKineticEnergy*>, s8> m_units[10];

public:
    soArrayList(s32 flag);
    virtual ~soArrayList();
};

soArrayContractibleTable<const acCmdArgConv>::soArrayContractibleTable(const soArrayContractibleTable& other)
    : soConnectable<soArrayContractibleTable<const acCmdArgConv> >(other), m_elements(other.m_elements), m_size(other.m_size) {
    if (!other.m_elements) {
        m_size = 0;
    }
}
soArrayContractibleTable<const soMotionData>::soArrayContractibleTable(const soMotionData* elmnts, s32 size) : m_elements(elmnts), m_size(size) {
    if (!elmnts) {
        m_size = 0;
    }
}
soArrayContractibleTable<const soStatusData>::soArrayContractibleTable() : m_elements(nullptr), m_size(0) { }
soArrayContractibleTable<const soStatusData>::soArrayContractibleTable(const soStatusData* elmnts, s32 size) : m_elements(elmnts), m_size(size) {
    if (!elmnts) {
        m_size = 0;
    }
}
soArrayContractibleTable<const soStatusData>::~soArrayContractibleTable() { }
__declspec(weak) const soStatusData& soArrayContractibleTable<const soStatusData>::at(s32 index) {
    return atSub(index);
}
const soStatusData& soArrayContractibleTable<const soStatusData>::at(s32 index) const {
    return atSub(index);
}
void soArrayContractibleTable<const soStatusData>::shift() {
    if (!this->isEmpty()) {
        if (m_size > 0) {
            if (--m_size <= 0) {
                m_elements = nullptr;
            } else {
                m_elements++;
            }
        } else if (this->m_link) {
            this->m_link->shift();
        }
    }
}
void soArrayContractibleTable<const soStatusData>::pop() {
    if (this->m_link && !this->m_link->isEmpty()) {
        this->m_link->pop();
    } else if (m_size > 0) {
        m_size--;
    }
}
void soArrayContractibleTable<const soStatusData>::clear() {
    if (this->m_link) {
        this->m_link->clear();
    }
    m_elements = nullptr;
    m_size = 0;
}
bool soArrayContractibleTable<const soStatusData>::isNull() const {
    return false;
}
__declspec(weak) const soStatusData& soArrayContractibleTable<const soStatusData>::atSub(s32 index) const {
    if (index >= m_size && this->m_link) {
        return this->m_link->at(index - m_size);
    }
    return m_elements[index];
}
bool soArrayFixed<const soStatusData>::isEmpty() const {
    return this->size() == 0;
}
soArrayContractibleTable<const acAnimCmdConv*>::soArrayContractibleTable() : m_elements(nullptr), m_size(0) { }
soArrayContractibleTable<const acAnimCmdConv*>::soArrayContractibleTable(const acAnimCmdConv** elmnts, s32 size) : m_elements(elmnts), m_size(size) {
    if (!elmnts) {
        m_size = 0;
    }
}
soArrayContractibleTable<const acAnimCmdConv*>::~soArrayContractibleTable() { }
soArrayContractibleTable<const acAnimCmdConv*>& soArrayContractibleTable<const acAnimCmdConv*>::operator=(const soArrayContractibleTable<const acAnimCmdConv*>& other) {
    if (this == &other)
        return *this;
    soConnectable<soArrayContractibleTable<const acAnimCmdConv*> >::operator=(other);
    const acAnimCmdConv** elms = other.m_elements;
    m_elements = elms;
    m_size = other.m_size;
    if (elms == nullptr)
        m_size = 0;
    return *this;
}
const acAnimCmdConv*& soArrayContractibleTable<const acAnimCmdConv*>::at(s32 index) {
    return atSub(index);
}
const acAnimCmdConv* const& soArrayContractibleTable<const acAnimCmdConv*>::at(s32 index) const {
    return atSub(index);
}
void soArrayContractibleTable<const acAnimCmdConv*>::shift() {
    if (!this->isEmpty()) {
        if (m_size > 0) {
            if (--m_size <= 0) {
                m_elements = nullptr;
            } else {
                m_elements++;
            }
        } else if (this->m_link) {
            this->m_link->shift();
        }
    }
}
void soArrayContractibleTable<const acAnimCmdConv*>::pop() {
    if (this->m_link && !this->m_link->isEmpty()) {
        this->m_link->pop();
    } else if (m_size > 0) {
        m_size--;
    }
}
void soArrayContractibleTable<const acAnimCmdConv*>::clear() {
    if (this->m_link) {
        this->m_link->clear();
    }
    m_elements = nullptr;
    m_size = 0;
}
s32 soArrayContractibleTable<const acAnimCmdConv*>::size() const {
    s32 res = m_size;
    if (!m_elements) {
        res = 0;
    }
    if (this->m_link) {
        return res + this->m_link->size();
    }
    return res;
}
bool soArrayContractibleTable<const acAnimCmdConv*>::isNull() const {
    return false;
}
const acAnimCmdConv*& soArrayContractibleTable<const acAnimCmdConv*>::atSub(s32 index) const {
    if (index >= m_size && this->m_link) {
        return this->m_link->at(index - m_size);
    }
    return m_elements[index];
}
soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 10>::soArrayList(s32) : m_freeIndex(-1), m_topIndex(-1), m_lastIndex(-1) {
    clear();
}
soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 10>::~soArrayList() { }
