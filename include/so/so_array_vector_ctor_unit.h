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

#define SO_ARRAY_VECTOR_CTOR_UNIT_OF(T, C, BASE, CALC)                                                              \
    template <>                                                                                      \
    class soArrayVector<T, C> : public BASE, public CALC { \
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
        /* Declared first and defined nowhere, so the vtable stays external even when the destructor is here. */ \
        virtual void unitKey();                                                                      \
        virtual ~soArrayVector();                                                                    \
    }

#define SO_ARRAY_VECTOR_CTOR_UNIT(T, C) \
    SO_ARRAY_VECTOR_CTOR_UNIT_OF(T, C, soArrayVectorCtorUnitBase, soArrayVectorCtorUnitCalc)

// A unit that also holds the destructor uses bases without a destructor of their own, as the real ones have nothing
// to destroy: the destructor then only destroys the elements, and no thunk is made for the calculator part.
struct soArrayVectorDtorUnitBase {
    virtual void entry0(); virtual void entry1(); virtual void entry2(); virtual void entry3();
    virtual void entry4(); virtual void entry5(); virtual void entry6(); virtual void entry7();
    virtual void entry8(); virtual void entry9(); virtual void entry10(); virtual void entry11();
    virtual void entry12(); virtual void entry13(); virtual void entry14(); virtual void entry15();
};
struct soArrayVectorDtorUnitCalc {
    virtual void entry0();
};
#define SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(T, C) \
    SO_ARRAY_VECTOR_CTOR_UNIT_OF(T, C, soArrayVectorDtorUnitBase, soArrayVectorDtorUnitCalc)

// The calculator part of a stand-in vector, as the shared calculator expects it.
#define SO_ARRAY_VECTOR_CTOR_UNIT_CALC(self) \
    reinterpret_cast<soArrayVectorCalcInterface&>(static_cast<soArrayVectorCtorUnitCalc&>(self))
#define SO_ARRAY_VECTOR_DTOR_UNIT_CALC(self) \
    reinterpret_cast<soArrayVectorCalcInterface&>(static_cast<soArrayVectorDtorUnitCalc&>(self))

// A unit that holds the constructor filling the vector with copies of one element calls a few virtual members, so
// its stand-in names them at the entries the real vector has them: isEmpty, push, capacity and isFull in the primary
// part, the two index getters after the calculator part.
#define SO_ARRAY_VECTOR_ELEM_CTOR_UNIT(T, C)                                                                     \
    struct soArrayVectorElemUnitBase {                                                                          \
        virtual void entry0(); virtual void entry1(); virtual void entry2(); virtual void entry3();           \
        virtual bool isEmpty() const;                                                                           \
        virtual void entry5(); virtual void entry6(); virtual void entry7(); virtual void entry8();           \
        virtual void entry9();                                                                                  \
        virtual void push(const T& element);                                                                    \
        virtual void entry11(); virtual void entry12();                                                        \
        virtual s32 capacity() const;                                                                           \
        virtual bool isFull() const;                                                                            \
        virtual void entry15();                                                                                 \
    };                                                                                                          \
    struct soArrayVectorElemUnitCalc {                                                                          \
        virtual void entry0(); virtual void entry1(); virtual void entry2(); virtual void entry3();           \
        virtual void entry4(); virtual void entry5(); virtual void entry6(); virtual void entry7();           \
    };                                                                                                          \
    template <> class soArrayVector<T, C> : public soArrayVectorElemUnitBase, public soArrayVectorElemUnitCalc { \
        s32 m_topIndex : sizeof(bit_width<C>) + 1;                                                              \
        s32 m_lastIndex : sizeof(bit_width<C>) + 1;                                                             \
        s32 m_size : sizeof(bit_width<C>) + 1;                                                                  \
        u32 m_isFull : 1;                                                                                       \
        T m_elements[C];                                                                                        \
                                                                                                                \
    public:                                                                                                     \
        soArrayVector(s32 size);                                                                                \
        soArrayVector(s32 size, s32);                                                                           \
        soArrayVector(s32 size, const T& element, s32);                                                         \
        virtual void unitKey();                                                                                 \
        virtual s32 getTopIndex() const;                                                                        \
        virtual s32 getLastIndex() const;                                                                       \
        virtual ~soArrayVector();                                                                               \
    }
#define SO_ARRAY_VECTOR_ELEM_UNIT_CALC(self) \
    reinterpret_cast<soArrayVectorCalcInterface&>(static_cast<soArrayVectorElemUnitCalc&>(self))
