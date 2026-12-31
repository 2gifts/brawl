#pragma once

// soEffectModule, the effect module interface. so_effect_module_impl.h includes it where the class used to stand, so its users
// see the same class order; so_effect_module_impl.cpp includes it right after so_null.h, because the original defines it before
// the event units (type records and vtables come out in reverse order of the class definitions).

#include <StaticAssert.h>
#include <ef/ef_id.h>
#include <mt/mt_vector.h>
#include <revolution/GX/GXTypes.h>
#include <so/so_null.h>
#include <types.h>

class soModuleAccesser;

class soEffectModule : public soNullable {
public:
#ifdef SO_EFFECT_NATIVE_PARAMS
    soEffectModule(bool isNull) : soNullable(isNull) { }
#elif defined(SO_NULL_UNIT)
    soEffectModule(bool isNull = false) : soNullable(isNull) { }
#endif
    virtual ~soEffectModule() { }
    virtual void activate() SO_INTERFACE_PURE;
    virtual void deactivate() SO_INTERFACE_PURE;
    virtual void begin() SO_INTERFACE_PURE;
    virtual void update(bool) SO_INTERFACE_PURE;
#if defined(SO_EFFECT_NATIVE_PARAMS) && !defined(SO_EFFECT_COMMON_LIST)
    // BYTES: the dummy fighter reads the position it passes on ahead of stores to its own descriptor, which it does only through a
    // const pointer. The owning unit (SO_EFFECT_COMMON_LIST) keeps the parameter types of its symbol.
    virtual u32 req(EfID effectID, const Vec3f* pos, const Vec3f* rot, float scale, u32, int) SO_INTERFACE_PURE;
#else
    virtual u32 req(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32, int) SO_INTERFACE_PURE;
#endif
    virtual u32 req2D(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32) SO_INTERFACE_PURE;
    virtual u32 req(EfID effectID, int, Vec3f* pos, Vec3f* rot, float scale, Vec3f* posRange, Vec3f* rotRange, bool, u32) SO_INTERFACE_PURE;
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 req(EfID effectID, int, const int*, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* posRange, const Vec3f* rotRange, bool, u32) SO_INTERFACE_PURE;
#else
    virtual bool req(EfID effectID, int, int*, Vec3f* pos, Vec3f* rot, float scale, Vec3f* posRange, Vec3f* rotRange, bool, u32) SO_INTERFACE_PURE;
#endif
    // SO_EFFECT_NATIVE_PARAMS (opt-in): the parameter types the owning unit's code shows. The read-only vectors are const pointers.
    // BYTES: the owning unit loads them ahead of stores to its own vectors, which it does only through const pointers;
    // reqContinual masks bit 0 out of its fourth argument, so that is an integer.
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 reqAttachGround(EfID effectID, const int*, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* rotRange, u32) SO_INTERFACE_PURE;
#else
    virtual u32 reqAttachGround(EfID effectID, int*, Vec3f* pos, Vec3f* rot, float scale, Vec3f* rotRange, u32) SO_INTERFACE_PURE;
#endif
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual u32 reqFollow(EfID effectID, int, const Vec3f*, const Vec3f*, float scale, bool, u32, u32 effectIDAdd, int) SO_INTERFACE_PURE;
#else
    virtual u32 reqFollow(EfID effectID, int, Vec3f*, Vec3f*, float scale, bool, u32, u32 effectIDAdd, int) SO_INTERFACE_PURE;
#endif
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual int reqContinual(EfID effectID, float, int, u32 flags, u32 index) SO_INTERFACE_PURE;
#else
    virtual int reqContinual(EfID effectID, float, int, bool, u32 index) SO_INTERFACE_PURE;
#endif
    virtual void removeContinual(u32 index) SO_INTERFACE_PURE;
    virtual void removeAllContinual() SO_INTERFACE_PURE;
    virtual void reqTime(EfID effectID, int, Vec3f* pos, Vec3f* rot, float scale, u32) SO_INTERFACE_PURE;
    virtual void reqTimeFollow(EfID effectID, int, int, Vec3f*, Vec3f*, float scale, u32) SO_INTERFACE_PURE;
    virtual void removeTime(int) SO_INTERFACE_PURE;
    virtual void removeAllTime() SO_INTERFACE_PURE;
    virtual void reqEmit(EfID effectID, u32) SO_INTERFACE_PURE;
    virtual void remove(int) SO_INTERFACE_PURE;
    virtual void removeAll(u32) SO_INTERFACE_PURE;
    virtual void kill(int, bool, bool) SO_INTERFACE_PURE;
    virtual void killKind(int effectKind, bool, bool) SO_INTERFACE_PURE;
    virtual void killAll(u32, bool, bool) SO_INTERFACE_PURE;
#ifdef SO_EFFECT_NATIVE_PARAMS
    virtual int reqAfterImage(int nodeID1, int nodeID2, int, int, Vec3f*, Vec3f*, u32, EfID effectId, int, Vec3f* pos, Vec3f*, float scale, u8, u8, float) SO_INTERFACE_PURE;
#else
    virtual int reqAfterImage(int nodeID1, int nodeID2, int, short, Vec3f*, Vec3f*, u32, EfID effectId, int, Vec3f* pos, Vec3f*, float scale, u8, u8, float) SO_INTERFACE_PURE;
#endif
#ifdef SO_NULL_UNIT
    virtual void removeAfterImage(int, int) SO_INTERFACE_PURE;
#else
    virtual bool removeAfterImage(int, int) SO_INTERFACE_PURE;
#endif
    virtual void removeAllAfterImage(u32, int) SO_INTERFACE_PURE;
    virtual void setPos(int, Vec3f* pos) SO_INTERFACE_PURE;
    virtual void setRot(int, Vec3f* rot) SO_INTERFACE_PURE;
    virtual void setScale(int, Vec3f* scale) SO_INTERFACE_PURE;
    virtual bool isExistEffect(int) SO_INTERFACE_PURE;
    virtual void setVisible(int, bool) SO_INTERFACE_PURE;
#ifdef IT_ITEM_OBSERVER_CTORS // MATCH-ONLY: BaseItem passes its u8 on without turning it into a bool
    virtual void setWhole(int) SO_INTERFACE_PURE;
#else
    virtual void setWhole(bool) SO_INTERFACE_PURE;
#endif
    virtual void reqPause(bool) SO_INTERFACE_PURE;
#if defined(FT_FIGHTER_FIELDS) || defined(SO_EFFECT_NATIVE_PARAMS)
    // HYPOTHESIS: Fighter supplies a screen color, interpolation frames and blend flags.
    virtual void fillScreen(int index, u32 frames, const GXColor* color, int, int flags) SO_INTERFACE_PURE;
#else
    virtual void fillScreen(int index, u32, int, int) SO_INTERFACE_PURE;
#endif
    virtual void clearScreen(int index, u32) SO_INTERFACE_PURE;
    virtual float getDeadEffectRotZ(Vec3f* pos, bool* isCorner, float cornerRate) SO_INTERFACE_PURE;
    // HYPOTHESIS: formal order from native callers; index selects the common
    // effect descriptor and frame is stored in the queued request.
    virtual void reqCommon(int index, float frame) SO_INTERFACE_PURE;
    virtual void removeCommon(int) SO_INTERFACE_PURE;
    virtual void resetCommon() SO_INTERFACE_PURE;
    virtual bool isEndCommon() SO_INTERFACE_PURE;
    virtual bool isExistCommon(int) SO_INTERFACE_PURE;
    virtual void reqScreen(int index) SO_INTERFACE_PURE;
    virtual void removeScreen(int index) SO_INTERFACE_PURE;
    virtual void setSyncVisibility(bool) SO_INTERFACE_PURE;
    virtual bool isSyncVisibility() SO_INTERFACE_PURE;
    virtual void setSyncScale(bool) SO_INTERFACE_PURE;
    virtual bool isSyncScale() SO_INTERFACE_PURE;
    virtual void setShieldEffect(int) SO_INTERFACE_PURE;
    virtual void ignoreScaleZ(bool) SO_INTERFACE_PURE;
};
static_assert(sizeof(soEffectModule) == 8, "Class is wrong size!");
