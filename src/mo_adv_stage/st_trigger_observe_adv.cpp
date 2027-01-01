#define ST_OBS_TRIGGER_INLINE
#define GF_AREA_EVENT_RECIVER_PURE // BYTES: this unit carries the vtable of gfAreaEventReciver
#define ST_OBS_TRIGGER_ADV_CLASSES_LOCAL // BYTES: the key and truck classes are defined below, after the enemy check (vtables and RTTI are placed in reverse definition order)
#include <it/it_manager.h>
#include <it/item.h>
#include <snd/snd_system.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <st/st_trigger.h>
#include <st/st_trigger_observe.h>
#include <types.h>

// sora_melee functions without names in our symbols (map: stTrigger::checkEnemyAddDead,
// stTriggerMng::unValidItemCreate, stTriggerMng::checkGimmickInfofromAreaID).
// TODO: clean up - declare them as members once their sora_melee units are decompiled.
extern "C" bool fn_27_2340A0(stTrigger* trigger);

// Two header-level records {0xFF, 0} and {0xFF, 1} that every unit of this kind carries (see st_adv_versus_item_drop.cpp).
// HYPOTHESIS: their type and names; only the values are known.
struct stAdvTriggerEntry {
    int m_id;
    int m_flag;
    stAdvTriggerEntry(int id, int flag) : m_id(id), m_flag(flag) { }
};
static stAdvTriggerEntry s_triggerEntry0(0xFF, 0);
static stAdvTriggerEntry s_triggerEntry1(0xFF, 1);

// The gimmick information stTriggerMng::checkGimmickInfofromAreaID fills (0x14 bytes, the kind is the u16 at 0x2).
// HYPOTHESIS: the names.
struct stGimmickInfo {
    u16 m_unk0;
    u16 m_kind;
    u8 m_unk4[0x10];
};

// The kind of an area as the receivers read it (a signed bit field in the last byte of the word at 0x1C).
// TODO: clean up - gfArea declares that byte as padding.
struct gfAreaGroupView {
    u8 m_unk0[0x1C];
    int m_flags : 24;
    int m_kind : 8;
};

// The fields of an item the key receiver reads.
// TODO: clean up - name them in BaseItem.
struct BaseItemKeyView {
    u8 m_unk0[0x8C0];
    int m_kind;           // 0x8C0
    u8 m_unk8C4[0x3D28 - 0x8C4];
    int m_genId;          // 0x3D28
};

// The callback that sets its trigger when the enemies of a trigger are dead.
class stObsTriggerEnemyDeadCheck : public stObsTriggerCB {
public:
    stTrigger* m_enemyTrigger; // 0x10

    stObsTriggerEnemyDeadCheck(bool* flag, stTrigger* enemyTrigger);
    virtual void userProc();
    virtual gfArea* getAreaPointer() { return NULL; }
    virtual bool getAreaID(int* areaID) { return false; }
    virtual void setAreaSleep(bool isSleep) { }
};

// The area event receivers of the key and truck area triggers: they set the trigger flag when an area of the right
// group enters.
class stAreaEventReciverKeyTrigger : public gfAreaEventReciver {
public:
    bool* m_flag;                // 0x4
    stObsTriggerArea* m_owner;   // 0x8
    virtual void reciveEvent(const gfArea* area, const gfArea* other);
};

class stObsTriggerKeyArea : public stObsTriggerArea {
public:
    stAreaEventReciverKeyTrigger m_reciver; // 0x3C

    stObsTriggerKeyArea(bool* flag, bool unkC);
    virtual ~stObsTriggerKeyArea();
    void createArea(stGimmickAreaData* areaData, Vec2f pos);
};
static_assert(sizeof(stObsTriggerKeyArea) == 0x48, "Class is wrong size!");

class stAreaEventReciverTruckTrigger : public gfAreaEventReciver {
public:
    bool* m_flag;                // 0x4
    stObsTriggerArea* m_owner;   // 0x8
    virtual void reciveEvent(const gfArea* area, const gfArea* other);
};

class stObsTriggerTruckArea : public stObsTriggerArea {
public:
    stAreaEventReciverTruckTrigger m_reciver; // 0x3C

    stObsTriggerTruckArea(bool* flag, bool unkC);
    virtual ~stObsTriggerTruckArea();
    void createArea(stGimmickAreaData* areaData, Vec2f pos);
};

stObsTriggerEnemyDeadCheck::stObsTriggerEnemyDeadCheck(bool* flag, stTrigger* enemyTrigger) : stObsTriggerCB(flag, false) {
    m_enemyTrigger = enemyTrigger;
}

void stObsTriggerEnemyDeadCheck::userProc() {
    if (m_enemyTrigger == NULL) {
        *unk8 = true;
    } else if (fn_27_2340A0(m_enemyTrigger)) {
        *unk8 = true;
    }
}

void stAreaEventReciverKeyTrigger::reciveEvent(const gfArea* area, const gfArea* other) {
    if (reinterpret_cast<const gfAreaGroupView*>(other)->m_kind == 3) {
        BaseItem* item = itManager::getInstance()->getItemFromAreaId(other->m_id);
        if (item != NULL && reinterpret_cast<BaseItemKeyView*>(item)->m_kind == 0x47) {
            g_stTriggerMng->unValidItemCreate(reinterpret_cast<BaseItemKeyView*>(item)->m_genId);
            item->remove();
            m_owner->setAreaSleep(true);
            *m_flag = true;
            g_sndSystem->playSE(static_cast<SndID>(0x2277), -1, 0, 0, -1);
        }
    }
}

stObsTriggerKeyArea::stObsTriggerKeyArea(bool* flag, bool unkC) : stObsTriggerArea(flag, unkC) {
    m_reciver.m_flag = flag;
    m_reciver.m_owner = this;
}

stObsTriggerKeyArea::~stObsTriggerKeyArea() { }

void stObsTriggerKeyArea::createArea(stGimmickAreaData* areaData, Vec2f pos) {
    stObsTriggerArea::createArea(areaData, pos);
    if (m_gimmickAreaData.m_checkTargetGroup != 0) {
        getAreaPointer()->setEventReciver(&m_reciver);
    }
}

void stAreaEventReciverTruckTrigger::reciveEvent(const gfArea* area, const gfArea* other) {
    if (reinterpret_cast<const gfAreaGroupView*>(other)->m_kind == 2) {
        stGimmickInfo info;
        memset(&info, 0, sizeof(info));
        g_stTriggerMng->checkGimmickInfofromAreaID(other->m_id, reinterpret_cast<stTriggerGimmickInfo*>(&info));
        if (info.m_kind == 0x3B) {
            *m_flag = true;
        }
    }
}

stObsTriggerTruckArea::stObsTriggerTruckArea(bool* flag, bool unkC) : stObsTriggerArea(flag, unkC) {
    m_reciver.m_flag = flag;
    m_reciver.m_owner = this;
}

stObsTriggerTruckArea::~stObsTriggerTruckArea() { }

void stObsTriggerTruckArea::createArea(stGimmickAreaData* areaData, Vec2f pos) {
    stObsTriggerArea::createArea(areaData, pos);
    if (m_gimmickAreaData.m_checkTargetGroup != 0) {
        getAreaPointer()->setEventReciver(&m_reciver);
    }
}
