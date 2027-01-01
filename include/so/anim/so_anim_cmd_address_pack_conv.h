#pragma once
// soAnimCmdAddressPackConv, the element of soAnimCmdAddressPackArraySeparate (so_anim_cmd_module_impl.h includes it in place;
// the Enemy unit includes it first so that soArrayFixed<soAnimCmdAddressPackConv> is instantiated early).

#include <types.h>

struct acAnimCmdConv;

// The unit of soAnimCmdAddressPackArraySeparate: a triple of acAnimCmdConv*s
struct soAnimCmdAddressPackConv {
    const acAnimCmdConv* addr1;
    const acAnimCmdConv* addr2;
    const acAnimCmdConv* addr3;
#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
    soAnimCmdAddressPackConv() : addr1(nullptr), addr2(nullptr), addr3(nullptr) { }
    soAnimCmdAddressPackConv(const acAnimCmdConv* a1, const acAnimCmdConv* a2, const acAnimCmdConv* a3) :
        addr1(a1), addr2(a2), addr3(a3) { }
#endif
};
