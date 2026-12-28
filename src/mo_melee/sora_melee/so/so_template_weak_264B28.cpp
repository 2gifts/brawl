#pragma force_active off
#include <types.h>

// MATCH-ONLY: stand-ins with the real layout. Their key virtuals are defined nowhere in this unit, so no vtable or
// weak member comes out here.
template <bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>
struct soEventObserverRegistrationDescConfig;
template <class Config>
class soEventObserverRegistrationDescTmpl;
template <>
class soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> > {
public:
    virtual void unitKey();
    virtual ~soEventObserverRegistrationDescTmpl();
    virtual bool checkCollisionHit();
    virtual bool checkCollisionAttack();
    virtual bool checkCollisionCatch();
    virtual bool checkGimmick();
    virtual bool checkStatus();
    virtual bool checkAnimCmd();
    virtual bool checkDamage();
    virtual bool checkLink();
    virtual bool checkSituation();
    virtual bool checkModel();
    virtual bool checkMotion();
    virtual bool checkArticle();
    virtual bool checkItemManage();
    virtual bool checkCapture();
    virtual bool checkCollisionShield();
    virtual bool checkCollisionReflector();
    virtual bool checkCollisionAbsorber();
    virtual bool checkCollisionSearch();
    virtual bool checkTurn();
};

soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::~soEventObserverRegistrationDescTmpl() { }
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkCollisionHit() {
    return true;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkCollisionAttack() {
    return true;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkCollisionCatch() {
    return true;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkGimmick() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkStatus() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkAnimCmd() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkDamage() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkLink() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkSituation() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkModel() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkMotion() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkArticle() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkItemManage() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkCapture() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkCollisionShield() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkCollisionReflector() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkCollisionAbsorber() {
    return false;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkCollisionSearch() {
    return true;
}
bool soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> >::checkTurn() {
    return true;
}
