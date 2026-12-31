#pragma once

#include <it/item.h>

class itCustomizerInterface : public utUnCopyable, public soNullable {
public:
#ifdef IT_MANAGER_IMPL
    itCustomizerInterface(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~itCustomizerInterface() {}
    virtual void onConstruct(BaseItem* item);
    virtual void onDestruct(BaseItem* item);
    virtual void onReset(BaseItem* item);
    virtual void onProcessUpdate(BaseItem* item);
#ifdef IT_CUSTOMIZER_BOOL_HOOKS
    // The default implementations return a value (true / false); the BrawlHeaders customizers still override them as void,
    // so only the item.cpp unit sees the real type.
    virtual bool onProcessFixPosition(BaseItem* item);
#else
    virtual void onProcessFixPosition(BaseItem* item);
#endif
    virtual void onProcessHit(BaseItem* item);
    virtual void onProcessFixCamera(BaseItem* item);
    virtual void onProcessGameProc(BaseItem* item);
    virtual void onRenderPre(BaseItem* item);
    virtual void onRenderDebug(BaseItem* item);
#if defined(IT_CUSTOMIZER_BOOL_HOOKS) || defined(IT_CUSTOMIZERS_AFTER_MANAGER)
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
#else
    virtual void onNotifyEventChangeStatus(BaseItem* item, int statusKind, int prevStatusKind, soStatusData* statusData, soModuleAccesser* moduleAccesser);
#endif
#ifdef IT_CUSTOMIZER_BOOL_HOOKS
    virtual bool onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
#else
    virtual void onNotifyEventAnimCmd(BaseItem* item, acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3);
#endif
    virtual void onNotifyEventCollisionAttackCheck(BaseItem* item, int hitTaskId);
    virtual bool onNotifyEventCollisionSearch(BaseItem* item, const soCollisionLog* collisionLog);
    virtual bool onNotifyEventCollisionSearchCheck(BaseItem* item, int searchHitTaskId, u8 searchHitCollisionIndex, Vec3f* searchHitPos);
    virtual void onNotifyEventLink(BaseItem* item, void* unk1, soModuleAccesser* moduleAccesser, StageObject*, int unk4);
    virtual bool onNotifyEventCaptureStatus(BaseItem* item); // TODO
    virtual void onNotifyEventGimmick(BaseItem* item, soGimmickEventArgs* eventInfo, int* taskId);
    virtual void onUpdateKinetic(BaseItem* item);
    virtual void onUpdateAiDir(BaseItem* item, Vec2f*, Vec2f*, Vec2f*, Vec2f*);
    virtual void onUpdateAiMove(BaseItem* item, Vec2f*, Vec2f*, Vec2f*);
    virtual bool onSearchTarget(BaseItem* item, int* taskId, Vec3f* pos, int);
    virtual u32 onShoot(BaseItem* item, u32, float lr, float);
    virtual u32 onShootBlanks(BaseItem* item, u32);
    virtual int onGetBullet(BaseItem* item);
    virtual void onThrowAttack(BaseItem* item, float* lr, Vec3f* speed, Vec3f* spin, float* powerMulStatus, bool*);
    virtual void onAction(BaseItem* item, u32, float rate);
    virtual int onResult(BaseItem* item);
    virtual bool onHave(BaseItem* item, int);
    virtual bool onPreDamageCheck(BaseItem* item, int damageStatusKind, soDamageLog*);
    virtual bool onDamage(BaseItem* item, int damageStatusKind, soDamageLog*);
    virtual bool onReflect(BaseItem* item);
    virtual void onPreBound(BaseItem* item, Vec2f*, BaseItem::BoundMask);
    virtual bool onRemoveModelConstraint(BaseItem* item, int);
    virtual bool onEnumFighter(BaseItem* item, Fighter* fighter);
    virtual int onGetLayerType(BaseItem* item);
    virtual bool isTreadPassive(BaseItem* item);
    virtual bool isUseTurnDamage(BaseItem* item);
    virtual bool isUseSpeedDamage(BaseItem* item);
    virtual bool isUseShake(BaseItem* item);
    virtual bool isUseScaleZ(BaseItem* item);
    virtual bool isUseThrowRotParam(BaseItem* item);
    virtual bool isSafe(BaseItem* item);
    virtual bool isConstraintHave(BaseItem* item);
    virtual bool isReferenceControlerHave(BaseItem* item);
    virtual itParam::KineticFlag getKineticFlags(BaseItem* item);
    virtual bool isUsePhysics(BaseItem* item);
};
static_assert(sizeof(itCustomizerInterface) == 12, "Class is wrong size!");

template <class T>
class itCustomizer : public itCustomizerInterface {
public:
    // HYPOTHESIS: one guarded static object per customizer type.
    static T unk0;
#ifdef IT_MANAGER_IMPL
    itCustomizer(bool isNull = false) : itCustomizerInterface(isNull) { }
#endif
    virtual ~itCustomizer() {}
    static T* getInstance();
};

class itNullCustomizer : public itCustomizer<itNullCustomizer> {
public:
#ifdef IT_MANAGER_IMPL
    itNullCustomizer() : itCustomizer<itNullCustomizer>(true) { }
#endif
#ifdef IT_CUSTOMIZERS_AFTER_MANAGER
    virtual ~itNullCustomizer() { } // BYTES: itManager's unit writes a copy of the vtable
#else
    virtual ~itNullCustomizer();
#endif

    static itNullCustomizer* getInstance();
};
static_assert(sizeof(itNullCustomizer) == 12, "Class is wrong size!");
