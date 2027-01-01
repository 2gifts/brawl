#pragma once

// The simple instance managers with their members, for the units that own the weak copies. so/so_instance_manager.h includes
// this for SO_INSTANCE_MANAGER_SIMPLE_MEMBERS. The ids are kept sorted, so lookups are binary searches over the array.
// BYTES: written in the class, each member comes out right after its first caller, as in the original event system.

template <class T, class U, class V>
class soInstanceManagerFixedSimple : public soInstanceManagerFixed<T> {
public:
    virtual T& at(s32 id) {
        s32 idx = searchIndex(id);
        if (idx >= 0)
            m_array->size();
        return m_array->at(idx).m_element;
    }
    virtual T& atIndex(s32 index) {
        return m_array->at(index).m_element;
    }
    virtual u32 size() const {
        return m_array->size();
    }
    virtual bool isContain(s32 id) const {
        return id != -1 && searchIndex(id) >= 0;
    }
    // HYPOTHESIS: the lookup the contain test, at and erase share (an inline in the original).
    s32 searchIndex(s32 id) const {
        if (isEmpty() == true)
            return -1;
        return searchIndexSub(id, 0, m_array->size() - 1);
    }
    s32 searchIndexSub(s32 id, s32 start, s32 end) const {
        s32 midId;
        s32 mid = start + (end - start) / 2;
        midId = m_array->at(mid).m_id;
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
#ifdef SO_INSTANCE_MANAGER_SIMPLE_SEARCH_RECORD
    s32 searchRecord(s32 id) const;
#endif
    virtual s32 getId(s32 index) {
        return m_array->at(index).m_id;
    }

    V* m_array;

    soInstanceManagerFixedSimple(V* arrPtr) : m_array(arrPtr) { }
};

template <class T, class U = soInstanceUnit<T> >
class soInstanceManagerSimple : public soInstanceManager<T> {
public:
    soInstanceManagerFixedSimple<T, U, soArray<U> > m_fixedSimple;

    soInstanceManagerSimple(soArray<U>* arrPtr) : m_fixedSimple(arrPtr) { }
    virtual s32 add(T& elm, s32 id) {
        soArray<U>* arr = m_fixedSimple.m_array;
        if (arr->isFull() == true || isContain(id) == true)
            return -1;
        if (id <= -1) {
            // The free-id search writes straight into id (the original keeps the loop counter in id's register).
            if (m_fixedSimple.m_array->isFull() == true) {
                id = 0x7FFF;
            } else if (this->isEmpty() == true) {
                id = 0;
            } else {
                soArray<U>* a = m_fixedSimple.m_array;
                s32 end = a->size() - 1;
                s32 prev;
                if (a->at(end).m_id < 0x7FFF) {
                    end = a->size() - 1;
                    id = a->at(end).m_id + 1;
                } else {
                    for (id = a->size() - 1; id >= 0; id--) {
                        if (id == 0) {
                            if (a->at(id).m_id == 0)
                                id = -1;
                            else
                                id = a->at(id).m_id - 1;
                            goto found;
                        }
                        prev = a->at(id - 1).m_id;
                        if (a->at(id).m_id - 1 > prev)
                            id = a->at(id).m_id - 1;
                        else
                            id = -1;
                        goto found;
                    }
                    id = -1;
                found:;
                }
            }
            if (id <= -1)
                return -1;
        }
        s32 idx = searchInsertIndex(id);
        if (idx < 0)
            return -1;
        arr->insert(idx, castUnitType<const T>::cast(elm, id));
        return id;
    }
    virtual void erase(s32 id) {
        m_fixedSimple.m_array->erase(m_fixedSimple.searchIndex(id));
    }
    virtual void clear() {
        m_fixedSimple.m_array->clear();
    }
    virtual T& at(s32 index) {
        return m_fixedSimple.at(index);
    }
    virtual T& atIndex(s32 index) {
        return m_fixedSimple.atIndex(index);
    }
    virtual void set(const T& elm, s32 index) {
        T& ref = at(index);
        ref = elm;
    }
    virtual u32 size() const {
        return m_fixedSimple.size();
    }
#ifdef SO_INSTANCE_MANAGER_SIMPLE_CONTAIN_IN_CLASS
    // BYTES: opt-in (so_event_system.cpp): the record's constructor comes out right after add(), which needs this test.
    virtual bool isContain(s32 id) const {
        if (id <= -1)
            return false;
        return m_fixedSimple.searchRecord(id) >= 0;
    }
#else
    virtual bool isContain(s32) const;
#endif
    virtual s32 getId(s32 index) {
        return m_fixedSimple.getId(index);
    }
    s32 searchInsertIndex(s32 id) {
        if (isEmpty() == true)
            return 0;
        s32 end = m_fixedSimple.size() - 1;
        return searchInsertIndexSub(id, 0, end);
    }
    s32 searchInsertIndexSub(s32 id, s32 start, s32 end) {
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
    template <class X>
    struct castUnitType {
        static U cast(X& elm, s32 id) __attribute__((never_inline)) {
            return U(const_cast<T&>(elm), id);
        }
    };
};

// The simple manager's contain test searches its array for a record with the id through a by-value comparator
// (one-byte object). HYPOTHESIS: names; the out-of-line search is fn_27_55320 of sora_melee.
template <class U>
struct soInstanceUnitIdCompare {
    s32 operator()(const U& a, const U& b) const {
        if (a.m_id == b.m_id)
            return 0;
        return (a.m_id < b.m_id) ? -1 : 1;
    }
};

#ifdef SO_INSTANCE_MANAGER_SIMPLE_SEARCH_RECORD
// BYTES: opt-in (so_stage_object.cpp, whose copies come out in the original's order only in this form): the search is a
// member of a class template, and the contain test reaches it through its fixed view. HYPOTHESIS: names. The free
// function below is the same search in the units that do not opt in.
template <class U, class C>
class soArraySearcher {
public:
    // Returns the index of the matching record, or -(start + 1) when the range closes without one.
    static s32 search(const U& key, const soArray<U>* arr, C comp, s32 start, s32 end) {
        s32 mid = start + (end - start) / 2;
        s32 c = comp(key, arr->at(mid));
        if (c == 0)
            return mid;
        if (start == end)
            return -(start + 1);
        if (c > 0)
            return search(key, arr, comp, mid + 1, end);
        return search(key, arr, comp, start, mid);
    }
};

template <class T, class U, class V>
inline s32 soInstanceManagerFixedSimple<T, U, V>::searchRecord(s32 id) const {
    const V* arr = m_array;
    U key;
    key.m_id = id;
    if (arr->isEmpty() == true)
        return -1;
    return soArraySearcher<U, soInstanceUnitIdCompare<U> >::search(key, arr, soInstanceUnitIdCompare<U>(), 0, arr->size() - 1);
}

#ifndef SO_INSTANCE_MANAGER_SIMPLE_CONTAIN_IN_CLASS
template <class T, class U>
bool soInstanceManagerSimple<T, U>::isContain(s32 id) const {
    if (id <= -1)
        return false;
    return m_fixedSimple.searchRecord(id) >= 0;
}
#endif
#else
// Returns the index of the matching record, or -(start + 1) when the range closes without one.
template <class U, class C>
s32 soArrayBinarySearch(const U& key, const soArray<U>* arr, C comp, s32 start, s32 end) {
    s32 mid = start + (end - start) / 2;
    s32 c = comp(key, arr->at(mid));
    if (c == 0)
        return mid;
    if (start == end)
        return -(start + 1);
    if (c > 0)
        return soArrayBinarySearch(key, arr, comp, mid + 1, end);
    return soArrayBinarySearch(key, arr, comp, start, mid);
}

template <class U, class C>
s32 soArrayBinarySearch(const U& key, const soArray<U>* arr, C comp) {
    if (arr->isEmpty() == true)
        return -1;
    return soArrayBinarySearch(key, arr, comp, 0, arr->size() - 1);
}

template <class T, class U>
bool soInstanceManagerSimple<T, U>::isContain(s32 id) const {
    if (id <= -1)
        return false;
    const soArray<U>* arr = m_fixedSimple.m_array;
    U key;
    key.m_id = id;
    return soArrayBinarySearch(key, arr, soInstanceUnitIdCompare<U>()) >= 0;
}
#endif
