#pragma force_active off
#include <types.h>

class soEventManager;
class soArrayVectorCalcInterface;
class soArrayVectorCalculator {
public:
    static void shift(soArrayVectorCalcInterface& vector, bool isEmpty, s32 capacity, s32 index);
};

// MATCH-ONLY: stand-ins with the real layout. Their first virtual is defined nowhere, so no vtable or weak member
// comes out here.
template <class T>
class soInstanceUnit;
template <class T>
class soArrayVectorAbstract;
template <>
class soInstanceUnit<soEventManager*>;
template <>
class soArrayVectorAbstract<soInstanceUnit<soEventManager*> > {
public:
    virtual void entry0();
    virtual void entry1();
    virtual void entry2();
    virtual s32 size() const;
    virtual bool isEmpty() const;
    virtual void entry5();
    virtual void entry6();
    virtual void entry7();
    virtual void entry8();
    virtual void entry9();
    virtual void entry10();
    virtual void entry11();
    virtual void entry12();
    virtual s32 capacity() const;
    virtual void entry14();
    virtual void entry15();
    virtual void entry16();
    virtual void entry17();
    virtual void entry18();
    virtual void entry19();
    virtual void entry20();
    virtual void entry21();
    virtual void entry22();
    virtual void entry23();
    virtual void entry24();
    virtual void entry25();
    virtual void entry26();
    virtual s32 getTopIndex() const;
    virtual s32 getLastIndex() const;
    virtual void setSize(s32 size);
    void shift();

private:
    u32 m_calc; // the calculator interface part
};

void soArrayVectorAbstract<soInstanceUnit<soEventManager*> >::shift() {
    soArrayVectorCalculator::shift(reinterpret_cast<soArrayVectorCalcInterface&>(m_calc), this->isEmpty(),
        this->capacity(), this->getTopIndex());
    this->setSize(this->size() - 1);
}
