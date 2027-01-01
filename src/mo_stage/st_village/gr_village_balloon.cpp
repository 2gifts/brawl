#define YK_STAGE_NO_BIND_TAIL // BYTES: the vtable of soDamageTransactorNull stops at checkDownDamage in this REL (see so_damage_transactor_actor.h)
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_CLTARGET_4_FIRST // the clTarget constructor writes the second member first in this REL
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member
#define SO_COLLISION_GROUP_MEMBERWISE_PAIRS // BYTES: the original copies eight word pairs of the group as two-word aggregates
#define IP_NULL_INPUT_CONT_NO // IpNull inherits Input's inline getContNo in this REL, so the vtable of Input is local
#define SO_COLLISION_SEARCH_GROUP_VECTOR_FIRST // BYTES: the group vector is instantiated before the attack parts in this REL (see so_collision_search_module_impl.h)
#define GR_UNIT_CLASS_FIRST // BYTES: the stage class is defined before the so/yk classes (their weak vtables and RTTI come first in .data)
#define SO_ARRAY_VECTOR_CTORS_FIRST // BYTES: weak order of the vector members (see so_array.h)
#define SO_ARRAY_VECTOR_NATIVE // BYTES: native declaration order of the array overriders
#define SO_ARRAY_NULL_IN_CLASS // BYTES: the null array's members come out before the vectors' (see so_array.h)
#define SO_COLLISION_ATTACK_BUILD_CONFIG_CTOR_OUT_OF_CLASS // BYTES: weak order of the attack-object arrays (see so_collision_attack_module_impl.h)
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS // BYTES: the event unit wrappers' RTTI come with the template instances (see so_event_presenter.h)
#define SO_COLLISION_ATTACK_OBSERVER_ADD_LATE // BYTES: ... the attack observer's one last of all

#define SO_COLLISION_HIT_BUILD_CONFIG_CTOR_OUT_OF_CLASS
#define YK_DAMAGE_ARRAY_TOP_LEVEL
#define SO_DAMAGE_IMPLICIT_DTOR
// BYTES: the original declares these two array templates first: the template sweep then emits the array base
// destructors (referenced only by their vtables) with the other destructors, template by template.
template <class T> class soArrayFixed;
template <class T> class soArrayContractible;

#include <types.h>
template <u32 N> struct ykDamageArray;
#include <st_village/gr_village.h>
#include <so/so_array.h>

// BYTES: never called (no code). The original instantiates these array classes first, in this order: their RTTI follow
// the vector instances in .data in reverse order, and the isEmpty copies of the fixed arrays come out in the same order
// (template instantiation order, as so_motion_module_impl's instantiateMotionChangeParams).
class soCollisionGroup;
class soCollisionHitPart;
class soCollisionHitGroup;
class soCollisionAttackPart;
class soCollisionAttackAbsolute;
class clTarget;
class soDamage;
inline s32 instantiateGroupArray(soArray<soCollisionGroup>* array) { return array->size(); }
inline s32 instantiateHitPartArray(soArray<soCollisionHitPart>* array) { return array->size(); }
inline s32 instantiateHitGroupArray(soArray<soCollisionHitGroup>* array) { return array->size(); }
inline s32 instantiateTargetArray(soArray<clTarget>* array) { return array->size(); }
#include <so/collision/so_collision_hit_part.h> // BYTES: the hit part (its target vector) between the hit and attack arrays
inline s32 instantiatePartArray(soArray<soCollisionAttackPart>* array) { return array->size(); }
inline s32 instantiateAbsoluteArray(soArrayNull<soCollisionAttackAbsolute>* array) { return static_cast<soArray<soCollisionAttackAbsolute>*>(array)->size(); }
#include <so/collision/so_collision_attack_part.h> // BYTES: ... the attack part (its target vector) before the damage array
inline s32 instantiateDamageArray(soArray<soDamage>* array) { return array->size(); }

// BYTES: the so classes in the original's definition order (their RTTI and vtables are placed in reverse order)
#include <so/event/so_event_system.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <ip/input.h>
#include <ip/ip_null.h>
#include <so/link/so_link_event_presenter.h>
#include <so/stageobject.h>
#include <so/damage/so_damage_transactor_actor.h>
#include <so/damage/so_damage_transactor_null.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/so_module_accesser.h>
#include <yk/yakumono.h>

// BYTES: never called (no code; type record order, as so_motion_module_impl's instantiateMotionChangeParams). In this
// REL the anim command wrapper's RTTI comes right after the yakumono's ...
inline soEventUnitWrapper<soAnimCmdEventObserver>* toAnimCmdWrapper(soEventUnit* unit) { return dynamic_cast<soEventUnitWrapper<soAnimCmdEventObserver>*>(unit); }
// ... and the link wrapper is instantiated here, ahead of the attack part vector (its RTTI follows that vector's).
inline u32 sizeOfLinkWrapper() { return sizeof(soEventUnitWrapper<soLinkEventObserver>); }
// ... then the abstract vectors, before the vectors themselves (their RTTI follow the four vectors' as a block).
inline u32 sizeOfAbstractVectors() {
    return sizeof(soArrayVectorAbstract<soCollisionAttackPart>) + sizeof(soArrayVectorAbstract<soCollisionHitPart>) +
           sizeof(soArrayVectorAbstract<soCollisionHitGroup>) + sizeof(soArrayVectorAbstract<soDamage>);
}

#include <yk/yk_normal.h>
#include <yk/yk_no_hit_normal.h>
#include <ec/ec_mgr.h>
#include <gf/gf_model.h>
#include <gm/gm_global.h>
#include <gr/gr_calc_world_callback.h>
#include <it/it_manager.h>
#include <math.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <so/so_external_value_accesser.h>
#include <st/stage.h>
#include <st_village/gr_village.h>
#include <st_village/st_village.h>

// itKind::gmCheckGlobalItemSwitch (main, unnamed): whether the item may appear in the match
extern "C" bool fn_8005136C(int kind);
// HYPOTHESIS: lets the item fall with the given speed (sora_melee, unnamed); the direction is passed in f1

grVillageBalloon* grVillageBalloon::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grVillageBalloon* ground = new (Heaps::StageInstance) grVillageBalloon(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grVillageBalloon::grVillageBalloon(const char* taskName) : grVillageGuestPathMove(taskName) {
    m_balloonMotion = 4;
    m_itemId = 0;
    m_posBalloon.m_x = 0.0f;
    m_posBalloon.m_y = 0.0f;
    m_posBalloon.m_z = 0.0f;
    m_wait = 0.0f;
    m_nodeItem = 0;
    m_itemMake = 0;
    m_hasHit = 0;
    unk1EA = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_hitSet = NULL;
    m_dataGroup = NULL;
    m_data = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
}

grVillageBalloon::~grVillageBalloon() {
    if (m_hitData != NULL) {
        delete m_hitData;
    }
    m_hitData = NULL;
    if (m_hitSimple != NULL) {
        delete m_hitSimple;
    }
    m_hitSimple = NULL;
    if (m_hitSet != NULL) {
        delete m_hitSet;
    }
    m_hitSet = NULL;
    if (m_dataGroup != NULL) {
        delete m_dataGroup;
    }
    m_dataGroup = NULL;
    if (m_data != NULL) {
        delete m_data;
    }
    m_data = NULL;
}

// The balloon carries an item (a bob-omb); it is made when the balloon starts to fly and follows the balloon.
void grVillageBalloon::processFixPosition() {
    if (m_itemMake == 1 && g_GameGlobal->isPrevJustGameFrame()) {
        m_itemMake = 0;
        itManager* manager = itManager::getInstance();
        if (manager != NULL) {
            Vec3f pos;
            getNodePosition(&pos, 0, m_nodeItem);
            pos.m_y -= 5.0f;
            pos.m_z += 0.5f;
            BaseItem* item = manager->createItem(static_cast<itKind>(0x40), 5000, -1, NULL, 0, 0xFFFF, 0, 0xFFFF);
            if (item != NULL) {
                item->have(-1, 0, -1);
                item->setVanishMode(false);
                item->warp(&pos);
                m_itemId = item->m_instanceId;
            }
        }
    }
}

// The sound follows the balloon, and so does the item (held a little below the balloon).
void grVillageBalloon::updateYakumono(float deltaFrame) {
    if (m_hasHit == 1) {
        Vec3f pos;
        getNodePosition(&pos, 0, m_nodeIndex);
        m_balloonSnd.setPos(&pos);
        if (m_itemId != 0) {
            itManager* manager = itManager::getInstance();
            if (manager != NULL) {
                BaseItem* item = manager->getItemFromInstanceId(m_itemId);
                if (item != NULL) {
                    getNodePosition(&pos, 0, m_nodeItem);
                    pos.m_y -= 5.0f;
                    pos.m_z += 0.5f;
                    item->warp(&pos);
                }
            }
        }
    } else {
        setHit();
        if (m_yakumono != NULL) {
            m_hasHit = 1;
        }
    }
}

// The balloon starts at the beginning of its path, waits, then flies (the motions 0 - 2 are the ways it can wave; 3 is the pop).
void grVillageBalloon::updateMove(float deltaFrame) {
    stVillageData* data = static_cast<stVillageData*>(getStageData());
    if (data != NULL) {
        m_timer -= deltaFrame;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
        switch (m_state) {
        case 0:
            setMotion(4, false, true, NULL);
            setVisibility(0);
            disableHit(0, 0);
            if (m_first == 1) {
                m_timer = data->balloonFirstSpawn;
                m_first = 0;
            } else {
                m_timer = data->balloonRespawnMin + (data->balloonRespawnMax - data->balloonRespawnMin) * randf();
            }
            m_motionRatio = data->unk28;
            m_wait = data->unk2C;
            if (m_itemId != 0) {
                u32 itemId = m_itemId;
                m_itemId = 0;
                itManager* manager = itManager::getInstance();
                if (manager == NULL) {
                    return;
                }
                BaseItem* item = manager->getItemFromInstanceId(itemId);
                if (item == NULL) {
                    return;
                }
                manager->removeItem(item);
            }
            m_state = 1;
            break;
        case 1:
            if (m_timer == 0.0f) {
                m_state = 3;
            }
            break;
        case 3: {
            if (randf() < data->unk24) {
                if (m_motionRatio > 0.0f) {
                    m_motionRatio *= -1.0f;
                }
            } else if (m_motionRatio < 0.0f) {
                m_motionRatio *= -1.0f;
            }
            float r = randf();
            u8 motion;
            if (r < 0.33333334f) {
                motion = 0;
            } else if (r < 0.6666667f) {
                motion = 1;
            } else {
                motion = 2;
            }
            if (motion != m_balloonMotion) {
                setMotion(motion, true, true, &m_frameCount);
                if (m_motionRatio > 0.0f) {
                    m_frame = 0.0f;
                } else if (m_motionRatio < 0.0f) {
                    m_frame = m_frameCount;
                }
                m_balloonMotion = motion;
                enableHit(0, 0);
                if (g_GameGlobal->m_modeMelee != NULL) {
                    if (g_GameGlobal->m_modeMelee->m_meleeInitData.m_itemFrequency != 0 && fn_8005136C(0x40) == 1) {
                        m_itemMake = 1;
                    }
                    m_state = 4;
                }
            }
            break;
        }
        case 4:
            if (!m_isVisible) {
                setVisibility(1);
            }
            if (m_wait == 0.0f) {
                getNodePosition(&m_posBalloon, 0, m_nodeIndex);
                setMotion(3, false, true, &m_frameCount);
                if (m_motionRatio < 0.0f) {
                    m_motionRatio *= -1.0f;
                }
                disableHit(0, 0);
                m_balloonSnd.playSE(snd_se_stage_Village_baloon, 0, 0, -1);
                if (m_itemId != 0) {
                    u32 itemId = m_itemId;
                    m_itemId = 0;
                    itManager* manager = itManager::getInstance();
                    BaseItem* item = manager->getItemFromInstanceId(itemId);
                    if (item == NULL) {
                        return;
                    }
                    Vec3f speed(0.0f, 0.0f, 0.0f);
                    item->fall(&speed, soExternalValueAccesser::getLr(item));
                    item->setVanishMode(true);
                }
                m_state = 9;
            } else if (m_motionRatio > 0.0f && getMotionFrame(0) < m_frame) {
                m_state = 0;
            } else if (m_motionRatio < 0.0f && getMotionFrame(0) > m_frame) {
                m_state = 0;
            } else {
                m_frame = getMotionFrame(0);
            }
            break;
        case 9:
            if (getMotionFrame(0) >= m_frameCount) {
                setVisibility(0);
                m_state = 0;
            }
            break;
        }
    }
}

void grVillageBalloon::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex = m_nodeIndex;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = calcWorldCallBack->m_nodeCallbackDatas[0].m_nodeIndex;
            }
            switch (m_state) {
            case 9: {
                calcWorldCallBack->m_numNodeCallbackData = 1;
                grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
                data->m_pos.m_x = m_posBalloon.m_x;
                data->m_pos.m_y = m_posBalloon.m_y;
                data->m_pos.m_z = m_posBalloon.m_z;
                break;
            }
            default:
                calcWorldCallBack->m_numNodeCallbackData = 0;
                break;
            }
        }
    }
}

bool grVillageBalloon::setNode() {
    bool result = grGimmick::setNode();
    getNodeIndex(&m_nodeItem, 0, "ItemPoint");
    return result;
}

// The hit object of the balloon: one hit sphere (size 7) on the node of the balloon.
void grVillageBalloon::setHit() {
    m_hitData = new (Heaps::StageInstance) soCollisionHitData;
    m_hitSimple = new (Heaps::StageInstance) soCollisionHitData::Simple;
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;

    m_hitData->m_startOffsetPos.m_x = 0.0f;
    m_hitData->m_startOffsetPos.m_y = 1.5f;
    m_hitData->m_startOffsetPos.m_z = 0.0f;
    m_hitData->m_endOffsetPos.m_x = 0.0f;
    m_hitData->m_endOffsetPos.m_y = 1.5f;
    m_hitData->m_endOffsetPos.m_z = 0.0f;
    m_hitData->m_size = 7.0f;
    m_hitData->m_shapeType = soCollision::Shape_Capsule;
    *m_hitSimple = *m_hitData;
    m_hitSimple->m_height = soCollisionHitData::Height_Low;
    m_hitSimple->m_nodeIndex = m_nodeIndex;
    m_hitSet->m_elements = m_hitSimple;
    m_hitSet->m_size = 1;
    m_dataGroup->m_hitDataSimpleSet = m_hitSet;
    m_dataGroup->m_hitGroupIndex = 0;
    m_data->m_dataGroupNum = 1;
    m_data->m_dataGroups = m_dataGroup;

    ykInitInfo info = { 0, 0, 0x10, 0, 0 };
    info.m_ground = this;
    info.m_node = ykDynamicCastScnMdl(m_sceneModels[0]);
    Vec3f pos = getPos();
    info.m_pos = &pos;
    info.m_work = m_data;
    typedef ykNormal<soCollisionAttackModuleBuildConfigNull,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

// A fighter hit the balloon: the time it stays is shortened by the damage.
void grVillageBalloon::onDamage(int index, soDamage* __restrict damage, soDamageAttackerInfo* attackerInfo) {
    float amount = damage->unk4;
    m_yakumono->getDamage();
    m_wait -= amount;
    if (m_wait < 0.0f) {
        m_wait = 0.0f;
    }
}

// HYPOTHESIS: two file-scope objects of the original (the constants {0xFF, 0} and {0xFF, 1}; nothing refers to them in
// this file, they only make its static initializer), as in ft_area_module_impl and st_loader_info.
struct grVillageBalloonDummy {
    int m_a;
    int m_b;
    grVillageBalloonDummy(int a, int b) {
        m_a = a;
        m_b = b;
    }
};
static grVillageBalloonDummy sDummyA(0xFF, 0);
static grVillageBalloonDummy sDummyB(0xFF, 1);
