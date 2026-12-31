#pragma once

namespace std {
template <class T>
class auto_ptr {
public:
#ifdef AUTO_PTR_CTOR_DEFAULT_ARG // Opt-in: the library's constructor; arrays then get a generated default constructor, emitted late.
    explicit auto_ptr(T* ptr = 0) : unk0(ptr) {}
#else
    auto_ptr() : unk0(0) {}
#endif
    ~auto_ptr() { delete unk0; }
    T* get() const { return unk0; }
    T* operator->() const { return unk0; }
    T* release() {
        T* pointer = unk0;
        unk0 = 0;
        return pointer;
    }
    void reset(T* pointer) {
        if (unk0 != pointer) {
            delete unk0;
            unk0 = pointer;
        }
    }
private:
    T* unk0;
};
}
