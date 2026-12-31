#include <havok/hkError.h>
#include <havok/hkIostream.h>

template <>
hkError* hkSingleton<hkError>::s_instance = 0;

// Reports a bad reference count. HYPOTHESIS: the name. Nothing calls it, so the linker drops the code; only its strings
// are left in the original's data.
void hkReferenceCountError(const hkReferencedObject* obj, const char* where) {
    char buf[0x200];
    hkOstream os(buf, 0x200, hkBool(true));
    os << "Reference count error on object " << (const void*)obj << " with ref count of "
       << (int)obj->m_referenceCount << " in " << where << ".\n"
       << " * Are you calling delete instead of removeReference?\n"
       << " * Have you called removeReference too many times?\n"
       << " * Is this a valid object?\n"
       << " * Do you have more than 32768 references? (unlikely)\n";
    hkErrorMessage(buf);
}

void hkErrorMessage(const char* msg) {
    char buf[0x200];
    hkBool isString(true);
    hkOstream os(buf, 0x200, isString);
    os << msg;
    hkError::getInstance().message(3, 0x2636FE25, buf, "hkError.cpp", 27);
}
