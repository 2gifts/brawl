#pragma once
// soAnimCmdAddressPackArraySeparate (so_anim_cmd_module_impl.h includes it in place; the enemy weapon unit includes it early,
// right after soArrayFixed<soAnimCmdAddressPackConv>, where its type info belongs in that unit's .data).

#include <StaticAssert.h>
#include <so/so_array.h>
#include <so/anim/so_anim_cmd_address_pack_conv.h>

// This class zips together three fixed-size arrays of acAnimCmdConv pointers,
// presenting the resulting aggregate as a fixed-size array of
// soAnimCmdAddressPackConv.
// The constituent arrays do not need to be identical in size; nullptrs are
// filled in to pad out any shorter arrays.
#ifdef SO_NULL_UNIT // BYTES: so_null.cpp emits no copy of its members
class soAnimCmdAddressPackArraySeparate;
#else
#ifdef SO_ANIM_CMD_ADDRESS_PACK_ARRAYS_FIRST
// BYTES, data order (opt-in): both fixed array interfaces are complete before the class, so the type information
// of soArrayFixed<const acAnimCmdConv*> follows this class instead of preceding it.
static_assert(sizeof(soArrayFixed<soAnimCmdAddressPackConv>) == 0x4, "Class is wrong size!");
static_assert(sizeof(soArrayFixed<const acAnimCmdConv*>) == 0x4, "Class is wrong size!");
#endif
class soAnimCmdAddressPackArraySeparate : public soArrayFixed<soAnimCmdAddressPackConv>  {
    soAnimCmdAddressPackConv m_pack;
    soArrayFixed<const acAnimCmdConv*>* m_addrArr1;
    soArrayFixed<const acAnimCmdConv*>* m_addrArr2;
    soArrayFixed<const acAnimCmdConv*>* m_addrArr3;
public:
    soAnimCmdAddressPackConv atSub(s32 index) const {
        if (index < 0) {
#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
            return soAnimCmdAddressPackConv();
#else
            soAnimCmdAddressPackConv pack = { nullptr, nullptr, nullptr };
            return pack;
#endif
        }

        const acAnimCmdConv* addr1 = nullptr;
        if (index < m_addrArr3->size())
            addr1 = m_addrArr3->at(index);

        const acAnimCmdConv* addr2 = nullptr;
        if (index < m_addrArr1->size())
            addr2 = m_addrArr1->at(index);

        const acAnimCmdConv* addr3 = nullptr;
        if (index < m_addrArr2->size())
            addr3 = m_addrArr2->at(index);

#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
        return soAnimCmdAddressPackConv(addr1, addr2, addr3);
#else
        soAnimCmdAddressPackConv pack = { addr1, addr2, addr3 };
        return pack;
#endif
    }

    virtual soAnimCmdAddressPackConv& at(s32 index) {
        m_pack = atSub(index);
        return m_pack;
    }

    // UBFIX this function has a bug; don't use the reference it
    // returns! TODO flag callers of this function, if any
    virtual const soAnimCmdAddressPackConv& at(s32 index) const {
        return atSub(index);
    }

    virtual s32 size() const {
        s32 max = m_addrArr3->size();
        if (max < m_addrArr1->size())
            max = m_addrArr1->size();
        if (max < m_addrArr2->size())
            max = m_addrArr2->size();
        return max;
    }

    virtual bool isNull() const { return false; }

#ifdef IT_ANIM_PACK_CTOR_OOL
    soAnimCmdAddressPackArraySeparate(soArrayFixed<const acAnimCmdConv*>* addrs1,
                                      soArrayFixed<const acAnimCmdConv*>* addrs2,
                                      soArrayFixed<const acAnimCmdConv*>* addrs3);
#else
    soAnimCmdAddressPackArraySeparate(soArrayFixed<const acAnimCmdConv*>* addrs1,
                                      soArrayFixed<const acAnimCmdConv*>* addrs2,
                                      soArrayFixed<const acAnimCmdConv*>* addrs3) :
        m_addrArr1(addrs1), m_addrArr2(addrs2), m_addrArr3(addrs3) { }
#endif

#ifdef SO_ANIM_CMD_ADDRESS_PACK_DTOR_CALLED
    // BYTES: the enemy weapon unit calls its weak copy of the destructor for a local pack (never_inline keeps the call).
    virtual ~soAnimCmdAddressPackArraySeparate() __attribute__((never_inline)) { }
#else
    virtual ~soAnimCmdAddressPackArraySeparate() { }
#endif
};
static_assert(sizeof(soAnimCmdAddressPackArraySeparate) == 0x1C, "Class is the wrong size!");
#endif
