#pragma once

#include <so/so_array.h>
#include <types.h>

template <class T> class soSet;
struct soMotionData;

class soMotionDataAccesser {
    soArrayFixed<const soMotionData>* unk0;
    s32 unk4;

public:
    soMotionDataAccesser(soArrayFixed<const soMotionData>* data);
    ~soMotionDataAccesser();
    void setData(soSet<const soMotionData>* data);
    const soMotionData& get(s32 index, bool useOffset);
    void setKindOffset(s32 kindOffset) { unk4 = kindOffset; }
    int size() const { return unk0->size(); }
};
