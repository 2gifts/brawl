#pragma once
// soLinkModule, the interface of the link module (so_link_module_impl.h includes it in place; the Enemy unit includes it
// before the controller classes, the order of its type information).

#include <StaticAssert.h>
#include <types.h>
#include <mt/mt_matrix.h>
#include <mt/mt_vector.h>
#include <nw4r/g3d/g3d_resfile.h>
#include <so/so_array.h>
#include <so/anim/so_anim_cmd.h>
#include <so/slope/so_slope_status_param.h>
#include <so/link/so_link_connection_server.h>
#include <so/situation/so_situation_kind.h>
#include <so/so_null.h>

class soColorBlend;
struct soCollisionAttackData;
class soController;
struct soLinkEventArgs;

class StageObject;
class soModuleAccesser;
class soArticle;

class soLinkModule : public soNullable {
public:
    union ModelConstraintFlag {
        u16 m_mask;
        struct {
            bool m_setMatrix : 1;
            bool m_offsetTranslateSelf : 1;
            bool m_offsetTranslate : 1;
            bool m_noUpdateLinkPos : 1;
            bool m_mtxNoScale : 1;
            bool m_offsetScale : 1;
            bool m_offsetRot : 1;
            bool m_flipRotZ : 1;
            bool m_flipRotY : 1;
            bool m_flipRotX : 1;
            bool m_noFlip : 1;
            bool m_oneNode : 1;
            bool m_mtx : 1;
            bool m_orientationPostureRot : 1;
            bool m_orientation : 1;
            bool m_position : 1;
        };
        inline ModelConstraintFlag() {}
        inline ModelConstraintFlag(u16 mask) : m_mask(mask) {}
    };

    soLinkModule() { }
#ifdef SO_NULL_UNIT
    soLinkModule(bool isNull) : soNullable(isNull) { }
#endif
    virtual ~soLinkModule();
    virtual void activate() = 0;
    virtual void deactivate() = 0;
    virtual bool link(u32 index, int taskId) = 0;
    virtual void unlinkAll() = 0;
    virtual void unlinkNode(u32 index) = 0;
    virtual void unlinkNodeAll() = 0;
    virtual void unlink(u32 index) = 0;
    virtual bool isLink(int index) = 0;
    virtual bool isLinked(int index) = 0;
    virtual StageObject *getParent(u32 index) const = 0;
    virtual StageObject *searchParent(int taskId) = 0;
    virtual StageObject* searchParentAttr(soLinkConnection::Attribute ) = 0;
    virtual StageObject *searchNode(int taskId) = 0;
    virtual void sendEventParents(s32 p1, soLinkEventArgs& p2) = 0;
    // HYPOTHESIS: const. The sora_enemy link module passes a temporary event (it hands the constructor's result to the
    // call), which only binds to a const reference; nothing else in the tree calls this overload.
    virtual void sendEventNodes(s32, const soLinkEventArgs& args, u32 attributeMask) = 0;
    virtual void sendEventNodes(s32, int taskId, soLinkEventArgs &) = 0;
    virtual StageObject *getNode(u8) = 0;
    virtual int getNodeTaskId(u8) = 0;
    virtual bool isNodeDamageReaction(u8) = 0;
    virtual bool isNodeDamageCaptureCut(u8) = 0;
#ifdef SO_LINK_LOUPE_NO_INT
    // MATCH-ONLY: the null module returns a u8 loaded with lbz; Weapon::attachInstance keeps the result unextended (int).
    virtual int getParentModelLoupeNo(u32 index) const = 0;
#elif defined(SO_NULL_UNIT)
    virtual u8 getParentModelLoupeNo(u32 index) const = 0;
#else
    virtual s8 getParentModelLoupeNo(u32 index) const = 0;
#endif
    virtual bool chkLinkStop() = 0;
    virtual void toLinkStop() = 0;
    virtual void leaveLinkStop() = 0;
    virtual bool isValidLinkStop() = 0;
    virtual bool chkLinkShake(Vec2f*) = 0;
    virtual soColorBlend *getLinkColorBlend() = 0;
    virtual s8 getLinkLightSet() = 0;
    virtual bool chkLinkVisibility() = 0;
    virtual soController* getLinkController() = 0;
    virtual float getLinkScale() = 0;
    virtual float getParentScale(u32 index) const = 0;
    virtual void adjustLinkGroundCollision(int, float*) = 0;
#ifdef SO_PHYSICS_MODULE_IMPL_UNIT
    virtual void setConstraint2ndWind(bool) = 0;
#else
    virtual void setConstraint2ndWind(u8) = 0;
#endif
    virtual Vec3f getParentModelNodeGlobalPosition(u32 index, u32 correctNodeId, bool) = 0;
    virtual Vec3f getParentModelNodeGlobalPosition(u32 index, const char *nodeName, bool) = 0;
    virtual float getParentMotionFrame(u32 index) = 0;
    virtual SituationKind getParentSituationKind(u32 index) = 0;
    virtual float getParentLr(u32 index) = 0;
    virtual Vec2f getParentSumSpeed(u32 index) = 0;
    virtual int getParentTaskId(u32 index) = 0;
    virtual Vec3f getParentRot(u32 index) = 0;
    virtual float getParentDamage(u32 index) = 0;
    virtual float getParentDamageReaction(u32 index) = 0;
    virtual float getParentDamagePowerMax(u32 index) = 0;
    virtual void setNodeScalePowerMul(float) = 0;
    virtual bool isParentDamageReaction(u32 index) = 0;
    virtual bool isParentDamageCatchCut(u32 index) = 0;
    virtual int getParentTotalHitStatus(u32 index) = 0;
#ifdef SO_LINK_ANM_FILE_INT_INDEX
    // BYTES: the file index travels as an int (no mask) and the file as a plain pointer, as in the resource module.
    virtual void* getParentAnmFile(u32 index, int fileIndex) = 0;
#else
    virtual nw4r::g3d::ResFile getParentAnmFile(u32 index, u16 fileIndex) = 0;
#endif
    virtual bool isValidParentShape(u32 index) = 0;
    virtual Vec2f getParentShapeCenterPos(u32 index) = 0;
    virtual bool getParentShapeCenterPosTaskId(int taskId, Vec2f *outCenterPos) = 0;
    virtual float getOwnerAttackPowerMulArticle(u32 index) const = 0;
    virtual bool isParentEnableEnvMap(u32 index) const = 0;
    virtual bool isParentRefFB(u32 index) const = 0;
    virtual int getParentTexResourceId(u32 index) const = 0;
    virtual bool isParentEffectSyncScale(u32 index) const = 0;
#ifdef SO_LINK_MODULE_SEND_ENV_MAP_TASK_ID
    // opt-in: soModelModuleImpl::switchEnvMap calls this slot (sendEnvMapNodes) with the owner's task id as well
    virtual void sendEnvMapNodes(bool, int) = 0;
#else
    virtual void sendEnvMapNodes(bool) = 0;
#endif
    virtual bool isParentGlow(u32 index) const = 0;
    virtual int getParentGlowAttack(u32 index, soCollisionAttackData*) const = 0;
    virtual int getParentWeaponGlowAttack(u32 index) const = 0;
    virtual int getParentWeaponGlowDefense(u32 index) const = 0;
    virtual int getParentGlowAttackAdd(soCollisionAttackData*) = 0;
    virtual float getParentWeaponGlowEff(u32 index) const = 0;
    virtual float getParentWeaponGlowDamageMin(u32 index) const = 0;
    virtual float getParentWeaponGlowDamageMax(u32 index) const = 0;
    virtual void setParentHitStopFrame(u32, u32, bool) = 0;
    virtual void setParentAttackerInfo(u32 index, StageObject*) = 0;
    virtual bool getParentAttachItemVisibility(u32 index) const = 0;
    virtual bool isParentEnableSubColor(u32 index) const = 0;
    virtual GXColor getParentSubColor(u32 index) const = 0;
    virtual bool correctParent2ndBoth(u32 index, Vec3f*, float) const = 0;
    virtual void setModelConstraintPosOrt(u32 modelConstraintNo, int modelConstraintNode, int modelConstraintTargetNode, u16 modelConstraintFlag, bool
                                          modelConstraintAttribute) = 0;
    virtual void setModelConstraintPosOrt(u32 modelConstraintNo, int modelConstraintNode, const char *modelConstraintTargetNode, u16 modelConstraintFlag, bool
                                          modelConstraintAttribute) = 0;
    virtual void setModelConstraintAttribute(u32 index, bool) = 0;
    // (The flag mask is returned as a halfword in r3, not as the union.)
    virtual u16 getModelConstraintFlag() = 0;
    virtual void setModelConstraintFlag(u16) = 0;
    virtual void offModelConstraintFlag(u16) = 0;
    virtual int getModelConstraintNode() = 0;
    virtual void setModelConstraintNode(int) = 0;
    virtual void setModelConstraintTargetNode(int) = 0;
    virtual u32 getModelConstraintNo() = 0;
    // The callers (Enemy::notifyEventLink, ftStatusUniqProcessTread) pass two Vec3f.
    // HYPOTHESIS: a rotation and a position.
    virtual void adjustModelConstraintPosture(Vec3f* rot, Vec3f* pos) = 0;
    virtual void adjustModelConstraintPosture(u16, Vec3f* rot, const Vec3f* pos) = 0;
    virtual void removeModelConstraint(bool) = 0;
    virtual bool isModelConstraint() = 0;
    virtual bool isModelConstraintMutual() = 0;
    virtual void getModelConstraintTargetNodeWorldMtx(Matrix*, bool) const = 0;
    virtual Vec3f getModelConstraintTargetNodePosition() = 0;
    virtual Vec3f getModelConstraintNodeGlobalPosition(u32 nodeIndex) = 0;
    virtual Vec3f getModelConstraintNodeGlobalPositionRecursive(u32 nodeIndex) = 0;
    virtual Vec3f getModelConstraintTargetNodeRotation() = 0;
    virtual bool getNodeRotation(u32 index, u32 nodeIndex, Vec3f *rotation) const = 0;
    virtual float getConstraintModelScale() = 0;
    virtual bool setUpModelConstraintTargetMtx() = 0;
    virtual void calcModelConstraintNodeMtx(Matrix*, bool) const = 0; // soModelModuleImpl passes the second argument; the map name lacks it
    virtual void setAttribute(u32 index, soLinkConnection::Attribute, bool) = 0;
    virtual bool chkAttribute(int index, soLinkConnection::Attribute) = 0;
    virtual bool chkLinkedAttribute(soLinkConnection::Attribute) = 0;
#ifdef SO_LINK_ANM_FILE_INT_INDEX
    virtual void* getAnmFile(int fileIndex) = 0;
#else
    virtual nw4r::g3d::ResFile getAnmFile(u16 fileIndex) = 0;
#endif
    virtual void setAnmFileTransactorLinkNo(int) = 0;
    virtual soSlopeStatusParam::Status getLinkSlopeStatus(int index) = 0;
    virtual bool getLinkSlopeRotation(int index, Vec3f*) = 0;
    virtual soArticle *generateArticleLinkParents(u32 connectionIndex, int id, soModuleAccesser*) = 0;
#ifdef SO_LINK_MOTION_MODULE_ARGS
    // Opt-in: the motion module passes the mask of a const attribute (the symbol's last parameter is a plain short*).
    virtual void getCmdAddressPackParents(u32 linkConnectionIndex, soArray<soAnimCmdAddressPack>*, int motionKind, const short*) = 0;
#else
    virtual void getCmdAddressPackParents(u32 linkConnectionIndex, soArray<soAnimCmdAddressPack>*, int motionKind, short*) = 0;
#endif
    virtual bool isLinkParentSlow(int index) = 0;
    virtual bool getLinkParentSlowInfo(float *rate, bool *isSkip, int index) = 0;
    virtual void getLinkParentCameraInfo(u32 index, u8* playerNo, u8* pri, u8* advPri) const = 0;
    virtual bool isNodeGroundCrush(float) = 0;
};
