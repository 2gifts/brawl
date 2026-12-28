#pragma force_active off
#include <types.h>

#include <mt/mt_vector.h>

class soAnimCmdControlUnit;
struct soEffectTime;
struct soCameraSubject;
// MATCH-ONLY: stand-ins with the real layout. Their first virtual is defined nowhere, so no vtable or weak member
// comes out here.
template <class T>
class soInstanceUnitFullProperty;
template <class T>
class soArrayNull;
template <class T, class I>
class soArrayListUnit;
template <>
class soArrayListUnit<soInstanceUnitFullProperty<soAnimCmdControlUnit>, s8> {
    u32 m_data[1];

public:
    ~soArrayListUnit();
};

extern const float lbl_27_rodata_F00; // the shared 0.0f of another unit

class soCollisionAttackAbsolute {
    u32 m_data0[9];
    float unk24;
    float unk28;
    float unk2c;
    u32 m_data30[2];
    u32 unk38;

public:
    soCollisionAttackAbsolute();
};

template <>
class soArrayNull<soEffectTime> {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soCameraSubject> {
public:
    soArrayNull();
    virtual void unitKey();
};

template <>
class soArrayNull<soCollisionAttackAbsolute> {
public:
    soArrayNull(s32 size, const soCollisionAttackAbsolute& element);
    virtual void unitKey();
};

soArrayListUnit<soInstanceUnitFullProperty<soAnimCmdControlUnit>, s8>::~soArrayListUnit() { }
soArrayNull<soEffectTime >::soArrayNull() { }
soArrayNull<soCameraSubject >::soArrayNull() { }
soArrayNull<soCollisionAttackAbsolute >::soArrayNull(s32, const soCollisionAttackAbsolute&) { }
soCollisionAttackAbsolute::soCollisionAttackAbsolute() {
    unk24 = lbl_27_rodata_F00;
    unk28 = lbl_27_rodata_F00;
    unk2c = lbl_27_rodata_F00;
    unk38 &= ~0x1f;
}
