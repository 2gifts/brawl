#include <havok/hkBinaryPackfileReader.h>
#include <havok/hkPackfileObjectUpdateTracker.h>

// BYTES: hkBinaryPackfileReader.cpp calls this member out of line, and its only copy opens this file.
// HYPOTHESIS: the original instantiates it here explicitly.
template <typename Value>
int hkPointerMultiMap<Value>::getFreeIndex() {
    int idx = m_freeList;
    if (idx != -1) {
        m_freeList = m_elements[idx].m_next;
    } else {
        idx = m_elements.m_size;
        if (m_elements.getSize() == m_elements.getCapacity()) {
            hkArrayUtil::_reserveMore(&m_elements, sizeof(Entry));
        }
        m_elements.m_size++;
    }
    return idx;
}

template int hkPointerMultiMap<void**>::getFreeIndex();

namespace {

int extractAndAdvanceInt(const char* base, int& offset);

const char* extractAndAdvanceString(const char* base, int& offset) {
    const char* s = base + offset;
    const char* c = s;
    int len = 0;
    while (*c != 0) {
        len++;
        c++;
    }
    for (; (len & 3) != 0; len++) {
    }
    offset += len;
    return s;
}

} // namespace

void hkPackfileSectionHeader::getExports(void* sectionData, hkArray<hkPackfileData::Export>& exports) const {
    const char* table = (const char*)sectionData + m_exportsOffset;
    int offset = 0;
    while (offset < m_importsOffset - m_exportsOffset) {
        int dataOffset = extractAndAdvanceInt(table, offset);
        if (dataOffset == -1) {
            break;
        }
        const char* name = extractAndAdvanceString(table, offset);
        hkPackfileData::Export& e = exports.expandOne();
        e.m_name = name;
        e.m_object = (char*)sectionData + dataOffset;
    }
}

namespace {

#pragma scheduling off
int extractAndAdvanceInt(const char* base, int& offset) {
    int cur = offset;
    offset = cur + 4;
    return *(const int*)(base + cur);
}
#pragma scheduling reset

} // namespace

void hkPackfileSectionHeader::getImports(void* sectionData, hkArray<hkPackfileData::Import>& imports) const {
    const char* table = (const char*)sectionData + m_importsOffset;
    int offset = 0;
    while (offset < m_endOffset - m_importsOffset) {
        int dataOffset = extractAndAdvanceInt(table, offset);
        if (dataOffset == -1) {
            break;
        }
        const char* name = extractAndAdvanceString(table, offset);
        hkPackfileData::Import& e = imports.expandOne();
        e.m_name = name;
        e.m_object = (char*)sectionData + dataOffset;
    }
}
