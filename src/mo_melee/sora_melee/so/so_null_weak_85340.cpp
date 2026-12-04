#pragma force_active off
#define SO_ARRAY_ELEMENT_CTOR
#include <so/so_array.h>
#include <so/posture/so_posture_module_impl.h>
#include <so/templates/so_array_value_soOtherAnim.h>

typedef soInterpolation<Vec3f> ElmI;
typedef soArrayNull<ElmI> ArrI;

template ElmI& ArrI::at(s32);
template const ElmI& ArrI::at(s32) const;
template s32 ArrI::size() const;
template void ArrI::shift();
template void ArrI::pop();
template void ArrI::clear();
template void ArrI::unshift(const ElmI&);
template void ArrI::push(const ElmI&);
template void ArrI::insert(s32, const ElmI&);
template void ArrI::erase(s32);
template s32 ArrI::capacity() const;
template bool ArrI::isFull() const;
template void ArrI::set(s32, const ElmI&, s32);
template bool ArrI::isNull() const;

typedef soOtherAnim ElmO;
typedef soArrayNull<ElmO> ArrO;

template ElmO& ArrO::at(s32);
template const ElmO& ArrO::at(s32) const;
