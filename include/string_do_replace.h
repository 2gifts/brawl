#pragma once

namespace std {
template <class C, class Traits, class Allocator>
template <class Iterator>
basic_string<C, Traits, Allocator>& basic_string<C, Traits, Allocator>::do_replace(size_type pos, size_type n, Iterator first, Iterator last, random_access_iterator_tag tag) {
    bool wasLong = m_long.m_isLong;
    size_type kept;
    C* text;
    size_type size;
    size_type capacity;
    if (!wasLong) {
        size = m_short.m_size;
        text = m_short.m_data;
        capacity = ShortCapacity;
    } else {
        text = m_long.m_data;
        capacity = m_long.m_capacity;
        size = m_long.m_size;
    }
    if (pos > size) {
        __msl_error("basic_string: out_of_range");
    }
    size_type removed = min(n, size - pos);
    size_type added = countRange(first, last);
    if (added > max_size() || (kept = size - removed) > max_size() - added) {
        __msl_error("basic_string: length_error");
    }
    size_type newSize = added + kept;
    size_type tail = size - (pos + removed);
    if (newSize >= capacity) {
        size_type newCapacity = align(capacity);
        while (newCapacity < newSize + 1) {
            newCapacity = align(newCapacity * 2);
        }
        C* newText = Allocator().allocate(newCapacity);
        if (pos != 0) {
            memcpy(newText, text, pos);
        }
        copyRange(first, last, newText + pos);
        if (tail != 0) {
            memcpy(newText + pos + added, text + pos + removed, tail);
        }
        Traits::assign(newText[newSize], C());
        if (wasLong) {
            Allocator().deallocate(text);
        } else {
            m_long.m_isLong = true;
        }
        m_long.m_data = newText;
        m_long.m_size = newSize;
        m_long.m_capacity = newCapacity;
    } else {
        basic_string copy;
        // the new text is a part of this string that the move of the tail would overwrite
        if (tail != 0 && text + pos + added < last && last <= text + size) {
            copy.do_replace(0, copy.size(), first, last, iteratorCategory(first));
            first = copy.data();
        }
        if (tail != 0) {
            memmove(text + pos + added, text + pos + removed, tail);
        }
        memmove(text + pos, first, added);
        Traits::assign(text[newSize], C());
        if (!wasLong) {
            m_short.m_size = newSize;
        } else {
            m_long.m_size = newSize;
        }
    }
    return *this;
}

} // namespace std
