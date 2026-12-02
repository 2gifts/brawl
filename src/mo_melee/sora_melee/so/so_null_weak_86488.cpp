#pragma force_active off
#define SO_TARGET_SEARCH_RAY_CHECK_CACHE_REAL
#include <so/so_array.h>
#include <so/templates/so_array_value_soTargetSearchRayCheckCache.h>
#include <so/templates/so_array_value_soAreaWind.h>

typedef soTargetSearchRayCheckCache ElmR;
typedef soArrayNull<ElmR> ArrR;

template ElmR& ArrR::at(s32);
template const ElmR& ArrR::at(s32) const;
template s32 ArrR::size() const;
template void ArrR::shift();
template void ArrR::pop();
template void ArrR::clear();
template void ArrR::unshift(const ElmR&);
template void ArrR::push(const ElmR&);
template void ArrR::insert(s32, const ElmR&);
template void ArrR::erase(s32);
template s32 ArrR::capacity() const;
template bool ArrR::isFull() const;
template void ArrR::set(s32, const ElmR&, s32);
template bool ArrR::isNull() const;

typedef soAreaWind ElmW;
typedef soArrayNull<ElmW> ArrW;

template ElmW& ArrW::at(s32);
template const ElmW& ArrW::at(s32) const;
