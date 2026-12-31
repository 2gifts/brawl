#pragma once
// soGroundModule, the interface of the ground module (so_ground_module_impl.h includes it in place; the Enemy unit includes
// it before the status event classes, the order of its type information).
#include <StaticAssert.h>
#include <gr/collision/gr_collision_status.h>
#include <memory.h>
#include <mt/mt_coll2d.h>
#include <mt/mt_matrix.h>
#include <so/collision/so_collision_attack_part.h>
#include <so/ground/so_ground_shape_impl.h>
#include <so/ground/so_ground_tracer_impl.h>
#include <so/so_array.h>
#include <so/event/so_event_presenter.h>
#ifndef SO_GROUND_MODULE_ANIM_CMD_LATE // opt-in (wn_em_simple): the unit defines the animation command observer after soGroundModule
#include <so/anim/so_anim_cmd_event_presenter.h>
#endif
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;
class StageObject;

class soGroundConditionChecker {
public:
    virtual ~soGroundConditionChecker() { }
    virtual bool isConditionNoCliffStop(soModuleAccesser* moduleAccesser) = 0;
};

// BYTES: the ground module interface vtable only supplies isNull and the destructor.
#ifdef SO_GROUND_MODULE_DEFINITION
#define SO_GROUND_PURE = 0
#else
#define SO_GROUND_PURE
#endif
class soGroundModule : SO_NULL_BASE_ACCESS soNull, public soNullable {

public:
#ifdef SO_NULL_UNIT
    soGroundModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soGroundModule();
    virtual void setup(void*, int taskId, u8) SO_GROUND_PURE;
    virtual void clean() SO_GROUND_PURE;
#ifdef IT_ITEM_OBSERVER_CTORS
    // BYTES: BaseItem::reset passes a compare result for the last two flags without narrowing it, so they were declared bool.
    virtual void constructGrCollision(int, int, Heaps::HeapType, bool, bool, bool) SO_GROUND_PURE;
#elif defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual void constructGrCollision(int, u16, Heaps::HeapType, u8, u8, u8) SO_GROUND_PURE;
#else
    virtual void constructGrCollision(int, int, Heaps::HeapType, u8, u8, u8) SO_GROUND_PURE;
#endif
    virtual void activate(int taskId, Vec2f*) SO_GROUND_PURE;
    virtual void deactivate() SO_GROUND_PURE;
    virtual void relocate(Vec2f*, u32 index) SO_GROUND_PURE;
    virtual void begin() SO_GROUND_PURE;
    virtual void update(u32) SO_GROUND_PURE;
    virtual void processFixPosition() SO_GROUND_PURE;
    virtual float getRotateYForGrCollisionMatrix() SO_GROUND_PURE;
    virtual void updateCheckGrCollision() SO_GROUND_PURE;
    virtual void updateGrCollisionMatrix() SO_GROUND_PURE;
    virtual void pause(bool) SO_GROUND_PURE;
    virtual void apply() SO_GROUND_PURE;
    virtual bool isReferenceModelNode() SO_GROUND_PURE;
    virtual void setCorrect(soGroundShapeImpl::CorrectKind correct, u32 index) SO_GROUND_PURE;
    virtual soGroundShapeImpl::CorrectKind getCorrect(u32 index) const SO_GROUND_PURE;
    virtual void setCalcLineMove(bool calcLineMove, u32 index) SO_GROUND_PURE;
    virtual void setTargetLineCategory(grCollisionLine::CategoryMask targetLineCategory, u32 index) SO_GROUND_PURE;
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: soGroundModuleImpl::notifyEventAnimCmd passes the converted flags through these slots without a clrlwi, so
    // the parameters are bool (the exclusive line attribute gets a clrlwi 16: u16; the attach mask is a word).
    virtual void setExclusiveLineAttr(u16 exclusiveLineAttr, u32 index) SO_GROUND_PURE;
#else
    virtual void setExclusiveLineAttr(short exclusiveLineAttr, u32 index) SO_GROUND_PURE;
#endif
    virtual void setPassableCheck(bool passableCheck, u32 index) SO_GROUND_PURE;
    virtual bool isPassableCheck(u32 index) SO_GROUND_PURE;
    virtual void setCloudThrough(bool cloudThrough, u32 index) SO_GROUND_PURE;
    virtual bool isCloudThrough(u32 index) const SO_GROUND_PURE;
    virtual bool isCloudThroughOut(Vec2f* out, u32 index) const SO_GROUND_PURE;
    virtual void setCorrectIgnoreSlope(bool correctIgnoreSlope, u32 index) SO_GROUND_PURE;
    virtual void setCliffCheck(soGroundShapeImpl::CliffCheckKind, u32 index) SO_GROUND_PURE;
    virtual void setCliffHangData(void*) SO_GROUND_PURE;
    virtual void selectCliffHangData(u32 i, u32 index) SO_GROUND_PURE;
    virtual void setCliffBackRangeXMul(float cliffBackRangeXMul) SO_GROUND_PURE;
    virtual bool isStCliff(u32 index) SO_GROUND_PURE;
    virtual Vec3f getCorrectPos(u32 index) const SO_GROUND_PURE;
    virtual void setCliffTeam(u8 cliffTeam, u32 index) SO_GROUND_PURE;
    virtual void entryCliff(u32 index) SO_GROUND_PURE;
    virtual void leaveCliff(u32 index) SO_GROUND_PURE;
    virtual Vec3f getCliffPos(u32 index) const SO_GROUND_PURE;
    virtual float getCliffDir(u32 index) const SO_GROUND_PURE;
    virtual void setStGroundForce(u32 index) SO_GROUND_PURE;
    virtual void setTestCollStop(bool testCollStop, u32 index) SO_GROUND_PURE;
    virtual void setTestCollStopStatus(bool testCollStop, u32 index) SO_GROUND_PURE;
    virtual void setTestPreMap(bool testPreMap, u32 index) SO_GROUND_PURE;
    virtual void setTestPreMapStatus(bool testPreMap, u32 index) SO_GROUND_PURE;
    virtual void setTestDynamicCollisionStatus(bool testDynamicCollision, u32 index) SO_GROUND_PURE;
    virtual void setTestDynamicCollision(bool testDynamicCollision, u32 index) SO_GROUND_PURE;
    virtual void setEventToGround(bool eventToGround, u32 index) SO_GROUND_PURE;
    virtual void setEventToGroundStatus(bool eventToGround, u32 index) SO_GROUND_PURE;
    virtual grCollStatus* getCollStatus(u32 index) const SO_GROUND_PURE;
    virtual bool isOttotto(float, u32 index) SO_GROUND_PURE;
    virtual bool isNearCliff(float, float, u32 index) SO_GROUND_PURE;
    virtual bool isMissStepR(u32 index) const SO_GROUND_PURE;
    virtual bool isMissStepL(u32 index) const SO_GROUND_PURE;
    virtual bool isTouch(int touchMask, u32 index) SO_GROUND_PURE;
    virtual u32 getTouchCount(u32 index) const SO_GROUND_PURE;
    virtual Vec2f getTouchNormal(int touchMask, u32 index) SO_GROUND_PURE;
    virtual Vec2f getTouchSpeed(grCollStatus::TouchMask, u32 index) SO_GROUND_PURE;
    virtual Vec2f getAttachMovementSpeed(u32 index) SO_GROUND_PURE;
    virtual Vec2f getAttachNormal(u32 index) SO_GROUND_PURE;
    virtual int getTouchFlag(u32 index) const SO_GROUND_PURE;
    virtual grCollisionLine::MaterialType getTouchMaterialType(grCollStatus::TouchMask, u32 index) SO_GROUND_PURE;
    virtual Vec2f getTouchPos(int touchMask, u32 index) SO_GROUND_PURE;
    virtual bool getTouchAttackData(soCollisionAttackData* outAttackData, int* out2, int* out3, u32 index) SO_GROUND_PURE;
    virtual float getTouchLength(grCollStatus::TouchMask, u32 index) SO_GROUND_PURE;
    virtual float getTouchLineRate(grCollStatus::TouchMask, u32 index) SO_GROUND_PURE;
    virtual bool getTouchNextNormal(bool getNext, Vec2f* outNormal, grCollStatus::TouchMask, u32 index) SO_GROUND_PURE;
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual void ignoreTouchLine(int touchMask, u32 index) SO_GROUND_PURE;
#else
    virtual void ignoreTouchLine(grCollStatus::TouchMask, u32 index) SO_GROUND_PURE;
#endif
    virtual bool isDiveDown(u32 index) SO_GROUND_PURE;
    virtual bool isCrush(float, u32 index) SO_GROUND_PURE;
    virtual bool isOnDynamicCollision(u32 index) const SO_GROUND_PURE;
    virtual u32 getDownLineId(u32 index) const SO_GROUND_PURE;
    virtual u32 getRightLineId(u32 index) const SO_GROUND_PURE;
    virtual u32 getLeftLineId(u32 index) const SO_GROUND_PURE;
    virtual u32 getUpLineId(u32 index) const SO_GROUND_PURE;
    virtual u32 getDownLeftLineId(u32 index) const SO_GROUND_PURE;
    virtual u32 getDownRightLineId(u32 index) const SO_GROUND_PURE;
    virtual u32 getUpLeftLineId(u32 index) const SO_GROUND_PURE;
    virtual u32 getUpRightLineId(u32 index) const SO_GROUND_PURE;
    virtual u32 getCliffId(u32 index) const SO_GROUND_PURE;
    virtual bool isSameJoint(int*, int*) SO_GROUND_PURE;
    virtual Vec2f getUpPos(u32 index) const SO_GROUND_PURE;
    virtual Vec2f getDownPos(u32 index) const SO_GROUND_PURE;
    virtual Vec2f getLeftPos(u32 index) const SO_GROUND_PURE;
    virtual Vec2f getRightPos(u32 index) const SO_GROUND_PURE;
    virtual Vec2f getCenterPos(u32 index) const SO_GROUND_PURE;
    virtual float getWidth(u32 index) const SO_GROUND_PURE;
    virtual Vec2f getDownMovementSpeed(u32 index) SO_GROUND_PURE;
    virtual bool getDownCorrectPos(Vec3f*, Vec3f*, u32 index) const SO_GROUND_PURE;
    virtual float getDownFriction(u32 index) SO_GROUND_PURE;
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool isCliffOver(int, u32 index) SO_GROUND_PURE;
#else
    virtual bool isCliffOver(u8, u32 index) SO_GROUND_PURE;
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: float copy into the by-value Vec2f, both loads and the member load ahead of the stores.
    virtual bool isCliffOverPos(const Vec3f* pos, u8, u32 index) const SO_GROUND_PURE;
#else
    virtual bool isCliffOverPos(Vec2f* pos, u8, u32 index) SO_GROUND_PURE;
#endif
    virtual void initRhombus(u32 index) SO_GROUND_PURE;
    virtual void modifyRhombus(float newRhombusUp, float newRhombusDown, float newRhombusWidth, u32 index) SO_GROUND_PURE;
    virtual void modifyRhombusUp(float newRhombusUp, u32 index) SO_GROUND_PURE;
    virtual void modifyRhombusDown(float newRhombusDown, u32 index) SO_GROUND_PURE;
    virtual void modifyRhombusWidth(float newRhombusWidth, u32 index) SO_GROUND_PURE;
    virtual void modifyRhombusFollowNode(float newRhombusUp, float newRhombusDown, float newRhombusWidth, int newRhombusFollowNode, u32 index) SO_GROUND_PURE;
    virtual void getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, u32 index) SO_GROUND_PURE;
    virtual void getRhombus(float* outRhombusUp, float* outRhombusDown, float* outRhombusWidth, int* outRhombusFollowNode, u32 index) SO_GROUND_PURE;
    virtual void getRhombus(clRhombus2D* outPrevCollShape, clRhombus2D* outCurrentCollShape, u32 index) SO_GROUND_PURE;
    virtual void calcRhombusModify(float* out1, float* out2, float* out3, float* out4, u32 index) SO_GROUND_PURE;
    virtual void setOffsetX(float offsetX, u32 index) SO_GROUND_PURE;
    virtual void setOffsetY(float offsetY, u32 index) SO_GROUND_PURE;
    virtual void setShapeFlag(soGroundShapeImpl::ShapeFlagId flag, bool setFlag, u32 index) SO_GROUND_PURE;
    virtual bool checkShapeFlag(soGroundShapeImpl::ShapeFlagId flag, u32 index) const SO_GROUND_PURE;
    virtual void setShapeSafePos(Vec2f* safePos, u32 index) SO_GROUND_PURE;
    virtual void setShapeKind(soGroundShapeImpl::ShapeKind shapeKind, u32 index) SO_GROUND_PURE;
    virtual bool isPassableGround(u32 index) const SO_GROUND_PURE;
    virtual void setZ(float Z) SO_GROUND_PURE;
    virtual float getZ() SO_GROUND_PURE;
    virtual bool attachGround(u32 index) SO_GROUND_PURE;
    virtual bool isAttachable(int touchMask, u32 index) const SO_GROUND_PURE;
#if defined(SO_GROUND_ATTACH_WORD_MASK) || defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: callers through the interface pass the word-sized touch mask from getTouchFlag unnarrowed (the C4 wall
    // stick). HYPOTHESIS: the interface declared this slot with the mask type; the implementation is attach(u8, u32).
    virtual void attach(int touchMask, u32 index) SO_GROUND_PURE;
#else
    virtual void attach(u8, u32 index) SO_GROUND_PURE;
#endif
    virtual bool isAttach(u32 index) const SO_GROUND_PURE;
    virtual void detach(u32 index) SO_GROUND_PURE;
    virtual void setAttackPoint(bool, bool, bool, bool, bool, u32 index) SO_GROUND_PURE;
    virtual void getAttackPointBreak(bool*, bool*, bool*, bool*, u32 index) const SO_GROUND_PURE;
    virtual void test(u32 index) SO_GROUND_PURE;
    virtual bool rayCheckTarget(StageObject* stageobject, bool) SO_GROUND_PURE;
    virtual bool rayCheck(Vec3f*, Vec3f*, bool) SO_GROUND_PURE;
    virtual bool rayCheck(Vec3f*, Vec3f*, Vec3f* out1, Vec3f* out2, bool) SO_GROUND_PURE;
#ifdef SO_GROUND_ATTACH_WORD_MASK
    // BYTES: soGroundTracerImpl::getStartLineWorkId passes its u8 argument on without converting it to bool.
    virtual bool rayCheck(Vec3f*, Vec3f*, int* out0, Vec3f* out1, Vec3f* out2, u8) SO_GROUND_PURE;
#else
    virtual bool rayCheck(Vec3f*, Vec3f*, int* out0, Vec3f* out1, Vec3f* out2, bool) SO_GROUND_PURE;
#endif
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual float getDistanceFromUnderGrCol(float, Vec3f*, bool) SO_GROUND_PURE;
#else
    virtual float getDistanceFromUnderGrCol(float, Vec3f*, u8) SO_GROUND_PURE;
#endif
    virtual grCollision* getGrCollision() SO_GROUND_PURE;
    virtual bool isEnableGrCollision() SO_GROUND_PURE;
    virtual void setGrCollisionMode(bool) SO_GROUND_PURE;
    virtual u16 getGrCollisionVertexNum() SO_GROUND_PURE;
    virtual void initGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPo) SO_GROUND_PURE;
    virtual void setGrCollisionVertexPos(u16 vtxPosIndex, Vec2f* vertexPos) SO_GROUND_PURE;
    virtual void setGrCollisionFlagAll(u16, int) SO_GROUND_PURE;
    virtual void setGrCollisionFlagDefaultAll() SO_GROUND_PURE;
    virtual void renderDebug() SO_GROUND_PURE;
    virtual bool isTraced() SO_GROUND_PURE;
#ifdef SO_TEMPLATE_WEAK_775AC
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool canTraceStart(bool, u32, u32 index, float) SO_GROUND_PURE;
#else
    virtual bool canTraceStart(u8, u32, u32 index, float) SO_GROUND_PURE;
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    // BYTES: startTrace saves a float parameter before the index, so the floats do not all come last. HYPOTHESIS: the
    // order is the argument order of the anim cmd that starts the trace.
    virtual bool startTrace(float, float, bool, float, u32, u32 index, bool) SO_GROUND_PURE;
#else
    virtual bool startTrace(u8, u32, u32 index, u8, float, float, float) SO_GROUND_PURE;
#endif
    virtual Vec2f getTraceTargetVec(u32 index, float) SO_GROUND_PURE;
    virtual Vec2f getTraceTargetPosturePos(u32 index, float) SO_GROUND_PURE;
    virtual bool isTraceArrived(u32 index, float) SO_GROUND_PURE;
#ifdef SO_NULL_UNIT
    virtual bool canTraceIntercept(u8, u32, u32 index, float) SO_GROUND_PURE; // module map (the null module's)
#elif defined(SO_TEMPLATE_WEAK_775AC)
    // BYTES: checkEstablishSub passes this argument through the vtable without masking it to a byte.
    virtual bool canIntercept(bool, u32, u32 index, float) SO_GROUND_PURE;
#else
    virtual bool canIntercept(u8, u32, u32 index, float) SO_GROUND_PURE;
#endif
#if defined(SO_GROUND_MODULE_IMPL_CTOR) || defined(FT_MODULE_BUILDER)
    virtual bool renewTrace(bool, u32, u32 index, float, float) SO_GROUND_PURE;
#else
    virtual bool renewTrace(u8, u32, u32 index, float, float) SO_GROUND_PURE;
#endif
    virtual void endTrace(u32 index) SO_GROUND_PURE;
    virtual Vec2f getTraceGroundMovementSpeed() SO_GROUND_PURE;
    virtual float getTraceDistanceFromLine(u32 index) SO_GROUND_PURE;
    virtual Vec2f getTraceVecFromLine(u32 index) SO_GROUND_PURE;
    virtual bool isSameNormalTraceLineCurrentAndNext(u32) SO_GROUND_PURE;
    virtual bool isOpenTraceLineCurrentAndNext(u32) SO_GROUND_PURE;
    virtual bool isTouchTraceLine(u32 index) SO_GROUND_PURE;
    virtual void updateTrace(bool, u32 index) SO_GROUND_PURE;
    virtual void testGround(u32 index) SO_GROUND_PURE;
    virtual soGroundConditionChecker* getConditionChecker() SO_GROUND_PURE;
    virtual void setIgnoreFriction(bool) SO_GROUND_PURE;
    virtual void setDetachChangeStatus(bool) SO_GROUND_PURE;
};
#undef SO_GROUND_PURE
static_assert(sizeof(soGroundModule) == 12, "Class is wrong size!");
