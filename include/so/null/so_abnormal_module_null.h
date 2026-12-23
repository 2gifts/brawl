#pragma once

#include <so/so_null.h>
#include <types.h>

#ifdef SO_ABNORMAL_MODULE_SONULL_BASE
// Opt-in (the collision attack module): its virtual calls reach the table at +8 like the reflect module, so the
// interface has separate soNull and soNullable bases there.
class soAbnormalModule : public soNull, public soNullable {
#else
class soAbnormalModule : public soNullable {
#endif
public:
    virtual ~soAbnormalModule();
    virtual void activate() = 0;
    virtual void update() = 0;
    virtual float getAttackPowerMul() = 0;
    virtual float getDamageReactionMul() = 0;
    virtual bool isStatus(int) = 0;
    virtual void set(int) = 0;
    virtual void clear(int) = 0;
    virtual void clearAll() = 0;
};

class soAbnormalModuleNull : public soAbnormalModule {
public:
    virtual ~soAbnormalModuleNull();
    virtual void activate();
    virtual void update();
    virtual float getAttackPowerMul();
    virtual float getDamageReactionMul();
    virtual bool isStatus(int);
    virtual void set(int);
    virtual void clear(int);
    virtual void clearAll();
};
