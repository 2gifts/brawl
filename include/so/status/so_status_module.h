#pragma once

#include <StaticAssert.h>
#include <so/so_null.h>
#include <types.h>

class soCollisionLog;
class soModuleAccesser;
class soStatusUniqProcess;

// BYTES: the base vtable emitted with soStatusModuleImpl leaves the status callbacks pure.
#ifdef SO_STATUS_MODULE_IMPL_DEFINE_CTOR
#define SO_STATUS_PURE = 0
#else
#define SO_STATUS_PURE
#endif

class soStatusModule : public soNullable {
public:
#ifdef SO_NULL_UNIT
    soStatusModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual void activate(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void deactivate(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual bool changeStatusRequest(int status, soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void processFixPosition(soModuleAccesser* moduleAccesser, bool) SO_STATUS_PURE;
    virtual void begin() SO_STATUS_PURE;
    virtual void execStatus(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void execStop(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void execMapCorrection(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void execFixPosCounter(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void execFixPos(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void execFixCamera(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual bool checkDamage(soModuleAccesser* moduleAccesser, void*) SO_STATUS_PURE;
    virtual void checkAttack(soModuleAccesser* moduleAccesser, const soCollisionLog*, float) SO_STATUS_PURE;
    virtual bool onChangeLr(soModuleAccesser* moduleAccesser, float, float) SO_STATUS_PURE;
    virtual void leaveStop(soModuleAccesser* moduleAccesser, int, bool) SO_STATUS_PURE;
    virtual int getStatusKind() SO_STATUS_PURE;
    virtual bool isCollisionAttackOccer() SO_STATUS_PURE;
    virtual bool isCollisionAttackTarget(u32* collisionAttackCategory) const SO_STATUS_PURE;
    virtual void startWatchChange() SO_STATUS_PURE;
    virtual bool isChanged() SO_STATUS_PURE;
    virtual bool checkTransition(soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void enableTransitionTermGroup(int groupID) SO_STATUS_PURE;
    virtual void unableTransitionTermGroup(int groupID) SO_STATUS_PURE;
    virtual bool isEnableTransitionTermGroup(int groupID) SO_STATUS_PURE;
    virtual void enableTransitionTermAll(int) SO_STATUS_PURE;
    virtual void clearTransitionTermAll(int) SO_STATUS_PURE;
    virtual void* getLastStatusTransitionInfo() SO_STATUS_PURE;
    virtual void addRangeUniqProc(soStatusUniqProcess** uniqProcs, u32 numUniqProcs) SO_STATUS_PURE;
    virtual char* getStatusName() SO_STATUS_PURE;
    virtual char* getStatusName(int) SO_STATUS_PURE;
    virtual u32 getStatusGroundCorrect(int) SO_STATUS_PURE;
    virtual int getPrevStatusKind(u32) SO_STATUS_PURE;
    virtual void connectStatusDataList(void*) SO_STATUS_PURE;
    virtual void changeStatusForce(int status, soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
    virtual void unableTransitionTerm(int, int) SO_STATUS_PURE;
    virtual void setUniqProc(u32 index, soStatusUniqProcess* uniqProc) SO_STATUS_PURE;
    virtual ~soStatusModule() { }
    virtual void changeStatus(int status, soModuleAccesser* moduleAccesser) SO_STATUS_PURE;
};
static_assert(sizeof(soStatusModule) == 8, "Class is wrong size!");

#undef SO_STATUS_PURE
