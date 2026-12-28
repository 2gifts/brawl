#pragma once

#include <StaticAssert.h>
#include <so/resource/so_resource_id_accesser.h>
#include <types.h>

// The accesser of a resource module that has none (soResourceModuleImpl::getResourceIdAccesser).
// BYTES: defined with the resource module, not with soResourceIdAccesser: Kirby's unit emits the base's weak functions there.
class soResourceIdAccesserNull : public soResourceIdAccesser {
public:
    soResourceIdAccesserNull() : soResourceIdAccesser(true) { }
    virtual ~soResourceIdAccesserNull() { }
    virtual u32 getTexResId() { return 0xFFFF; }
    virtual u32 getMdlResId() const { return 0xFFFF; }
    virtual u32 getAnmResId() const { return 0xFFFF; }
    virtual u32 getBinResId() const { return 0xFFFF; }
    virtual u32 getEtcResId() const { return 0xFFFF; }
    virtual u32 getArchiveId() const { return 0xFFFFFFFF; }
    virtual u32 getMdlArchiveId() { return 0xFFFFFFFF; }
    virtual u32 getTexArchiveId() { return 0xFFFFFFFF; }
    virtual u32 getAnmArchiveId() const { return 0xFFFFFFFF; }
    virtual u32 getEtcArchiveId() const { return 0xFFFFFFFF; }
    virtual u32 getBinArchiveId() { return 0xFFFFFFFF; }
};
static_assert(sizeof(soResourceIdAccesserNull) == 0x8, "Class is the wrong size!");

extern soResourceIdAccesserNull g_soResourceIdAccesserNull;
