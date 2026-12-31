#pragma once
// soAnimCmdControlUnit (so_anim_cmd_module_impl.h includes it in place; the Enemy unit includes it first so that its
// instance managers are instantiated early).

#include <StaticAssert.h>
#include <types.h>
#include <so/anim/so_anim_cmd_address_pack_conv.h>

class soAnimCmdInterpreter;
class soAnimCmdAddressPackArraySeparate;

class soAnimCmdControlUnit {
public:
    soAnimCmdInterpreter* m_animCmdInterpreter; // 0x0
    soAnimCmdAddressPackArraySeparate* m_animCmdAddressPackArraySeparate; // 0x4
    // The id/attribute fields that used to be listed here belong to soInstanceUnitFullProperty<soAnimCmdControlUnit> (0x10 bytes).
#ifdef IT_ANIM_CMD_CONTROL_UNIT_CTOR_OOL
    // BYTES: item.cpp emits the two-pointer constructor out of line.
    soAnimCmdControlUnit(soAnimCmdInterpreter* interpreter, soAnimCmdAddressPackArraySeparate* pack);
#endif
#ifdef SO_ANIM_CMD_MODULE_IMPL_UNIT
    soAnimCmdAddressPackConv getAddressPack(s32 index) const __attribute__((never_inline));
#endif
};
static_assert(sizeof(soAnimCmdControlUnit) == 0x8, "Class is the wrong size!");
