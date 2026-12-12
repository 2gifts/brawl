#pragma once

#include <havok/hkBase.h>

// Two-angular Jacobian: 0x20 bytes per element, angular rhs float at 0x1C.
struct hk2AngJacobian {
    hk2AngJacobian* next(int n) const;
    float getAngularRhs() const;
    void setAngularRhs(float f);
};

// Opt-in inline form of next() for the units whose image inlines it (hk1dBilateralConstraintBuildJacobian.o); the
// out-of-line copy stays in hkSolver.cpp.
#ifdef HK_JACOBIAN_BUILDER_INLINE
inline hk2AngJacobian* hk2AngJacobian::next(int n) const {
    return (hk2AngJacobian*)((u8*)this + n * 0x20);
}
#endif
