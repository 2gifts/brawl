#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <types.h>
#include <so/motion/so_motion_change_param.h>

namespace nw4r {
namespace g3d {
struct ResFileData;
} // namespace g3d
} // namespace nw4r
class soModuleAccesser;

// HYPOTHESIS: in the motion module unit these getters are const members: the native code hoists their loads from
// the object above the prologue register saves, which MWCC only does for a const this. The vtable layout is unchanged;
// other units keep the non-const declarations (soMotionModuleNull defines them non-const).
#ifdef SO_MOTION_MODULE_IMPL_UNIT
#define SO_MOTION_GETTER_CONST const
#else
#define SO_MOTION_GETTER_CONST
#endif

// The original vtable has no functions in these slots.
#ifdef SO_MOTION_MODULE_IMPL_UNIT
#define SO_MOTION_MODULE_PURE = 0
#else
#define SO_MOTION_MODULE_PURE // TODO: make this the only form
#endif

class soMotionModule {
public:
    // TODO: verify params
#ifdef SO_MOTION_MODULE_IMPL_UNIT
    virtual ~soMotionModule() { }
#else
    virtual ~soMotionModule();
#endif
    virtual void activate() SO_MOTION_MODULE_PURE;
    virtual void deactivate() SO_MOTION_MODULE_PURE;
    virtual void setData(void*) SO_MOTION_MODULE_PURE;
    virtual void updateFrame(float) SO_MOTION_MODULE_PURE;
    virtual void updateNode() SO_MOTION_MODULE_PURE;
    virtual float getRate() SO_MOTION_MODULE_PURE;
    virtual void setRate(float rate) SO_MOTION_MODULE_PURE;
    virtual void setLoopFlag(bool loopFlag) SO_MOTION_MODULE_PURE;
    virtual bool isLoopFlag() SO_MOTION_MODULE_PURE;
    virtual void setFrame(float frame) SO_MOTION_MODULE_PURE;
    virtual void setFrameSyncAnimCmd(float frame) SO_MOTION_MODULE_PURE;
    virtual float getFrame() SO_MOTION_MODULE_PURE;
    virtual bool isAnimResFile(int kind) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual float getEndFrame(int kind) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual float getEndFrame() SO_MOTION_MODULE_PURE;
    virtual bool isEnd() SO_MOTION_MODULE_PURE;
    virtual bool isLooped() SO_MOTION_MODULE_PURE;
    virtual bool isAnimCmd(int) SO_MOTION_MODULE_PURE;
    virtual char* getName(int kind, bool) SO_MOTION_MODULE_PURE;
    virtual char* getName() SO_MOTION_MODULE_PURE;
    virtual int getKind() SO_MOTION_MODULE_PURE;
    virtual float getWeight() SO_MOTION_MODULE_PURE;
    virtual float getPrevWeight() SO_MOTION_MODULE_PURE;
    virtual void setWeight(float weight) SO_MOTION_MODULE_PURE;
    virtual void setWeightRate(float weightRate) SO_MOTION_MODULE_PURE;
    virtual bool isBlend() SO_MOTION_MODULE_PURE;
    virtual void disableNode(int) SO_MOTION_MODULE_PURE;
    virtual Vec3f calcNode(int, int) SO_MOTION_MODULE_PURE; // HYPOTHESIS: returns the transformed node position (hidden return buffer in r3)
    virtual void calcNode(int, void*, void*) SO_MOTION_MODULE_PURE;
    virtual bool changeMotionRequest(soMotionChangeParam* changeParam) SO_MOTION_MODULE_PURE;
    virtual void processFixPosition() SO_MOTION_MODULE_PURE;
    virtual void processFixCamera() SO_MOTION_MODULE_PURE;
    virtual void add2ndAnimChr(int kind, bool, float frame, float rate) SO_MOTION_MODULE_PURE;
    virtual void remove2ndAnimChr() SO_MOTION_MODULE_PURE;
    virtual void set2ndRate(float rate) SO_MOTION_MODULE_PURE;
    virtual float get2ndFrame() SO_MOTION_MODULE_PURE;
    virtual int get2ndKind() SO_MOTION_MODULE_PURE;
    virtual bool is2ndEnd() SO_MOTION_MODULE_PURE;
    // HYPOTHESIS: formal argument order from native caller scheduling; the
    // implementation uses the four integer arguments for part, motion, model
    // node set and loop control, and stores the final control as one byte.
    virtual void addPartialAnimChr(int partKind, int kind, int nodeSet, bool loop, float frame, float rate, bool sync) SO_MOTION_MODULE_PURE;
    virtual void removePartialAnimChr(int) SO_MOTION_MODULE_PURE;
    virtual void compRemovePartialAnimChr(int) SO_MOTION_MODULE_PURE;
    virtual void detachPartialAnimChr(u32, bool) SO_MOTION_MODULE_PURE;
    virtual void attachPartialAnimChr(u32) SO_MOTION_MODULE_PURE;
    virtual int getPartialSize() SO_MOTION_MODULE_PURE;
    virtual int getPartialKind(int) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
#ifdef SO_MOTION_PARTIAL_INDEX_FIRST
    virtual void setPartialRate(int part, float rate) SO_MOTION_MODULE_PURE;
#else
    virtual void setPartialRate(float rate, int) SO_MOTION_MODULE_PURE;
#endif
    virtual float getPartialRate(int) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
#ifdef SO_MOTION_PARTIAL_INDEX_FIRST
    virtual void setPartialFrame(int part, float frame) SO_MOTION_MODULE_PURE;
#else
    virtual void setPartialFrame(float frame, int) SO_MOTION_MODULE_PURE;
#endif
    virtual void setPartialFrameSyncAnimCmd(float frame, int) SO_MOTION_MODULE_PURE;
    virtual float getPartialFrame(int) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual float getPartialEndFrame(int) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual bool isEndPartial(int) SO_MOTION_MODULE_PURE;
    virtual bool isLoopedPartial(int) SO_MOTION_MODULE_PURE;
    virtual int getOtherAnimSize() SO_MOTION_MODULE_PURE;
    virtual int getOtherAnimKind(int) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    // HYPOTHESIS: the native parameter order is (layer, motion, loop, startFrame, rate); MWCC evaluates the arguments in declared order, which fixes the integer-before-float load order.
    virtual void addOtherAnim(int, u32, bool, float, float) SO_MOTION_MODULE_PURE;
#ifdef SO_MOTION_ADD_OTHER_ANIM_RES_FILE
    // The same slot as Weapon::attachInstance calls it: an animation resource file first and the floats last (the map's
    // null module names it (float, float, int, int, int, bool); float arguments take f1/f2 in either order, but MWCC evaluates them after the integers).
    virtual void addOtherAnim(nw4r::g3d::ResFileData* resFile, int, int, bool, float, float) SO_MOTION_MODULE_PURE;
#else
    virtual void addOtherAnim(float, float, int, int, int, bool) SO_MOTION_MODULE_PURE;
#endif
    virtual void removeOtherAnim(int) SO_MOTION_MODULE_PURE;
    virtual void setOtherAnimRate(int, float rate) SO_MOTION_MODULE_PURE;
    virtual float getOtherAnimRate(int) SO_MOTION_MODULE_PURE;
    virtual void setOtherAnimFrame(float frame, int) SO_MOTION_MODULE_PURE;
    virtual float getOtherAnimFrame(int) SO_MOTION_MODULE_PURE;
    virtual float getOtherAnimEndFrame(int) SO_MOTION_MODULE_PURE;
    virtual bool isEndOtherAnim(int) SO_MOTION_MODULE_PURE;
    virtual bool isLoopedOtherAnim(int) SO_MOTION_MODULE_PURE;
    virtual Vec3f getTransNTranslateEndFrame(int kind) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE; // The SDK declares (void*, int) with a float result; the binary returns the Vec3f through the hidden pointer
    virtual Vec3f getTransNTranslate() SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual void updateTransMoveSpeed() SO_MOTION_MODULE_PURE;
    virtual bool isTransMove() SO_MOTION_MODULE_PURE; // HYPOTHESIS: takes no argument (the native Pikmin caller passes none)
    virtual Vec3f getTransMoveSpeed() SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual Vec3f get2ndTransNTranslate() SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual void update2ndTransMoveSpeed() SO_MOTION_MODULE_PURE;
    virtual bool is2ndTransMove() SO_MOTION_MODULE_PURE;
    virtual Vec3f get2ndTransMoveSpeed() SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual Vec3f getBlendTransMoveSpeed() SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual int getNum() SO_MOTION_MODULE_PURE;
#ifdef FT_FIGHTER_FIELDS
    virtual void setShareAdjustNode(int, float) SO_MOTION_MODULE_PURE;
#else
    virtual void setShareAdjustNode(float, void*) SO_MOTION_MODULE_PURE;
#endif
    virtual void setPartialCancelNodeData(void*) SO_MOTION_MODULE_PURE;
    virtual void enablePartialCancelNode(bool) SO_MOTION_MODULE_PURE;
    virtual Vec3f getNodeRotate(int nodeId) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual Vec3f getNodeTranslate(int nodeId, bool) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual Vec3f getNodeTranslate(float, int kind, int nodeId, bool) SO_MOTION_GETTER_CONST SO_MOTION_MODULE_PURE;
    virtual void begin() SO_MOTION_MODULE_PURE;
    virtual void rewind() SO_MOTION_MODULE_PURE;
    virtual void turnBack() SO_MOTION_MODULE_PURE;
#ifdef SO_MOTION_NODE_ANIM_DECLS
    virtual bool checkTransition(soModuleAccesser* moduleAccesser) SO_MOTION_MODULE_PURE; // The symbol's parameter is an int that holds the accesser
#else
    virtual bool checkTransition(int) SO_MOTION_MODULE_PURE;
#endif
    virtual void addDefaultTransitionTerm(void*, int numTerms) SO_MOTION_MODULE_PURE;
    virtual void addTransitionTerm(void*, int numTerms, int) SO_MOTION_MODULE_PURE;
    virtual void setShareCancelNode(int, int) SO_MOTION_MODULE_PURE;
    virtual void setOnlyChr(bool) SO_MOTION_MODULE_PURE;
    virtual void* getLastMotionTransitionInfo() SO_MOTION_MODULE_PURE;
    virtual void cacheAnimChrForce(int kind) SO_MOTION_MODULE_PURE;
    virtual void* setAnimObjCacheModule(void*) SO_MOTION_MODULE_PURE; // returns the previous cache module
    virtual void setCheckTexBind() SO_MOTION_MODULE_PURE; // TODO
    virtual void* detachAnmObjChrBlend() SO_MOTION_MODULE_PURE;
    virtual void setAnmObjChrBlend(void*) SO_MOTION_MODULE_PURE;
    virtual void setResourceId(int, int) SO_MOTION_MODULE_PURE;
    virtual void clearResourceId() SO_MOTION_MODULE_PURE;
    virtual void setKindOffset(int kindOffset) SO_MOTION_MODULE_PURE;
    virtual void setShareAnimObjKind(int shareAnimObjKind) SO_MOTION_MODULE_PURE;
    virtual void setShareAnimObjPartialInfo(int, int) SO_MOTION_MODULE_PURE;
    virtual void setNoComp(bool) SO_MOTION_MODULE_PURE;
    virtual void setTransMoveSpeedNoScale(bool) SO_MOTION_MODULE_PURE;
    virtual bool isProcessFixPositionDone() SO_MOTION_MODULE_PURE;
    virtual bool isForceImmediatelyStatusInterpret() SO_MOTION_MODULE_PURE;
    virtual void changeMotion(soMotionChangeParam* changeParam) SO_MOTION_MODULE_PURE;
};
static_assert(sizeof(soMotionModule) == 4, "Class is wrong size!");
