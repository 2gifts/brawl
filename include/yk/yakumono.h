#pragma once

// Local shadow: adds verified Yakumono attack and facing setters.

#include <StaticAssert.h>
#include <so/area/so_area_module_impl.h>
#include <so/collision/so_collision_hit_part.h>
#include <so/collision/so_collision_log.h>
#include <so/stageobject.h>
#ifdef YK_YAKUMONO_PARTS
#include <so/event/so_event_system.h>
#include <so/glow/so_glow_module_simple.h>
#include <so/model/so_model_module_simple.h>
#include <so/posture/so_posture_module_simple.h>
#include <so/situation/so_situation_module_impl.h>
#include <so/team/so_team_impl.h>
#include <so/team/so_team_module_impl.h>
#include <yk/yk_effect_module_impl.h>
#endif
#include <types.h>

class grYakumono;
class soDamage;
class soDamageAttackerInfo;

struct ykDataGroup {
    u32 m_hitGroupIndex;
    soSet<soCollisionHitData::Simple>* m_hitDataSimpleSet;
    soSet<soCollisionHitData>* m_hitDataSet;

#ifdef YK_DATA_INLINE_CTOR // defined by the units whose RELs construct these inline (the members are cleared)
    ykDataGroup() : m_hitGroupIndex(0), m_hitDataSimpleSet(NULL), m_hitDataSet(NULL) { }
#endif
};

struct ykData {
    int m_dataGroupNum;
    ykDataGroup* m_dataGroups;

#ifdef YK_DATA_INLINE_CTOR
    ykData() : m_dataGroupNum(0), m_dataGroups(NULL) { }
#else
    ykData();
#endif
    inline ykData(int numDataGroups, ykDataGroup* dataGroups) {
        m_dataGroupNum = numDataGroups;
        m_dataGroups = dataGroups;
    }
};

struct ykAreaData : ykData {
    soSet<soAreaData>* m_areaDataSet;
};

// HYPOTHESIS: what a stage gimmick hands to its Yakumono when it creates it (the gimmick, its model, a flag word, the
// position the hit areas follow and the gimmick's work area). Only the layout is verified.
struct ykInitInfo {
    grYakumono* m_ground;
    void* m_node;
    int m_unk8;
    Vec3f* m_pos;
    void* m_work;
};

class Yakumono : public StageObject, public soCollisionAttackEventObserver {
public:
    // HYPOTHESIS: the four trailing arguments are module placeholders (sora_melee's unnamed null module singletons).
    Yakumono(ykInitInfo* info, const char* name, soCollisionAttackModule* attackModule, void* nullA, void* nullB,
             void* nullC, void* nullD);
    void postInitialize();
    void activate(Vec3f* pos, float lr, float unk);
    void setAttack(int index, int groupIndex, soCollisionAttackData* attackData);
    void setLr(float lr);
    void deactivate();
    void onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo);
    void clearAttackerInfo();
    void setAttackSize(int index, float size);
    void setAttackTargetCategory(int index, soCollision::CategoryMask categoryMask);
    void clearAttackAll();
    void clearAttack(int index);
    void setSleepAttackAll(bool sleep);
    void setSleepHitAll(bool sleep);
    void setHitStatus(u32 partIndex, int status, u32 groupIndex);
    void setGlobalOffset(u8 offset, u32 groupIndex);
    void setOffset(Vec3f* offsetPos, int index);
    void setPos(Vec3f* pos);
    void setScale(float scale);
    float getDamage();
    void setAreaShape(int index, float* unk2, float* unk3);
    void setAreaSleep(u32 sleep);
    void setAreaEnable(u32 enable, int index, int unk);
    int getAreaID(int index);
    int getEventManageID();
    void setSituationKind(int situationKind);
    void setCollisionHitOpponentCategory(int unk1, bool unk2);
    void setCollisionHitSelfCatagory(soCollision::Category category);
    void setReactionFrame(int reactionFrame);
    void setTeamOwnerId(int teamOwnerId);
    void setTeam(int teamId);
    int getTeam();

    virtual void processFixPosition();
    virtual void processPreCollision();
    virtual void renderDebug();
    virtual ~Yakumono();
#ifdef YK_STAGE_FULL
    virtual void updatePosture(bool) { }
    virtual soKind soGetKind() { return StageObject_Yakumono; }
    virtual int soGetSubKind() { return -1; }
#else
    virtual void updatePosture(bool);
    virtual soKind soGetKind();
    virtual int soGetSubKind();
#endif
    virtual void updateNodeSRT();

    virtual float getAttackPosX(int index);
    virtual float getHitPosX(int index);
#ifdef YK_STAGE_FULL
    virtual void initAttackPosXWork(int unk1, int unk2) { }
    virtual void initHitPosXWork(int unk1, int unk2) { }
#else
    virtual void initAttackPosXWork(int unk1, int unk2);
    virtual void initHitPosXWork(int unk1, int unk2);
#endif
    virtual void presentEventGimmick(soGimmickEventArgs* eventInfo, int sendID);

    virtual void notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser);
    virtual bool notifyEventCollisionAttackCheck(u32 flags);

    grYakumono* m_ground;
    float m_collisionPower; // +0x74, HYPOTHESIS name: the attack power last handed to the ground (reset to 0 after each frame)
    soCollisionLog m_collisionLog;
    bool m_syncAttackPosX : 1; // +0xa4 (MSB first), HYPOTHESIS names: processPreCollision feeds the attack / hit parts the posture X
    bool m_syncHitPosX : 1;
    char _a5[3];
    soModuleAccesser moduleAccesser;
    ykData* m_data;
#ifdef YK_YAKUMONO_PARTS // defined by yakumono.cpp: the members its methods reach, instead of the spacer
    soInstanceManagerSimpleEntity<soEventUnit*, soArrayVector<soInstanceUnit<soEventUnit*>, 4> > m_eventUnitList;
    soEventManageModuleImpl m_eventManageModule;
    soEventUnitWithWorkArea<soCollisionHitEventObserver, 1> m_hitEventUnit;
    soEventUnitWithWorkArea<soCollisionAttackEventObserver, 1> m_attackEventUnit;
    soModelModuleSimple m_modelModule;
    soPostureModuleSimple m_postureModule;
    soTeamImpl m_team;
    soTeamModuleImpl m_teamModule;
    soSituationModuleImpl m_situationModule;
    ykEffectModuleImpl m_effectModule;
    soGlowModuleSimple m_glowModule;
#else
    char _spacer[457];
    char _pad[3];
#endif
};
static_assert(sizeof(Yakumono) == 856, "Class is wrong size!");
