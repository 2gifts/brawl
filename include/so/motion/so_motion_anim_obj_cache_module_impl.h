#pragma once

#include <ft/builder/ft_dol_types.h>
#include <so/so_array.h>
#include <types.h>

namespace nw4r {
namespace g3d {
class AnmObjChrRes;
}
}

#ifdef SO_MOTION_ANIM_OBJ_CACHE_MODULE_BASE // Opt-in: the interface of the module (from the RTTI) and the virtual functions.
#include <so/so_null.h>
class soMotionAnimObjCacheModule : public soNullableInterface {
public:
    virtual nw4r::g3d::AnmObjChrRes* getCacheAnimChr(s32 kind) const = 0;
    virtual bool setCacheAnimChr(s32 kind, nw4r::g3d::AnmObjChrRes* animObj, s32 cacheSize) = 0;
    virtual bool isContainAnimChr(s32 kind) = 0;
    virtual void destroyAnimChrAll() = 0;
    virtual s32 getCacheSize() = 0;
};

class soMotionAnimObjCacheModuleImpl : public soMotionAnimObjCacheModule {
public:
    virtual bool isNull() const { return false; }
    virtual nw4r::g3d::AnmObjChrRes* getCacheAnimChr(s32 kind) const;
    virtual bool setCacheAnimChr(s32 kind, nw4r::g3d::AnmObjChrRes* animObj, s32 cacheSize);
    virtual bool isContainAnimChr(s32 kind);
    virtual void destroyAnimChrAll();
    virtual s32 getCacheSize();
    soMotionAnimObjCacheModuleImpl(soArray<soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> >* units);
    ~soMotionAnimObjCacheModuleImpl();
#else
class soMotionAnimObjCacheModuleImpl {
public:
    virtual ~soMotionAnimObjCacheModuleImpl();
    soMotionAnimObjCacheModuleImpl(soArray<soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> >* units);
    bool setCacheAnimChr(s32 kind, nw4r::g3d::AnmObjChrRes* animObj, s32 cacheSize);
    s32 getCacheSize();
    void destroyAnimChrAll();
    nw4r::g3d::AnmObjChrRes* getCacheAnimChr(s32 kind) const;
    bool isContainAnimChr(s32 kind);
#endif

private:
    // HYPOTHESIS: inlined insertion-point search (no out-of-line symbol).
    s32 findCacheIndex(s32 kind) {
        if (kind < 0) {
            return -1;
        }
        s32 count = m_units->size();
        s32 index;
        for (index = 0; index < count; index++) {
            s32 storedKind = m_units->at(index).m_kind;
            if (storedKind > kind) {
                return index;
            }
        }
        return count;
    }
    soArray<soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> >* m_units;
};
static_assert(sizeof(soMotionAnimObjCacheModuleImpl) == 8, "Class is wrong size!");
