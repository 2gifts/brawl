#pragma once

#include <so/so_array.h>

// MATCH-ONLY: sora_melee keeps some vector constructors in units of their own. Such a unit declares the capacity as
// an explicit specialization over two stand-in bases whose virtual members are defined nowhere in the unit: every
// vtable is then external, so the unit emits the constructor alone, without vtables, thunks or weak members.
struct soArrayVectorCtorUnitBase {
    virtual ~soArrayVectorCtorUnitBase();
    // The primary vtable of a vector has sixteen entries ahead of its calculator interface part.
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
};

struct soArrayVectorCtorUnitCalc {
    virtual ~soArrayVectorCtorUnitCalc();
};

#define SO_ARRAY_VECTOR_CTOR_UNIT(T, C)                                                              \
    template <>                                                                                      \
    class soArrayVector<T, C> : public soArrayVectorCtorUnitBase, public soArrayVectorCtorUnitCalc { \
        s32 m_topIndex : sizeof(bit_width<C>) + 1;                                                   \
        s32 m_lastIndex : sizeof(bit_width<C>) + 1;                                                  \
        s32 m_size : sizeof(bit_width<C>) + 1;                                                       \
        u32 m_isFull : 1;                                                                            \
        T m_elements[C];                                                                             \
                                                                                                     \
    public:                                                                                          \
        soArrayVector(s32 size);                                                                     \
        soArrayVector(s32 size, s32);                                                                \
        soArrayVector(s32 size, const T& element, s32);                                              \
        virtual ~soArrayVector();                                                                    \
    }

// The calculator part of a stand-in vector, as the shared calculator expects it.
#define SO_ARRAY_VECTOR_CTOR_UNIT_CALC(self) \
    reinterpret_cast<soArrayVectorCalcInterface&>(static_cast<soArrayVectorCtorUnitCalc&>(self))
