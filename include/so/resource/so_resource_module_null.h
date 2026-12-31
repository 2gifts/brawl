#pragma once
// soResourceModuleNull, split out of so/resource/so_resource_module_impl.h (which includes it at its end). BYTES: a unit
// that defines SO_RESOURCE_NULL_LATE includes this after its own classes: the original Enemy unit defines the null
// accesser after Enemy, so soResourceIdAccesser's inline virtuals open its weak tail (as Kirby's unit, see
// so/resource/so_resource_id_accesser_null.h).

#include <so/resource/so_resource_module_impl.h>
#include <so/resource/so_resource_id_accesser_null.h>

class soResourceModuleNull : public soResourceModule {
public:
    soResourceModuleNull(bool isNull) : soResourceModule(true) { }
    virtual ~soResourceModuleNull() { }
    virtual soResourceIdAccesser* getResourceIdAccesser() {
        return &g_soResourceIdAccesserNull;
    }
    virtual u32 getGroupNo(int unk1) { return 0; }
    virtual void setGroupNo(u8 unk1, u16 index) { }

#ifdef SO_MODEL_LOUPE_NO_UNSIGNED
    virtual nw4r::g3d::ResFile getTexFile(u32 fileIndex, u32 texResId) {
#else
    virtual nw4r::g3d::ResFile getTexFile(u16 fileIndex, u32 texResId) {
#endif
        return nw4r::g3d::ResFile();
    }

#ifdef SO_MODEL_LOUPE_NO_UNSIGNED
    virtual nw4r::g3d::ResFile getMdlFile(u32 fileIndex, u32 mdlResId) {
#else
    virtual nw4r::g3d::ResFile getMdlFile(u16 fileIndex, u32 mdlResId) {
#endif
        return nw4r::g3d::ResFile();
    }

#ifdef SO_RESOURCE_MOTION_MODULE_ARGS
    virtual void* getAnmFile(int fileIndex, u32 anmResId, u32 p3) {
        return NULL;
    }
#else
    virtual nw4r::g3d::ResFile getAnmFile(u16 fileIndex, u32 anmResId, u32 p3) {
        return nw4r::g3d::ResFile();
    }
#endif

    virtual void* getBinFile(u32 binResId, u16 fileIndex, s32 archiveId) {
        return nullptr;
    }

    virtual void* getFile(u32 resId, ARCNodeType nodeType, u16 fileIndex) {
        return nullptr;
    }
};
static_assert(sizeof(soResourceModuleNull) == 0xC, "Class is the wrong size!");

extern soResourceModuleNull g_soResourceModuleNull;
