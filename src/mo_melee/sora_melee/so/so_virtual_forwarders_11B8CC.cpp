#pragma force_active off
#include <types.h>

// MATCH-ONLY: two forwarding entries of the event observer vtables; the classes they call through are stand-ins.
struct VelaHalf {
    u16 m_value;
    VelaHalf() : m_value(0) { }
};

struct VelaTarget18 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void call(void* a, void* b, const VelaHalf& c, s32 d);
};

struct VelaTarget1 {
    virtual void v0();
    virtual void call();
};

extern "C" void fn_27_11B8CC(VelaTarget18* self, void* a, void* b) {
    self->call(a, b, VelaHalf(), -1);
}

extern "C" void fn_27_11B908(VelaTarget1* self) {
    self->call();
}
