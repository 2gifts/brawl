#pragma force_active off
#include <types.h>

// MATCH-ONLY: the two forwarders of the null outside observer manager (names not recovered; its vtable holds the first).
struct VelaAttribute {
    u16 m_flags;
    VelaAttribute(u16 flags) : m_flags(flags) { }
};

struct VelaManager {
    virtual void entry1();
    virtual void entry2();
    virtual void entry3();
    virtual void entry4();
    virtual void entry5();
    virtual void entry6();
    virtual void entry7();
    virtual void entry8();
    virtual void entry9();
    virtual void entry10();
    virtual void entry11();
    virtual void entry12();
    virtual void entry13();
    virtual void entry14();
    virtual void entry15();
    virtual void entry16();
    virtual void entry17();
    virtual void slot4C();
    virtual void add(void* element, s32 id, VelaAttribute attribute, s16 priority);
};

struct VelaSmall {
    virtual void entry1();
    virtual void slot0C();
};

extern "C" void fn_27_10EB60(VelaManager* self, void* element, s32 id) {
    self->add(element, id, VelaAttribute(0), -1);
}

extern "C" void fn_27_10EB9C(VelaSmall* self) {
    self->slot0C();
}
