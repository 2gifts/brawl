// The convex-first factory installs the symmetric agent vtable, which owns this destructor.
#define HK_MULTI_RAY_CONVEX_AGENT_DEFER_DTOR
#include <havok/hkMultiRayConvexAgent.h>

template <>
hkSymmetricAgent<hkMultiRayConvexAgent>::~hkSymmetricAgent() {}
