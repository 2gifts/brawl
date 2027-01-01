#define SO_MOTION_ANIM_OBJ_CACHE_MODULE_BASE
#include <nw4r/g3d/g3d_anmchr.h>
#include <so/motion/so_motion_anim_obj_cache_module_impl.h>
#include <so/so_array.h>

typedef soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> soMotionAnimChrCacheUnit;

// HYPOTHESIS: the name of the comparison.
template <class T>
int compareCacheUnit(const soMotionAnimObjCacheUnit<T>& unit, const soMotionAnimObjCacheUnit<T>& other);
namespace soArrayUtility {
template <class T, class Compare>
s32 binarySearchSub(const T& key, const soArrayFixed<T>& array, Compare compare, s32 first, s32 last);
}

nw4r::g3d::AnmObjChrRes* soMotionAnimObjCacheModuleImpl::getCacheAnimChr(s32 kind) const {
    if (m_units->isEmpty() == true) {
        return NULL;
    }
    // Binary search by motion kind; a negative index means that the cache does not have it.
    soArrayFixed<soMotionAnimChrCacheUnit>& units = *m_units;
    soMotionAnimChrCacheUnit key;
    key.m_animObj = NULL;
    key.m_kind = kind;
    key.m_size = 0;
    s32 index;
    if (units.isEmpty() == true) {
        index = -1;
    } else {
        index = soArrayUtility::binarySearchSub(key, units, compareCacheUnit<nw4r::g3d::AnmObjChrRes>, 0, units.size() - 1);
    }
    if (index < 0) {
        return NULL;
    }
    return m_units->at(index).m_animObj;
}

bool soMotionAnimObjCacheModuleImpl::setCacheAnimChr(s32 kind, nw4r::g3d::AnmObjChrRes* animObj, s32 cacheSize) {
    if (m_units->isFull() == true) {
        return false;
    }
    s32 index = findCacheIndex(kind);
    if (index < 0) {
        return false;
    }
    soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> unit;
    unit.m_animObj = animObj;
    unit.m_kind = kind;
    unit.m_size = cacheSize;
    m_units->insert(index, unit);
    return true;
}

bool soMotionAnimObjCacheModuleImpl::isContainAnimChr(s32 kind) {
    // Binary search by motion kind; a negative index means that the cache does not have it.
    soArrayFixed<soMotionAnimChrCacheUnit>& units = *m_units;
    soMotionAnimChrCacheUnit key;
    key.m_animObj = NULL;
    key.m_kind = kind;
    key.m_size = 0;
    s32 index;
    if (units.isEmpty() == true) {
        index = -1;
    } else {
        index = soArrayUtility::binarySearchSub(key, units, compareCacheUnit<nw4r::g3d::AnmObjChrRes>, 0, units.size() - 1);
    }
    return index >= 0;
}

s32 soMotionAnimObjCacheModuleImpl::getCacheSize() {
    s32 total = 0;
    for (s32 index = m_units->size() - 1; index >= 0; index--) {
        total += m_units->at(index).m_size;
    }
    return total;
}

void soMotionAnimObjCacheModuleImpl::destroyAnimChrAll() {
    for (s32 index = m_units->size() - 1; index >= 0; index--) {
        nw4r::g3d::AnmObjChrRes* animObj = m_units->at(index).m_animObj;
        if (animObj != NULL) {
            animObj->Destroy();
        }
    }
    m_units->clear();
}

soMotionAnimObjCacheModuleImpl::soMotionAnimObjCacheModuleImpl(
    soArray<soMotionAnimObjCacheUnit<nw4r::g3d::AnmObjChrRes> >* units) {
    m_units = units;
}

soMotionAnimObjCacheModuleImpl::~soMotionAnimObjCacheModuleImpl() {
    destroyAnimChrAll();
}

// BYTES: the search and its comparison come after the functions that use them (their copies end the unit).
namespace soArrayUtility {
// Index of the element equal to the key, or -(insertion index + 1) when the array does not have it.
template <class T, class Compare>
s32 binarySearchSub(const T& key, const soArrayFixed<T>& array, Compare compare, s32 first, s32 last) {
    s32 middle = first + (last - first) / 2;
    int order = compare(key, array.at(middle));
    if (order == 0) {
        return middle;
    }
    if (first == last) {
        return -(first + 1);
    }
    if (order > 0) {
        return binarySearchSub(key, array, compare, middle + 1, last);
    }
    return binarySearchSub(key, array, compare, first, middle);
}
}

// Orders the cached animations by motion kind.
template <class T>
int compareCacheUnit(const soMotionAnimObjCacheUnit<T>& unit, const soMotionAnimObjCacheUnit<T>& other) {
    s32 kind = unit.m_kind;
    s32 otherKind = other.m_kind;
    if (kind == otherKind) {
        return 0;
    }
    return kind > otherKind ? 1 : -1;
}
