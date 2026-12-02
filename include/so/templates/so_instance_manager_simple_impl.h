#pragma once

// Members of the simple instance managers (gated by SO_TEMPLATE_WEAK_510C4 / SO_TEMPLATE_WEAK_8FA24 in
// so/so_instance_manager.h). The ids are kept sorted, so lookups are binary searches over the array.

template <class T, class U, class V>
T& soInstanceManagerFixedSimple<T, U, V>::at(s32 id) {
    s32 idx;
    if (isEmpty() == true) {
        idx = -1;
    } else {
        s32 end = m_array->size() - 1;
        idx = searchIndexSub(id, 0, end);
    }
    if (idx >= 0) {
        m_array->size();
        return m_array->at(idx).m_element;
    }
}

template <class T, class U, class V>
T& soInstanceManagerFixedSimple<T, U, V>::atIndex(s32 index) {
    return m_array->at(index).m_element;
}

template <class T, class U, class V>
s32 soInstanceManagerFixedSimple<T, U, V>::getId(s32 index) {
    return m_array->at(index).m_id;
}

template <class T, class U, class V>
u32 soInstanceManagerFixedSimple<T, U, V>::size() const {
    return m_array->size();
}

template <class T, class U, class V>
bool soInstanceManagerFixedSimple<T, U, V>::isContain(s32 id) const {
    s32 idx = -1;
    if (id != -1) {
        if (isEmpty() == true) {
            idx = -1;
        } else {
            s32 end = m_array->size() - 1;
            idx = searchIndexSub(id, 0, end);
        }
    }
    return idx >= 0;
}

template <class T, class U, class V>
s32 soInstanceManagerFixedSimple<T, U, V>::searchIndexSub(s32 id, s32 start, s32 end) const {
    s32 mid = start + (end - start) / 2;
    s32 midId = m_array->at(mid).m_id;
    if (midId == id)
        return mid;
    if (start == end)
        return -1;
    if (midId < id)
        return searchIndexSub(id, mid + 1, end);
    else if (midId > id)
        return searchIndexSub(id, start, mid);
    return -1;
}

template <class T, class U>
T& soInstanceManagerSimple<T, U>::at(s32 index) {
    return m_fixedSimple.at(index);
}

template <class T, class U>
T& soInstanceManagerSimple<T, U>::atIndex(s32 index) {
    return m_fixedSimple.atIndex(index);
}

template <class T, class U>
s32 soInstanceManagerSimple<T, U>::getId(s32 index) {
    return m_fixedSimple.getId(index);
}

template <class T, class U>
u32 soInstanceManagerSimple<T, U>::size() const {
    return m_fixedSimple.size();
}

template <class T, class U>
void soInstanceManagerSimple<T, U>::clear() {
    m_fixedSimple.m_array->clear();
}

template <class T, class U>
void soInstanceManagerSimple<T, U>::set(const T& elm, s32 index) {
    T& ref = at(index);
    ref = elm;
}

template <class T, class U>
s32 soInstanceManagerSimple<T, U>::searchInsertIndexSub(s32 id, s32 start, s32 end) {
    s32 mid = start + (end - start) / 2;
    s32 midId = m_fixedSimple.m_array->at(mid).m_id;
    if (midId == id) {
        return -1;
    } else if (midId < id) {
        if (start == end)
            return mid + 1;
        return searchInsertIndexSub(id, mid + 1, end);
    } else if (midId > id) {
        if (start == end)
            return mid;
        return searchInsertIndexSub(id, start, mid);
    }
    return -1;
}

template <class T, class U>
inline s32 soInstanceManagerSimple<T, U>::getFreeId() const {
    if (m_fixedSimple.m_array->isFull() == true)
        return 0x7FFF;
    if (this->isEmpty() == true)
        return 0;
    soArray<U>* arr = m_fixedSimple.m_array;
    s32 end = arr->size() - 1;
    if (arr->at(end).m_id < 0x7FFF) {
        end = arr->size() - 1;
        return arr->at(end).m_id + 1;
    }
    for (s32 i = arr->size() - 1; i >= 0; i--) {
        if (i == 0) {
            if (arr->at(i).m_id == 0)
                return -1;
            return arr->at(i).m_id - 1;
        }
        if (arr->at(i).m_id - 1 > arr->at(i - 1).m_id)
            return arr->at(i).m_id - 1;
        return -1;
    }
    return -1;
}

template <class T, class U>
s32 soInstanceManagerSimple<T, U>::searchInsertIndex(s32 id) {
    if (isEmpty() == true)
        return 0;
    s32 end = m_fixedSimple.size() - 1;
    return searchInsertIndexSub(id, 0, end);
}

template <class T, class U>
s32 soInstanceManagerSimple<T, U>::add(T& elm, s32 id) {
    soArray<U>* arr = m_fixedSimple.m_array;
    if (arr->isFull() == true || isContain(id) == true)
        return -1;
    if (id <= -1) {
        id = getFreeId();
        if (id <= -1)
            return -1;
    }
    s32 idx = searchInsertIndex(id);
    if (idx < 0)
        return -1;
    arr->insert(idx, castUnitType<const T>::cast(elm, id));
    return id;
}

template <class T, class U>
void soInstanceManagerSimple<T, U>::erase(s32 id) {
    s32 idx;
    if (m_fixedSimple.isEmpty() == true) {
        idx = -1;
    } else {
        s32 end = m_fixedSimple.m_array->size() - 1;
        idx = m_fixedSimple.searchIndexSub(id, 0, end);
    }
    m_fixedSimple.m_array->erase(idx);
}

template <class T, class U>
template <class X>
U soInstanceManagerSimple<T, U>::castUnitType<X>::cast(X& elm, s32 id) {
    return U(const_cast<T&>(elm), id);
}
