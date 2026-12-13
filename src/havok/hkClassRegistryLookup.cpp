#include <havok/hkRegistry.h>

// HYPOTHESIS: the original file name is unknown. These two lookups sit alone between the last physics class file and
// the first animation class file, away from the rest of hkClassNameRegistry (hkBinaryPackfileReader.cpp) and
// hkVtableClassRegistry (hkVtableClassRegistry.cpp).

const hkClass* hkClassNameRegistry::getClassByName(const char* name) const {
    return m_map.getWithDefault(name, 0);
}

const hkClass* hkVtableClassRegistry::getClassFromVirtualInstance(const void* instance) const {
    return m_map.getWithDefault(*(const void* const*)instance, 0);
}
