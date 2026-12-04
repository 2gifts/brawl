#pragma force_active off
#define SO_ARRAY_LIST_UNIQ_HELPERS
class soKineticEnergy;
#include <so/templates/so_instance_manager.h>

// The kinetic energies of the item module: the weak methods of the manager (the constructor and destructor belong
// to other units).
template <u32 C>
class soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C> : public soInstanceManagerFullProperty<soKineticEnergy*> {
    soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, C> m_arrayList; // 0x10

    s32 findInsertPos(s16 priority) const {
        if (priority <= -1)
            return size() - 1;
        for (s32 i = 0; i < (s32)size(); i++) {
            s16 p = const_cast<soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, C>&>(m_arrayList).at(i).m_10;
            if (p <= -1)
                return i - 1;
            if (p > priority)
                return i - 1;
        }
        return size() - 1;
    }

public:
    virtual soKineticEnergy*& at(s32 index);
    virtual soKineticEnergy*& atIndex(s32 index);
    virtual s32 getId(s32 index);
    virtual u32 size() const;
    virtual bool isContain(s32) const;
    virtual void erase(s32);
    virtual void clear();
    virtual void set(soKineticEnergy* const&, s32 index);
    virtual s32 add(soKineticEnergy*&, s32, soAttributeFlag, s16);
    virtual u32 capacity();
    virtual soInstanceUnitFullProperty<soKineticEnergy*>& atUnitIndexFast(s32 index);
    virtual s32 getIndex(s32 index) const;
    virtual void getAttributeArray(soAttributeFlag mask, soArray<soKineticEnergy**>& arr);
    virtual soAttributeFlag getAttribute(s32) const;
    virtual void getPriorityArray(soArray<soKineticEnergy**>& arr);
};

typedef soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 10> Mgr;

template <u32 C>
s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::add(soKineticEnergy*& elm, s32 id, soAttributeFlag attr, s16 prio) {
    s32 prevPos = size() - 1;
    if (prio >= 0) {
        prevPos = findInsertPos(prio);
    }
    s32 idx = m_arrayList.insertSubPublic(prevPos, id);
    if (idx >= 0) {
        m_arrayList.atArrayIndex(idx) = soInstanceUnitFullProperty<soKineticEnergy*>(elm, id, attr, prio);
    }
    return idx;
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::erase(s32 id) {
    m_arrayList.eraseSubPublic(id);
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::clear() {
    m_arrayList.clear();
}

template <u32 C>
soKineticEnergy*& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::at(s32 id) {
    isContain(id);
    return m_arrayList.atArrayIndex(id).m_element;
}

template <u32 C>
soKineticEnergy*& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::atIndex(s32 idx) {
    return m_arrayList.at(idx).m_element;
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::set(soKineticEnergy* const& elm, s32 id) {
    soKineticEnergy*& ref = at(id);
    ref = elm;
}

template <u32 C>
u32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::size() const {
    return m_arrayList.size();
}

template <u32 C>
bool soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::isContain(s32 id) const {
    return m_arrayList.isInUse(id);
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::getAttributeArray(soAttributeFlag mask, soArray<soKineticEnergy**>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        soArrayListUnit<soInstanceUnitFullProperty<soKineticEnergy*>, s8>* unit = &m_arrayList.getUnits()[idx];
        soAttributeFlag attr = unit->m_element.getAttribute();
        if (attr.m_mask & mask.m_mask) {
            if (idx >= 0)
                static_cast<void>(m_arrayList.capacity());
            soKineticEnergy** p = &unit->m_element.m_element;
            arr.push(p);
        }
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = unit->m_next;
    }
}

template <u32 C>
soAttributeFlag soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::getAttribute(s32 id) const {
    if (!isContain(id)) {
        return soAttributeFlag(0);
    }
    return m_arrayList.atArrayIndex(id).getAttribute();
}

template <u32 C>
void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::getPriorityArray(soArray<soKineticEnergy**>& arr) {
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
s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::getId(s32 idx) {
    return m_arrayList.at(idx).m_id;
}

template <u32 C>
u32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::capacity() {
    return m_arrayList.capacity();
}

template <u32 C>
soInstanceUnitFullProperty<soKineticEnergy*>& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::atUnitIndexFast(s32 idx) {
    return m_arrayList.at(idx);
}

template <u32 C>
s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, C>::getIndex(s32 id) const {
    return id;
}

// Members in the order of the original unit.
template s32 Mgr::add(soKineticEnergy*&, s32, soAttributeFlag, s16);
template void Mgr::erase(s32);
template void Mgr::clear();
template soKineticEnergy*& Mgr::at(s32);
template soKineticEnergy*& Mgr::atIndex(s32);
template void Mgr::set(soKineticEnergy* const&, s32);
template u32 Mgr::size() const;
template bool Mgr::isContain(s32) const;
template void Mgr::getAttributeArray(soAttributeFlag, soArray<soKineticEnergy**>&);
template soAttributeFlag Mgr::getAttribute(s32) const;
template void Mgr::getPriorityArray(soArray<soKineticEnergy**>&);
template s32 Mgr::getId(s32);
template u32 Mgr::capacity();
template soInstanceUnitFullProperty<soKineticEnergy*>& Mgr::atUnitIndexFast(s32);
template s32 Mgr::getIndex(s32) const;
