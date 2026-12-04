#pragma force_active off
#include <so/event/so_event_presenter.h>
#include <new>

// The base destructor is empty and inline here, as in the null registration descriptor of so_null.
inline soEventObserverRegistrationDesc::~soEventObserverRegistrationDesc() { }

// One flag per observer category: the check functions answer whether the descriptor registers for it.
template <bool CollisionHit, bool CollisionAttack, bool CollisionCatch, bool Gimmick, bool Status, bool AnimCmd, bool Damage,
          bool Link, bool Situation, bool Model, bool Motion, bool Article, bool ItemManage, bool Capture, bool CollisionShield,
          bool CollisionReflector, bool CollisionAbsorber, bool CollisionSearch, bool Turn, bool Reserved>
struct soEventObserverRegistrationDescConfig {
    static const bool mCollisionHit = CollisionHit;
    static const bool mCollisionAttack = CollisionAttack;
    static const bool mCollisionCatch = CollisionCatch;
    static const bool mGimmick = Gimmick;
    static const bool mStatus = Status;
    static const bool mAnimCmd = AnimCmd;
    static const bool mDamage = Damage;
    static const bool mLink = Link;
    static const bool mSituation = Situation;
    static const bool mModel = Model;
    static const bool mMotion = Motion;
    static const bool mArticle = Article;
    static const bool mItemManage = ItemManage;
    static const bool mCapture = Capture;
    static const bool mCollisionShield = CollisionShield;
    static const bool mCollisionReflector = CollisionReflector;
    static const bool mCollisionAbsorber = CollisionAbsorber;
    static const bool mCollisionSearch = CollisionSearch;
    static const bool mTurn = Turn;
};

template <class Config>
class soEventObserverRegistrationDescTmpl : public soEventObserverRegistrationDesc {
public:
    soEventObserverRegistrationDescTmpl() : soEventObserverRegistrationDesc(false) { }
    virtual ~soEventObserverRegistrationDescTmpl() { }
    virtual bool checkCollisionHit() { return Config::mCollisionHit; }
    virtual bool checkCollisionAttack() { return Config::mCollisionAttack; }
    virtual bool checkCollisionCatch() { return Config::mCollisionCatch; }
    virtual bool checkGimmick() { return Config::mGimmick; }
    virtual bool checkStatus() { return Config::mStatus; }
    virtual bool checkAnimCmd() { return Config::mAnimCmd; }
    virtual bool checkDamage() { return Config::mDamage; }
    virtual bool checkLink() { return Config::mLink; }
    virtual bool checkSituation() { return Config::mSituation; }
    virtual bool checkModel() { return Config::mModel; }
    virtual bool checkMotion() { return Config::mMotion; }
    virtual bool checkArticle() { return Config::mArticle; }
    virtual bool checkItemManage() { return Config::mItemManage; }
    virtual bool checkCapture() { return Config::mCapture; }
    virtual bool checkCollisionShield() { return Config::mCollisionShield; }
    virtual bool checkCollisionReflector() { return Config::mCollisionReflector; }
    virtual bool checkCollisionAbsorber() { return Config::mCollisionAbsorber; }
    virtual bool checkCollisionSearch() { return Config::mCollisionSearch; }
    virtual bool checkTurn() { return Config::mTurn; }
};

typedef soEventObserverRegistrationDescTmpl<soEventObserverRegistrationDescConfig<1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0> > VelaDesc;

// MATCH-ONLY: constructing the descriptor forces its vtable and virtuals into this unit.
void vela_use_264B28(void* p) { new (p) VelaDesc(); }
