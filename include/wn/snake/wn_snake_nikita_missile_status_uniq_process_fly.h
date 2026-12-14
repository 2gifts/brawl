#pragma once

#include <so/status/so_status_module_impl.h>

class soModuleAccesser;

class wnSnakeNikitaMissileStatusUniqProcessFly : public soStatusUniqProcess {
public:
#ifdef WN_SNAKE_NIKITA_MISSILE_FLY_INLINE
    // BYTES: in the Fly unit the constructor and destructor are weak copies at the end of the unit (the destructor
    // before the static initializer, the constructor after it); the other units call the out-of-line copies.
    wnSnakeNikitaMissileStatusUniqProcessFly() { }
    virtual ~wnSnakeNikitaMissileStatusUniqProcessFly() { }
#else
    wnSnakeNikitaMissileStatusUniqProcessFly();
    virtual ~wnSnakeNikitaMissileStatusUniqProcessFly();
#endif
    virtual void initStatus(soModuleAccesser* moduleAccesser);
    virtual void execStatus(soModuleAccesser* moduleAccesser);
    static wnSnakeNikitaMissileStatusUniqProcessFly* getInstance();
private:
    void processSoundEffect(float turnDelta, soModuleAccesser* moduleAccesser);
};

extern wnSnakeNikitaMissileStatusUniqProcessFly g_wnSnakeNikitaMissileStatusUniqProcessFly;
