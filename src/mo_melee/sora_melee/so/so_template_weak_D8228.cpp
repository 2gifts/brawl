#pragma force_active off
#define SO_ARRAY_LIST_UNIQ_HELPERS
#include <so/templates/so_array_value_soAnimCmdControlUnit.h>
#include <so/templates/so_instance_manager.h>

// The anim cmd control units of the enemy: the weak methods of the manager (the constructor and destructor belong
// to other units).
template <u32 C>
class soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C> : public soInstanceManagerFullProperty<soAnimCmdControlUnit> {
    soArrayList<soInstanceUnitFullProperty<soAnimCmdControlUnit>, C> m_arrayList; // 0x10

    s32 findInsertPos(s16 priority) const {
        if (priority <= -1)
            return size() - 1;
        for (s32 i = 0; i < (s32)size(); i++) {
            s16 p = const_cast<soArrayList<soInstanceUnitFullProperty<soAnimCmdControlUnit>, C>&>(m_arrayList).at(i).m_10;
            if (p <= -1)
                return i - 1;
            if (p > priority)
                return i - 1;
        }
        return size() - 1;
    }

public:
    virtual soAnimCmdControlUnit& at(s32 index);
    virtual soAnimCmdControlUnit& atIndex(s32 index);
    virtual s32 getId(s32 index);
    virtual u32 size() const;
    virtual bool isContain(s32) const;
    virtual void erase(s32);
    virtual void clear();
    virtual void set(const soAnimCmdControlUnit&, s32 index);
    virtual s32 add(soAnimCmdControlUnit&, s32, soAttributeFlag, s16);
    virtual u32 capacity();
    virtual soInstanceUnitFullProperty<soAnimCmdControlUnit>& atUnitIndexFast(s32 index);
    virtual s32 getIndex(s32 index) const;
    virtual void getAttributeArray(soAttributeFlag mask, soArray<soAnimCmdControlUnit*>& arr);
    virtual soAttributeFlag getAttribute(s32) const;
    virtual void getPriorityArray(soArray<soAnimCmdControlUnit*>& arr);
};

typedef soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, 11> Mgr;

template <u32 C>
s32 soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::add(soAnimCmdControlUnit& elm, s32 id, soAttributeFlag attr, s16 prio) {
    s32 prevPos = size() - 1;
    if (prio >= 0) {
        prevPos = findInsertPos(prio);
    }
    s32 idx = m_arrayList.insertSubPublic(prevPos, id);
    if (idx >= 0) {
        m_arrayList.atArrayIndex(idx) = soInstanceUnitFullProperty<soAnimCmdControlUnit>(elm, id, attr, prio);
    }
    return idx;
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::erase(s32 id) {
    m_arrayList.eraseSubPublic(id);
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::clear() {
    m_arrayList.clear();
}

template <u32 C>
soAnimCmdControlUnit& soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::at(s32 id) {
    isContain(id);
    return m_arrayList.atArrayIndex(id).m_element;
}

template <u32 C>
soAnimCmdControlUnit& soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::atIndex(s32 idx) {
    return m_arrayList.at(idx).m_element;
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::set(const soAnimCmdControlUnit& elm, s32 id) {
    soAnimCmdControlUnit& ref = at(id);
    ref = elm;
}

template <u32 C>
u32 soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::size() const {
    return m_arrayList.size();
}

template <u32 C>
bool soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::isContain(s32 id) const {
    return m_arrayList.isInUse(id);
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::getAttributeArray(soAttributeFlag mask, soArray<soAnimCmdControlUnit*>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        soArrayListUnit<soInstanceUnitFullProperty<soAnimCmdControlUnit>, s8>* unit = &m_arrayList.getUnits()[idx];
        soAttributeFlag attr = unit->m_element.getAttribute();
        if (attr.m_mask & mask.m_mask) {
            if (idx >= 0)
                static_cast<void>(m_arrayList.capacity());
            soAnimCmdControlUnit* p = &unit->m_element.m_element;
            arr.push(p);
        }
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = unit->m_next;
    }
}

template <u32 C>
soAttributeFlag soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::getAttribute(s32 id) const {
    if (!isContain(id)) {
        return soAttributeFlag(0);
    }
    return m_arrayList.atArrayIndex(id).getAttribute();
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::getPriorityArray(soArray<soAnimCmdControlUnit*>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        arr.push(&m_arrayList.getUnits()[idx].m_element.m_element);
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = m_arrayList.getUnits()[idx].m_next;
    }
}

template <u32 C>
s32 soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::getId(s32 idx) {
    return m_arrayList.at(idx).m_id;
}

template <u32 C>
u32 soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::capacity() {
    return m_arrayList.capacity();
}

template <u32 C>
soInstanceUnitFullProperty<soAnimCmdControlUnit>& soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::atUnitIndexFast(s32 idx) {
    return m_arrayList.at(idx);
}

template <u32 C>
s32 soInstanceManagerFullPropertyUniqImpl<soAnimCmdControlUnit, C>::getIndex(s32 id) const {
    return id;
}

// Members in the order of the original unit.
template s32 Mgr::add(soAnimCmdControlUnit&, s32, soAttributeFlag, s16);
template void Mgr::erase(s32);
template void Mgr::clear();
template soAnimCmdControlUnit& Mgr::at(s32);
template soAnimCmdControlUnit& Mgr::atIndex(s32);
template void Mgr::set(const soAnimCmdControlUnit&, s32);
template u32 Mgr::size() const;
template bool Mgr::isContain(s32) const;
template void Mgr::getAttributeArray(soAttributeFlag, soArray<soAnimCmdControlUnit*>&);
template soAttributeFlag Mgr::getAttribute(s32) const;
template void Mgr::getPriorityArray(soArray<soAnimCmdControlUnit*>&);
template s32 Mgr::getId(s32);
template u32 Mgr::capacity();
template soInstanceUnitFullProperty<soAnimCmdControlUnit>& Mgr::atUnitIndexFast(s32);
template s32 Mgr::getIndex(s32) const;
