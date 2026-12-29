#include <so/event/so_event_observer_registration_desc.h>
#include <yk/yk_heap_module_impl.h>
#include <types.h>

// The static initializer of the yakumono translation unit, emitted apart from yakumono.cpp's code.
template <bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>
struct soEventObserverRegistrationDescConfig;
template <class Config>
class soEventObserverRegistrationDescTmpl;

typedef soEventObserverRegistrationDescConfig<1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0> ykRegistrationConfig;

template <>
class soEventObserverRegistrationDescTmpl<ykRegistrationConfig> : public soEventObserverRegistrationDesc {
public:
    soEventObserverRegistrationDescTmpl() : soEventObserverRegistrationDesc(false) { }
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

// MATCH-ONLY: the shared BSS base precedes the first registration record by 12 unidentified bytes.
u32 lbl_27_bss_5BA0[3];
soEventObserverRegistrationDescTmpl<ykRegistrationConfig> lbl_27_bss_5BB8;
ykHeapModuleImpl lbl_27_bss_5BD0;
