#pragma once

#include <ft/ft_event_unit_instance.h>
#include <ft/ft_transactor.h>
#include <so/situation/so_situation_event_presenter.h>
#include <so/so_array.h>
#include <types.h>

class soArticle;
class soModuleAccesser;
// BYTES: complete the pointer array base before the dynamic group and unit for RTTI order.
static_assert(sizeof(soArrayVectorAbstract<soArticle*>) == 8, "Article vector base extent");
class soCollisionLog;
class soCollisionAttackModule;
class soDamage;
class soStatusData;
class soEventUnit;
namespace nw4r { namespace g3d { class ScnMdl; } }

// The article units of the dynamic article mediator (the code is in sora_melee: so_article_dynamic_unit.o).
// HYPOTHESIS: layout from the copy assignment (word 0, word 3, then 20 words); the words in between are not copied.
class soArticleDynamicUnit {
    struct Rest {
        u32 words[20];
    };
    u32 m_id;
    u32 unk4;
    u32 unk8;
    u32 m_word3;
    Rest m_rest;
public:
    soArticleDynamicUnit();
    ~soArticleDynamicUnit();
    soArticleDynamicUnit& operator=(const soArticleDynamicUnit& other) __attribute__((never_inline));
};
static_assert(sizeof(soArticleDynamicUnit) == 0x60, "soArticleDynamicUnit is the wrong size");

// One group of the dynamic article mediator (so_article_dynamic_group.o).
// HYPOTHESIS: the group is an event unit record (its assignment is the one of soInstanceUnit<soEventUnit*>); the record's
// element is the list of the group's units.
class soArticleDynamicGroup : public soInstanceUnit<soEventUnit*> {
public:
    soArticleDynamicGroup();
    ~soArticleDynamicGroup();
    void setUnitList(soArrayVectorAbstract<soArticleDynamicUnit>* units);
};
static_assert(sizeof(soArticleDynamicGroup) == 8, "soArticleDynamicGroup is the wrong size");

// Hands the copy ability's articles out (so_article_dynamic_mediator.o).
// HYPOTHESIS: the virtual order is fitted to the slots the copy ability module calls (slot 6 deactivate, slot 11
// setAutoRecycle); the others are only placed.
class soArticleTransactor;
class wnArticleList;
class soArticleDynamicMediator {
public:
    soArticleDynamicMediator(soArrayVectorAbstract<soArticleDynamicGroup>* groups);
    virtual ~soArticleDynamicMediator();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void deactivate();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void setAutoRecycle(bool autoRecycle);
private:
    u8 m_storage[0x18];
public:
    void entryRange(s32 groupId, s32 unitId, soArray<soArticle*>* articles);
    void disposeGroup(s32 groupId);
    wnArticleList* getArticleArray(s32 groupId, s32 articleId);
    bool hasGroup(s32 groupId);
    void setCurrentGroup(s32 groupId);
    void setActivateTransactor(soArticleTransactor* transactor);
    void setOperateTransactor(soArticleTransactor* transactor);
    s32 getArrayNum();
    s32 getGroupId(s32 index);
};

// The two interfaces the copy ability module implements for the mediator.
class soArticleActivateTransactor {
public:
    virtual bool activeArticle(soArticle* article, soModuleAccesser* moduleAccesser);
};
class soArticleOperateTransactor {
public:
    virtual bool shootArticle(soArticle* article, soModuleAccesser* moduleAccesser);
};

struct soModelInfo {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u8 unk10;
    soModelInfo() { init(); }
    void init() __attribute__((never_inline));
};

// One weapon (article) of a copy ability, 12 bytes.
struct ftKirbyCopyAbilityWeaponInfo {
    int unk0;
    int unk4;
    int articleId;
};

// One entry of the table of copy abilities (16 bytes, indexed by copy kind).
struct ftKirbyCopyAbilityInfo {
    const ftKirbyCopyAbilityWeaponInfo* weapons;
    int count;
    int fileIndex;
    bool changesModel; // Kirby takes a new body model (with its motions, visibility and nodes) instead of a hat article
    const ftKirbyCopyAbilityWeaponInfo& getWeaponInfo(int index) const __attribute__((never_inline));
};

// HYPOTHESIS: the record getKirbyBinData returns: the two disguise command lists of a copied ability.
class acAnimCmdConv;
struct ftKirbyBinData {
    const acAnimCmdConv* const* commands0;
    s32 count0;
    const acAnimCmdConv* const* commands1;
    s32 count1;
};

class ftKirbyCopyAbilityModule : public soArticleActivateTransactor, public soArticleOperateTransactor {
    soModuleAccesser* m_moduleAccesser;                  // +0x08
    soArticleDynamicMediator m_mediator;                 // +0x0C
    soArrayVector<soArticleDynamicGroup, 7> m_groups;    // +0x28
    soArrayVector<soArticleDynamicUnit, 4> m_units[7];   // +0x6C
    // BYTES: complete the article pointer vector after the two mediator vectors for vtable and thunk order.
    typedef soArrayVector<soArticle*, 24> ArticleArray;
    static_assert(sizeof(ArticleArray) == 0x6C, "Article array extent");
    // Kirby's own model and animation state while a copy ability replaces them.
    nw4r::g3d::ScnMdl* m_scnMdl;                         // +0xB40
    soModelInfo m_modelInfo;                             // +0xB44
    void* m_anmObjChrBlend;                              // +0xB58
    void* m_animObjCacheModule;                          // +0xB5C
    s32 m_copyKind;                                      // +0xB60
public:
    ftKirbyCopyAbilityModule(soModuleAccesser* moduleAccesser);
    ~ftKirbyCopyAbilityModule();
    // HYPOTHESIS: the mediator sits in the module accesser of the owner (the module accesser reaches it through the article module).
    static const ftKirbyCopyAbilityInfo* getCopyAbilityInfo(int copyKind);
    void prepareCopyAbility(int copyKind);
    // Puts copyKind's ability on, or takes the current one off (-1).
    void changeCopyAbility(int copyKind, int playerNo, bool spycloak, int resetMotion);
    static int getCopyTopStatusKind(int copyKind);
    int getCopyKind() const { return m_copyKind; }
    ftTransactor* getCopyAbilityProcess();
    void disposeCopyAbilityAll();
    void disposeCopyAbility(int copyKind);
    virtual bool activeArticle(soArticle* article, soModuleAccesser* moduleAccesser);
    virtual bool shootArticle(soArticle* article, soModuleAccesser* moduleAccesser);
    void notifyEventChangeSituation(SituationKind kind, SituationKind prevKind);
    void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    void notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, soCollisionLog* collisionLog, int groupIndex, float posX, float posY);
    bool notifyEventCollisionShieldCheck();
    void notifyEventCollisionSearch(soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    bool notifyEventCollisionSearchCheck();
    void notifyEventCollisionAttackFighter(float power, soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    bool notifyEventCollisionAttackCheck(u32 flags);
    void notifyEventOnDamage(soDamage* damage, bool reaction, soModuleAccesser* moduleAccesser);
    void notifyArticleEventEject(int articleId, int event, int* article);
    void processUpdate();
    void processCollision();
    void processFixPosition();
};
