// The deleting destructor of the multi ray convex agent's linear cast wrapper (main.dol 0x802BAB24).
#include <havok/hkArray.h>

class hkMultiRayConvexAgent;

// MATCH-ONLY: stand-ins with the member and base levels of the real agent.
struct VelaRayAgent : hkReferencedObject {
    static void operator delete(void* p) {
        hkMemory::getInstance().deallocateChunk(p, ((hkReferencedObject*)p)->m_memSizeAndFlags, 0x1D);
    }
    void* m_contactMgr;
    struct Points : hkArray<u16> {
        ~Points() { }
    } m_contactPoints;
};
struct VelaSymmetricAgent : VelaRayAgent { };

template <class T>
class hkSymmetricAgentLinearCast;
template <>
class hkSymmetricAgentLinearCast<hkMultiRayConvexAgent> : public VelaSymmetricAgent {
public:
    virtual void unitKey();
    virtual ~hkSymmetricAgentLinearCast();
};

hkSymmetricAgentLinearCast<hkMultiRayConvexAgent>::~hkSymmetricAgentLinearCast() { }
