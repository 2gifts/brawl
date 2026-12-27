#include <so/damage/so_damage_util_actor.h>
#include <so/stop/so_stop_module_impl.h>

// The fighter stop module: hit-stop frames come from the fighter's damage constants.
class ftStopModuleImpl : public soStopModuleImpl {
public:
    ftStopModuleImpl(soModuleAccesser* moduleAccesser);
    virtual ~ftStopModuleImpl();
    virtual void setHitStop(float power, bool allowSDI);
    virtual s32 getHitStopFrame(float power, float mul);
};

ftStopModuleImpl::ftStopModuleImpl(soModuleAccesser* moduleAccesser) : soStopModuleImpl(moduleAccesser) { }

ftStopModuleImpl::~ftStopModuleImpl() { }

s32 ftStopModuleImpl::getHitStopFrame(float power, float mul) {
    return soDamageUtilActor::getHitStopFrame(m_moduleAccesser, power, mul);
}

void ftStopModuleImpl::setHitStop(float power, bool allowSDI) {
    setHitStopFrame(getHitStopFrame(power, 1.0f), allowSDI);
}
