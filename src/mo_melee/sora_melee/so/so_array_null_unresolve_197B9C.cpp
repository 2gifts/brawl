#pragma force_active off
#include <types.h>
#include <mt/mt_vector.h>

class wnPikminPikmin;

extern const float lbl_27_rodata_2708; // the shared 0.0f of another unit

// MATCH-ONLY: stand-ins with the real layout. Their key virtuals are defined nowhere in this unit, so no vtable or
// weak member comes out here.
template <class T>
class soArrayNull;
template <class T>
class soInterpolation;
template <class T, class I>
class soArrayListUnit;
template <>
class soArrayListUnit<wnPikminPikmin*, s8> {
    bool m_isUsed : 1;
    u32 m_element;
    s8 m_prev;
    s8 m_next;

public:
    soArrayListUnit();
    ~soArrayListUnit();
};

class soAreaWind;
class soOtherAnim;
class soShakeTerm;
class soPartialAnim;
class efScreenHandle;
class soControllerImpl;
class soEffectContinual;
class soPhysicsIKHandle;
class soModelVirtualNode;
template <>
class soArrayNull<soAreaWind > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soOtherAnim > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soShakeTerm > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soPartialAnim > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<efScreenHandle > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soControllerImpl > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soEffectContinual > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soPhysicsIKHandle > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soModelVirtualNode > {
public:
    soArrayNull();
    virtual void unitKey();
};

class soControllerClatter {
public:
    soControllerClatter();
};

typedef soInterpolation<Vec3f> VelaInterpolation;
template <>
class soArrayNull<soControllerClatter > {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<VelaInterpolation > {
public:
    soArrayNull();
    virtual void unitKey();
};

class acCmdInterpreterStackData {
public:
    u32 unk0;
    u32 unk4;
    u8 unk8;
    u32 unkc;
    float unk10;

    acCmdInterpreterStackData() : unk0(-1), unk4(0), unk8(0), unkc(0), unk10(lbl_27_rodata_2708) { }
    void construct() {
        unk0 = -1;
        unk4 = 0;
        unk8 = 0;
        unkc = 0;
        unk10 = lbl_27_rodata_2708;
    }
};

// MATCH-ONLY: the null element and its guard are the weak statics of the template member. A specialization cannot
// name them that way, so symbols.txt gives them plain names and the bodies below spell out the static initialization.
extern "C" signed char velaStackDataAtGuard;
extern "C" u32 velaStackDataAtElement[];
extern "C" signed char velaStackDataAtConstGuard;
extern "C" u32 velaStackDataAtConstElement[];

template <>
class soArrayNull<acCmdInterpreterStackData > {
public:
    virtual void unitKey();
    virtual acCmdInterpreterStackData& at(s32 index);
    virtual const acCmdInterpreterStackData& at(s32 index) const;
    virtual s32 size() const;
    virtual void shift();
    virtual void pop();
    virtual void clear();
    virtual void unshift(const acCmdInterpreterStackData&);
    virtual void push(const acCmdInterpreterStackData&);
    virtual void insert(s32, const acCmdInterpreterStackData&);
    virtual void erase(s32);
    virtual s32 capacity() const;
    virtual bool isFull() const;
    virtual void set(s32, const acCmdInterpreterStackData&, s32);
    virtual bool isNull() const;
    soArrayNull();
    virtual ~soArrayNull();
};

soArrayListUnit<wnPikminPikmin*, s8>::soArrayListUnit() : m_isUsed(false), m_prev(-1), m_next(-1) { }
soArrayListUnit<wnPikminPikmin*, s8>::~soArrayListUnit() { }
soArrayNull<soAreaWind >::soArrayNull() { }
soArrayNull<soOtherAnim >::soArrayNull() { }
soArrayNull<soShakeTerm >::soArrayNull() { }
soArrayNull<soPartialAnim >::soArrayNull() { }
soArrayNull<efScreenHandle >::soArrayNull() { }
soArrayNull<soControllerImpl >::soArrayNull() { }
soArrayNull<soEffectContinual >::soArrayNull() { }
soArrayNull<soPhysicsIKHandle >::soArrayNull() { }
soArrayNull<soModelVirtualNode >::soArrayNull() { }
soControllerClatter::soControllerClatter() { }
soArrayNull<soControllerClatter >::soArrayNull() { }
__declspec(weak) soArrayNull<VelaInterpolation >::soArrayNull() { }
acCmdInterpreterStackData& soArrayNull<acCmdInterpreterStackData >::at(s32 index) {
    if (!velaStackDataAtGuard) {
        reinterpret_cast<acCmdInterpreterStackData*>(velaStackDataAtElement)->construct();
        velaStackDataAtGuard = 1;
    }
    return *reinterpret_cast<acCmdInterpreterStackData*>(velaStackDataAtElement);
}
const acCmdInterpreterStackData& soArrayNull<acCmdInterpreterStackData >::at(s32 index) const {
    if (!velaStackDataAtConstGuard) {
        reinterpret_cast<acCmdInterpreterStackData*>(velaStackDataAtConstElement)->construct();
        velaStackDataAtConstGuard = 1;
    }
    return *reinterpret_cast<acCmdInterpreterStackData*>(velaStackDataAtConstElement);
}
s32 soArrayNull<acCmdInterpreterStackData >::size() const {
    return 0;
}
void soArrayNull<acCmdInterpreterStackData >::shift() { }
void soArrayNull<acCmdInterpreterStackData >::pop() { }
void soArrayNull<acCmdInterpreterStackData >::clear() { }
void soArrayNull<acCmdInterpreterStackData >::unshift(const acCmdInterpreterStackData&) { }
void soArrayNull<acCmdInterpreterStackData >::push(const acCmdInterpreterStackData&) { }
void soArrayNull<acCmdInterpreterStackData >::insert(s32, const acCmdInterpreterStackData&) { }
void soArrayNull<acCmdInterpreterStackData >::erase(s32) { }
s32 soArrayNull<acCmdInterpreterStackData >::capacity() const {
    return 0;
}
bool soArrayNull<acCmdInterpreterStackData >::isFull() const {
    return true;
}
void soArrayNull<acCmdInterpreterStackData >::set(s32, const acCmdInterpreterStackData&, s32) { }
bool soArrayNull<acCmdInterpreterStackData >::isNull() const {
    return true;
}
soArrayNull<acCmdInterpreterStackData >::soArrayNull() { }
soArrayNull<acCmdInterpreterStackData >::~soArrayNull() { }
