#pragma force_active off
#define SO_NULL_ELEMENT_DTOR_INLINE
#include <so/so_array.h>
#include <so/templates/so_array_value_soControllerClatter.h>
#include <so/controller/so_controller_impl.h>

typedef soControllerClatter ElmC;
typedef soArrayNull<ElmC> ArrC;

template ElmC& ArrC::at(s32);
template const ElmC& ArrC::at(s32) const;
template s32 ArrC::size() const;
template void ArrC::shift();
template void ArrC::pop();
template void ArrC::clear();
template void ArrC::unshift(const ElmC&);
template void ArrC::push(const ElmC&);
template void ArrC::insert(s32, const ElmC&);
template void ArrC::erase(s32);
template s32 ArrC::capacity() const;
template bool ArrC::isFull() const;
template void ArrC::set(s32, const ElmC&, s32);
template bool ArrC::isNull() const;

typedef soControllerImpl ElmI;
typedef soArrayNull<ElmI> ArrI;

template ElmI& ArrI::at(s32);
template const ElmI& ArrI::at(s32) const;
