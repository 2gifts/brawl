#pragma force_active off
#define SO_MOTION_MODULE_IMPL_UNIT
#define FT_MODULE_BUILDER
#define WN_ARTICLE_ANIMCMD_INT
#include <nw4r/g3d/g3d_resfile.h>
#include <so/so_module_accesser.h>
#include <so/resource/so_resource_module_impl.h>
#include <so/motion/so_motion_module_impl.h>

// The copies of the motion module weak thunks and the resource-id members of the motion module with several resources.

namespace {

class soResourceModuleIntIdxView {
    u32 pad[2];
public:
    virtual ~soResourceModuleIntIdxView();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void* getAnmFile(int fileIndex, u32 anmResId, u32 p3); // 0x2c
};

} // namespace

// The motion module of Kirby, which swaps the animation resources of the copy abilities. The builder header
// (ft/kirby/ft_kirby.h) holds an opaque stand-in of it and cannot be combined with the full motion module header.
class soMotionModuleImplMultiRes : public soMotionModuleImpl {
    s32 m_resKind;
    u32 m_resId;
public:
    soMotionModuleImplMultiRes(soModuleAccesser* acc, soArrayFixed<const soMotionData>* motionData, soTransitionModule* transition, soArray<soPartialAnim>* partialAnims, soArray<soOtherAnim>* otherAnims, soArray<soTransitionTermPack>* termPacks, soArray<u32>* u32s, s16 unitId, bool b, soMotionAnimObjCacheModule* animObjCache);
    virtual ~soMotionModuleImplMultiRes();
    virtual void* getResFileData(int fileIndex, int kind);
    virtual void setResourceId(int resId, int kind);
    virtual void clearResourceId();
};

soMotionModuleImplMultiRes::soMotionModuleImplMultiRes(soModuleAccesser* acc, soArrayFixed<const soMotionData>* motionData, soTransitionModule* transition, soArray<soPartialAnim>* partialAnims, soArray<soOtherAnim>* otherAnims, soArray<soTransitionTermPack>* termPacks, soArray<u32>* u32s, s16 unitId, bool b, soMotionAnimObjCacheModule* animObjCache) :
    soMotionModuleImpl(acc, motionData, transition, partialAnims, otherAnims, termPacks, u32s, unitId, b, animObjCache),
    m_resKind(0), m_resId(0xFFFF) { }

soMotionModuleImplMultiRes::~soMotionModuleImplMultiRes() { }

void* soMotionModuleImplMultiRes::getResFileData(int fileIndex, int kind) {
    if (m_resId != 0xFFFF && kind >= m_resKind) {
        return reinterpret_cast<soResourceModuleIntIdxView*>(&m_moduleAccesser->getResourceModule())->getAnmFile(fileIndex, m_resId, 1);
    }
    return soMotionModuleImpl::getResFileData(fileIndex);
}

void soMotionModuleImplMultiRes::setResourceId(int resId, int kind) {
    m_resId = resId;
    m_resKind = kind;
    if (static_cast<u8>(_spacer5[0]) == 1) {
        nw4r::g3d::ResFile file(static_cast<soMotionModuleImpl*>(this)->getResFileData(0));
        bindResFile(&file);
    }
}

void soMotionModuleImplMultiRes::clearResourceId() {
    m_resKind = 0;
    m_resId = 0xFFFF;
}
