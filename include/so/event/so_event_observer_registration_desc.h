#pragma once

#include <so/so_null.h>

class soEventObserverRegistrationDesc : public soNullable {
public:
    soEventObserverRegistrationDesc(bool isNull) : soNullable(isNull) { }
#if defined(SO_NULL_UNIT) || defined(SO_EVENT_OBSERVER_REGISTRATION_DESC_TMPL)
    virtual ~soEventObserverRegistrationDesc() { }
#else
    virtual ~soEventObserverRegistrationDesc();
#endif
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

#ifdef SO_EVENT_OBSERVER_REGISTRATION_DESC_TMPL // opt-in: the units that own a description's weak members
// The answers of a registration description, one flag per check function (the last one: is this the null description).
template <bool CollisionHit, bool CollisionAttack, bool CollisionCatch, bool Gimmick, bool Status, bool AnimCmd, bool Damage, bool Link, bool Situation, bool Model, bool Motion, bool Article, bool ItemManage, bool Capture, bool CollisionShield, bool CollisionReflector, bool CollisionAbsorber, bool CollisionSearch, bool Turn, int Null>
struct soEventObserverRegistrationDescConfig {
    enum {
        IsCollisionHit = CollisionHit,
        IsCollisionAttack = CollisionAttack,
        IsCollisionCatch = CollisionCatch,
        IsGimmick = Gimmick,
        IsStatus = Status,
        IsAnimCmd = AnimCmd,
        IsDamage = Damage,
        IsLink = Link,
        IsSituation = Situation,
        IsModel = Model,
        IsMotion = Motion,
        IsArticle = Article,
        IsItemManage = ItemManage,
        IsCapture = Capture,
        IsCollisionShield = CollisionShield,
        IsCollisionReflector = CollisionReflector,
        IsCollisionAbsorber = CollisionAbsorber,
        IsCollisionSearch = CollisionSearch,
        IsTurn = Turn,
        IsNull = Null
    };
};

template <class Config>
class soEventObserverRegistrationDescTmpl : public soEventObserverRegistrationDesc {
public:
    soEventObserverRegistrationDescTmpl() : soEventObserverRegistrationDesc(Config::IsNull) { }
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

template <class Config>
soEventObserverRegistrationDescTmpl<Config>::~soEventObserverRegistrationDescTmpl() { }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkCollisionHit() { return Config::IsCollisionHit; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkCollisionAttack() { return Config::IsCollisionAttack; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkCollisionCatch() { return Config::IsCollisionCatch; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkGimmick() { return Config::IsGimmick; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkStatus() { return Config::IsStatus; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkAnimCmd() { return Config::IsAnimCmd; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkDamage() { return Config::IsDamage; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkLink() { return Config::IsLink; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkSituation() { return Config::IsSituation; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkModel() { return Config::IsModel; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkMotion() { return Config::IsMotion; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkArticle() { return Config::IsArticle; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkItemManage() { return Config::IsItemManage; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkCapture() { return Config::IsCapture; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkCollisionShield() { return Config::IsCollisionShield; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkCollisionReflector() { return Config::IsCollisionReflector; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkCollisionAbsorber() { return Config::IsCollisionAbsorber; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkCollisionSearch() { return Config::IsCollisionSearch; }
template <class Config>
bool soEventObserverRegistrationDescTmpl<Config>::checkTurn() { return Config::IsTurn; }
#endif
