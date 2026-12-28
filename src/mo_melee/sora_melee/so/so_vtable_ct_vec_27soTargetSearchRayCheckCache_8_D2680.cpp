#pragma force_active off
#include <so/so_array_vector_ctor_unit.h>
#include <mt/mt_vector.h>

extern const float lbl_27_rodata_F04; // the shared 0.0f of another unit

class soTargetSearchRayCheckCache {
public:
    Vec3f m_pos0;
    Vec3f m_pos1;
    Vec3f m_pos2;
    Vec3f m_pos3;
    u8 unk30;
    u8 unk31;

    void clear() {
        unk30 = 0;
        m_pos0 = Vec3f(lbl_27_rodata_F04, lbl_27_rodata_F04, lbl_27_rodata_F04);
        m_pos1 = Vec3f(lbl_27_rodata_F04, lbl_27_rodata_F04, lbl_27_rodata_F04);
        m_pos2 = Vec3f(lbl_27_rodata_F04, lbl_27_rodata_F04, lbl_27_rodata_F04);
        m_pos3 = Vec3f(lbl_27_rodata_F04, lbl_27_rodata_F04, lbl_27_rodata_F04);
        unk31 = 0;
    }
    soTargetSearchRayCheckCache();
    ~soTargetSearchRayCheckCache();
};

soTargetSearchRayCheckCache::soTargetSearchRayCheckCache() {
    clear();
}

typedef soTargetSearchRayCheckCache VelaElm;
SO_ARRAY_VECTOR_CTOR_DTOR_UNIT(VelaElm, 8);

soArrayVector<VelaElm, 8>::soArrayVector(s32 size, s32) : m_topIndex(0), m_lastIndex(0), m_size(size), m_isFull(false) {
    soArrayVectorCalculator::postInitialize(SO_ARRAY_VECTOR_DTOR_UNIT_CALC(*this), size, 8);
}

soArrayVector<VelaElm, 8>::~soArrayVector() { }
