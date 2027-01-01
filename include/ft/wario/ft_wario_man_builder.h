#pragma once

// Builder view of ftWarioMan for ft_wario_man.cpp only (ft_wario.h keeps the Fighter-based declaration for the
// status units, which cannot coexist with the builder headers).
#define FT_WARIO_MAN_REAL_ACCESSER
#include <ft/wario/ft_wario_builder.h>

// Wario-Man dispatches the same custom kinetic modes as Wario (changeKinetic/changeKineticSub close the unit).
class ftWarioManKineticTransactor {
public:
    static void changeKinetic(int mode, void* pools, soModuleAccesser* acc);
    static void changeKineticSub(bool*, void* pools, Vec2f* speed, soModuleAccesser* acc);
};

// Wario-Man shares Wario's module set, with his own kinetic transactor and a smaller article builder (the bike only).
#ifdef FT_WARIO_ARTICLE_POOLS
#include <ft/wario/ft_wario_man_article_pools.h>
typedef ftWarioManArticleManageModuleBuilder ftWarioManGenerateArticleManageModuleBuilder;
#else
typedef ftOpaqueGenerateArticleManageModuleBuilder<0x2B1C, Fighter_WarioMan> ftWarioManGenerateArticleManageModuleBuilder;
#endif

class ftWarioManBuildConfig : public ftWarioBuildConfig {
public:
    typedef soKineticModuleBuildConfigMediator<soKineticModuleGenericImpl, FT_KINETIC_MEDIATOR_T(ftWarioManKineticTransactor, ftKineticTransactor) > KineticModuleBuildConfig;
    typedef ftWarioManGenerateArticleManageModuleBuilder GenerateArticleManageModuleBuilder;
};

static_assert(sizeof(ftFighterBuilder<ftWarioManBuildConfig>) == 0xB23C, "Wario-Man builder extent");
class ftWarioMan : public ftFighterBuilder<ftWarioManBuildConfig> {
    soArrayContractibleTable<const soStatusData> m_statusDataTable; // +0xB23C
public:
    ftWarioManDataView* m_extendParam; // 0xB24C
    soAnimObj m_animObj;                          // 0xB250 the Waft gauge animation

    ftWarioMan(s32 entryId,
               Heaps::HeapType instHeap,
               Heaps::HeapType nwModelInstHeap,
               Heaps::HeapType nwMotionInstHeap);
    virtual ~ftWarioMan() { }
    ftWarioExtendParam* getExtendParam();
    virtual void onActivate();
    virtual void onDeactivate();
    virtual void onStart(int startKind);
    virtual void toDead(Dead::Reason deadReason);
    virtual void onDeadEnd();
    virtual u32 getChangeSucceedOption() { return 0x7FAD; }
    // Wario-Man cannot turn metal or swap hearts (map names ftWarioMan::setMetal / isHeartSwapEnableCondition).
    virtual bool setMetal(bool setStatus, float health, int unk3) { return false; }
    virtual bool isHeartSwapEnableCondition() const { return false; }
    virtual void notifyEventCollisionSearch(soCollisionLog*, soModuleAccesser*);
    virtual void notifyEventLink(soLinkEventArgs* args, soModuleAccesser* moduleAccesser, StageObject* sender, int unk4);
    virtual void notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser);
    virtual void notifyEventOnDamage(soDamage* damage, bool unk1, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3);
    virtual void change(void* unk1, int unk2);
    virtual void setupChangeSucceedWork(void* changeSucceedWork);
    virtual void changeSucceedCore(const void* changeSucceedWork, int unk2);
    virtual void processUpdate();
    virtual void processFixPosition();
};
static_assert(sizeof(ftWarioMan) == 0xB278, "Wario-Man allocation size is wrong!");
