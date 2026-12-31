#ifdef SO_RESOURCE_FWD // ft/builder/ft_class_order.h: the class definitions come later in the fighter units
class soResourceModule;
class soResourceModuleImpl;
#else
// Local BrawlHeaders shadow: binary files are raw data, not graphics resource handles.
#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#ifdef SO_RESOURCE_ID_ACCESSER_LATE // opt-in (wn_em_simple): the unit defines the id accessers after the module classes
class soResourceIdAccesser;
#else
#include <so/resource/so_resource_id_accesser.h>
#endif
#if !defined(SO_RESOURCE_NULL_LATE) && !defined(SO_RESOURCE_ID_ACCESSER_LATE)
#include <so/resource/so_resource_id_accesser_null.h>
#endif
#include <gf/gf_archive.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <types.h>

class soResourceModule : private soNull, public soNullable {
public:
    soResourceModule(bool isNull) : soNullable(isNull) { }
    virtual ~soResourceModule() { }
    virtual soResourceIdAccesser* getResourceIdAccesser() = 0;
    virtual u32 getGroupNo(int unk1) = 0;
    virtual void setGroupNo(u8 unk1, u16 index) = 0;
#ifdef SO_MODEL_LOUPE_NO_UNSIGNED
    // Opt-in (so_model_module_impl.cpp): the model module passes the file index as a 32-bit value.
    virtual nw4r::g3d::ResFile getTexFile(u32 fileIndex, u32 texResId) = 0;
    virtual nw4r::g3d::ResFile getMdlFile(u32 fileIndex, u32 mdlResId) = 0;
#else
    virtual nw4r::g3d::ResFile getTexFile(u16 fileIndex, u32 texResId) = 0;
    virtual nw4r::g3d::ResFile getMdlFile(u16 fileIndex, u32 mdlResId) = 0;
#endif
#ifdef SO_RESOURCE_MOTION_MODULE_ARGS
    // BYTES: the motion module passes the file index without a mask and takes the file as a plain pointer.
    virtual void* getAnmFile(int fileIndex, u32 anmResId, u32 p3) = 0;
#else
    virtual nw4r::g3d::ResFile getAnmFile(u16 fileIndex, u32 anmResId, u32 p3) = 0;
#endif
    virtual void* getBinFile(u32 binResId, u16 fileIndex, s32 archiveId) = 0;
    virtual void* getFile(u32 resId, ARCNodeType nodeType, u16 fileIndex) = 0;
};
static_assert(sizeof(soResourceModule) == 0xC, "Class is the wrong size!");

class soResourceModuleImpl : public soResourceModule {
    // 0xC
    int m_managerID;
    // 0x10
    soResourceIdAccesser* m_resourceIdAccesser;
    // 0x14
    char m_archiveType1;
    // 0x15
    char m_archiveType2;
    // 0x16
    char m_archiveType3;
    // 0x17
    char m_archiveType4;
public:
    soResourceModuleImpl(u32 mId, soResourceIdAccesser* rsrcIdAcc, u8 arcGrp);

    virtual ~soResourceModuleImpl();
    virtual soResourceIdAccesser* getResourceIdAccesser() { return m_resourceIdAccesser; }
    virtual u32 getGroupNo(int unk1) {
        // TODO: UBFIX just a char array?
        u8* ptr = (u8*)((int)this + unk1);
        return ptr[0x14];
    }
    virtual void setGroupNo(u8 unk1, u16 index);
#ifdef SO_MODEL_LOUPE_NO_UNSIGNED
    virtual nw4r::g3d::ResFile getTexFile(u32 fileIndex, u32 texResId);
    virtual nw4r::g3d::ResFile getMdlFile(u32 fileIndex, u32 mdlResId);
#else
    virtual nw4r::g3d::ResFile getTexFile(u16 fileIndex, u32 texResId);
    virtual nw4r::g3d::ResFile getMdlFile(u16 fileIndex, u32 mdlResId);
#endif
#ifdef SO_RESOURCE_MOTION_MODULE_ARGS
    virtual void* getAnmFile(int fileIndex, u32 anmResId, u32 p3);
#else
    virtual nw4r::g3d::ResFile getAnmFile(u16 fileIndex, u32 anmResId, u32 p3);
#endif
    virtual void* getBinFile(u32 binResId, u16 fileIndex, s32 archiveId);
    virtual void* getFile(u32 resId, ARCNodeType nodeType, u16 fileIndex);
};
static_assert(sizeof(soResourceModuleImpl) == 0x18, "Class is the wrong size!");

// SO_RESOURCE_NULL_LATE (opt-in, the Enemy unit): the null accessers are defined after the unit's own classes; the unit
// includes so/resource/so_resource_module_null.h itself (see there).
#if !defined(SO_RESOURCE_NULL_LATE) && !defined(SO_RESOURCE_ID_ACCESSER_LATE)
#include <so/resource/so_resource_module_null.h>
#endif
#endif
