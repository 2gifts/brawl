#define SO_STATUS_DATA_FIELDS
#define SO_EFFECT_NATIVE_PARAMS

// BYTES: the paired-single register orders of this unit's inline vector arithmetic (see mt/mt_vector.h).
#define MT_VEC3F_SCALE_FRESH_REGS

#define MT_VEC3F_SCALE_Z_FIRST
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_RESULT_FIRST
#define SO_EFFECT_SCREEN_MEMBER
#define SO_ANIM_CMD_MODULE_IMPL_UNIT
#define SO_ANIM_CMD_MODULE_IMPL_CARVED
#define SO_EFFECT_ENUMERATOR_DTOR
#define SO_EFFECT_ENUMERATOR_OUT_OF_LINE
#define SO_EFFECT_ARRAY_DTOR_EXTERN
#define SO_EFFECT_LIST_UNIT_CTOR_EXTERN
#define SO_EVENT_OBSERVER_CHECK_ORDER
#define SO_EFFECT_OBSERVER_ADD_EXTERN
#define SO_EFFECT_COMMON_LIST
#define EC_MGR_GET_INST_IN_UNIT
#define SO_ARRAY_LIST_UNIT_DTOR_OUT_OF_CLASS
#define SO_ARRAY_FIXED_EXTERNAL_IS_EMPTY
#define SO_ARRAY_FIXED_PURE_IS_NULL // the original array vtables have 0 in the isNull slot
#define SO_ARRAY_LIST_ENUMERATOR_EXTERN
#define SO_ARRAY_LIST_ENUMERATOR_IS_END_OUT_OF_CLASS
// BYTES, link order: the forms of the original headers that decide the order of the unit's type records and vtables.
// The list's constructor and destructor are defined below its class, so its vtable comes after the event unit wrappers;
// the observers' addObserver is inline (its private part below the class: the wrappers come at the end), their handlers
// pure; the observer base's constructor and destructor are below its class (its vtables come last).
#define SO_ARRAY_LIST_OUT_OF_CLASS
#define SO_OBSERVER_INTERFACES_NATIVE
#define SO_MODULE_PURE
#define SO_EVENT_OBSERVER_PRIVATE_OUT_OF_CLASS
#define SO_EVENT_OBSERVER_CTOR_DTOR_OUT_OF_CLASS
#define SO_EFFECT_SCREEN_FWD
// The classes in the original's order of definition: the interfaces, then the observers in the order of the module's bases.
#include <so/so_null.h>
#include <so/effect/so_effect_module.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/model/so_model_event_presenter.h>
#include <so/collision/so_collision_attack_event_presenter.h>
#include <so/collision/so_collision_shield_event_presenter_shield.h>
#include <ec/ec_mgr.h>
#include <so/effect/so_effect_continual.h>
#include <so/effect/so_effect_module_impl.h>
#include <so/effect/so_effect_screen.h>
#include <so/effect/so_effect_screen_manager.h>
#include <so/effect/so_effect_time.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_linework.h>
#include <mt/mt_matrix.h>
#include <mt/mt_prng.h>
#include <math.h>
#include <revolution/OS/OSError.h>
#include <so/collision/so_collision_search_part.h>
#include <so/ground/so_ground_util.h>
#include <so/so_world.h>
#include <so/so_array.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <st/stage.h>
#include <types.h>

// The common-effect queue is an embedded soArrayList at this+0x78. Virtual calls stay virtual
// when the static type is the abstract array base.
static inline soArray<soEffectModuleImpl::soEffectCommonPreserver>& commonEffects(soEffectModuleImpl* module) {
    return *reinterpret_cast<soArray<soEffectModuleImpl::soEffectCommonPreserver>*>(reinterpret_cast<char*>(module) + 0x78);
}

// The most effects one update places along a continual effect's path.
int lbl_27_data_14490 = 10;

// The effect-manager calls of the common modules that have no recovered name.
extern "C" bool fn_8005F194(ecMgr* self, u32 effectId);

extern "C" bool fn_8005F220(ecMgr* self, u32 effectId);
extern "C" bool fn_8005F2AC(ecMgr* self, u32 effectId);
extern "C" void fn_800610BC(ecMgr* self, u32 group, u32 mask, u32 rate);
extern "C" u32 fn_80061160(ecMgr* self, u16, int, nw4r::g3d::ScnMdl*, u16, u16, u8, u8, float);

// The group ids handed out so far, in steps of 0x100.
static u32 lbl_27_bss_2B70;


template <typename T>
inline soArray<T>::~soArray() { }

template <typename T>
inline soArrayContractible<T>::~soArrayContractible() { }

template <typename T>
inline soArrayFixed<T>::~soArrayFixed() { }

template <typename ElementTy, typename IndexTy>
soArrayListUnit<ElementTy, IndexTy>::~soArrayListUnit() { }

template <typename ElementTy, typename IndexTy>
bool soArrayListEnumerator<ElementTy, IndexTy>::isEnd() const {
    return m_next < 0;
}

template <typename T, s32 C>
soArrayListEnumerator<T, typename soArrayListIndexType<C>::type> soArrayList<T, C>::getEnumerator() {
    return soArrayListEnumerator<T, IndexTy>(m_units, m_topIndex);
}


template <typename ElementTy, typename IndexTy>
soArrayListUnit<ElementTy, IndexTy>::soArrayListUnit() : m_inUse(false), m_prev(End), m_next(End) { }


template <typename T>
void soEventObserver<T>::addObserver(s16, s8) { }




#include <so/model/so_model_module_simple.h>
#include <so/event/so_event_system.h>
#include <so/so_instance_manager.h>

// HYPOTHESIS: the attribute parameter set holds three request records (a flag that keeps the command's own effect and
// the effect of the touched ground); the anim commands 0x1a, 0x1b and 0x1c each read one of them.
struct soEffectCollisionAttrView {
    u8 _0[0xc];
    bool unk0C;
    EfID unk10;
    u8 _14[0x24 - 0x14];
    bool unk24;
    EfID unk28;
    u8 _2c[0x3c - 0x2c];
    bool unk3C;
    EfID unk40;
};

soEffectModuleImpl::soEffectModuleImpl(soModuleAccesser* acc, soArray<soEffectContinual>* continuals,
                                       void* nodeData, soArray<u32>* u32s, soArray<soEffectTime>* times, void* emitData,
                                       soEventObserverRegistrationDesc* regDesc, void* commonData, int n, void* screenData, soArray<efScreenHandle>* screens)
    : soEffectModule(false),
      soAnimCmdEventObserver(regDesc->checkAnimCmd() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), static_cast<s8>(-1)),
      soStatusEventObserver(regDesc->checkStatus() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), 3),
      soModelEventObserver(regDesc->checkModel() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), -1),
      soCollisionAttackEventObserver(regDesc->checkCollisionAttack() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), -1),
      soCollisionShieldEventObserver(regDesc->checkCollisionShield() == true ? static_cast<soEventManager&>(acc->getEventManageModule()).getManageId() : static_cast<s16>(-1), -1),
      m_moduleAccesser(acc),
      m_continuals(continuals),
      m_nodeTable(static_cast<soEffectTable<int>*>(nodeData)),
      m_nodeIndex(0),
      unk58(u32s),
      m_times(times),
      m_emitTable(static_cast<soEffectTable<soEffectEmitEntry>*>(emitData)),
      m_emitIndex(0),
      m_shieldEffect(0x20),
      m_commonTable(static_cast<soEffectCommonDesc*>(commonData)),
      m_commonInterpreter(n),
      m_screenTable(static_cast<soEffectScreenDesc*>(screenData)),
      m_screen(screens) {
    float scaleZ = g_soWorld->m_8;
    unk128 = scaleZ == 1.0f ? &soEffectModuleImpl::pushGroup : &soEffectModuleImpl::pushGroupScaleZ;
    unk134 = 1;
    unk135_0 = false;
    unk135_1 = false;
    unk135_2 = false;
    m_isWhole = true;
    m_isSyncVisibility = true;
    m_isSyncScale = false;
    lbl_27_bss_2B70 += 0x100;
    m_groupId = (lbl_27_bss_2B70 & 0xFFFF00) | 0x1000000;
}

soEffectModuleImpl::~soEffectModuleImpl() {
    deactivate();
}

void soEffectModuleImpl::activate() {
    removeAllAfterImage(0, 0);
    removeAllContinual();
    removeAllTime();
    unk135_0 = false;
    m_nodeIndex = 0;
    unk135_2 = false;
    m_emitIndex = 0;
    m_isSyncVisibility = true;
    m_commonIndex = -1;
    unk134 = true;
}

void soEffectModuleImpl::deactivate() {
    removeAllAfterImage(0, 0);
    removeAllContinual();
    removeAllTime();
    killAll(4, true, true);
    m_screen.clearAll();
    resetCommon();
}

int soEffectModuleImpl::getNode(int nodeId, Vec3f* offset) {
    offset->m_x = offset->m_y = offset->m_z = 0.0f;
    switch (nodeId) {
    case -1: {
        nodeId = m_nodeTable->m_entries[m_nodeIndex];
        if (++m_nodeIndex >= m_nodeTable->m_count) m_nodeIndex = 0;
        return nodeId;
    }
    case -2: {
        soEffectEmitEntry* entry = &m_emitTable->m_entries[m_emitIndex];
        int result = entry->m_nodeId;
        offset->m_x = entry->m_pos.m_x; offset->m_y = entry->m_pos.m_y; offset->m_z = entry->m_pos.m_z;
        if (++m_emitIndex >= m_emitTable->m_count) m_emitIndex = 0;
        return result;
    }
    default:
        return m_moduleAccesser->getModelModule().getCorrectNodeId(nodeId);
    }
}

ecMgr* ecMgr::getInst() { return g_ecMgr; }

void soEffectModuleImpl::reqPause(bool pause) {
    if (pause) {
        if (!unk135_0) {
            g_ecMgr->pauseEffectGroup(m_groupId | 2, 0xFFFF02);
            ecMgr::getInst()->m_traceMgr.pauseGroup(true, m_groupId | 2, -1);
            unk135_0 = true;
        }
    } else if (!m_moduleAccesser->getStopModule().isStop() && unk135_0 == true) {
        g_ecMgr->playEffectGroup(m_groupId | 2, 0xFFFF02);
        ecMgr::getInst()->m_traceMgr.pauseGroup(false, m_groupId | 2, -1);
        unk135_0 = false;
    }
    unk135_2 = pause;
}

void soEffectModuleImpl::begin() {
    unk135_1 = false;
    if (m_moduleAccesser->getStopModule().isSpecialStop()) {
        if (!unk135_2 && unk135_0 == true) {
            g_ecMgr->playEffectGroup(m_groupId | 2, 0xFFFF02);
            ecMgr::getInst()->m_traceMgr.pauseGroup(false, m_groupId | 2, -1);
            unk135_0 = false;
        }
    } else if (m_moduleAccesser->getStopModule().isStop() || unk135_2 == true) {
        if (!unk135_0) {
            g_ecMgr->pauseEffectGroup(m_groupId | 2, 0xFFFF02);
            ecMgr::getInst()->m_traceMgr.pauseGroup(true, m_groupId | 2, -1);
            unk135_0 = true;
        }
    } else if (unk135_0 == true) {
        g_ecMgr->playEffectGroup(m_groupId | 2, 0xFFFF02);
        ecMgr::getInst()->m_traceMgr.pauseGroup(false, m_groupId | 2, -1);
        unk135_0 = false;
    }
}

void soEffectModuleImpl::pushGroup(u32 group) {
    g_ecMgr->pushsetCurrentGroup(group);
}

void soEffectModuleImpl::pushGroupIgnoreScaleZ(u32 group) {
    g_ecMgr->pushsetCurrentGroup(group);
    g_ecMgr->setFlatMode(false);
}

void soEffectModuleImpl::pushGroupScaleZ(u32 group) {
    g_ecMgr->pushsetCurrentGroup(group);
    g_ecMgr->setFlatMode(true);
}

void soEffectModuleImpl::update(bool active) {
    unk135_1 = true;
    if (active == true) {
        int num = m_continuals->size();
        soEffectContinual* continual;
        for (int i = 0; i < num; i++) {
            continual = &m_continuals->at(i);
            if (continual->m_isActive == true) {
                bool isFirst = continual->update(m_moduleAccesser);
                Vec3f pos(continual->m_pos);
                (this->*unk128)(m_groupId);
                if (isFirst == true) {
                    g_ecMgr->setEffect(continual->m_effectId, &pos, &Vec3f(0.0f, 0.0f, 0.0f), &Vec3f(1.0f, 1.0f, 1.0f));
                } else {
                    Vec3f prevPos(continual->m_prevPos);
                    Vec3f diff = pos - prevPos;
                    float lengthSq = diff.m_z * diff.m_z + (diff.m_x * diff.m_x + diff.m_y * diff.m_y);
                    float length;
                    double absolute = __fabs(lengthSq);
                    float magnitude = absolute;
                    if (magnitude <= 1.17549435e-38f) {
                        length = 0.0f;
                    } else {
                        length = lengthSq * rsqrtf(lengthSq);
                    }
                    float step = continual->unk8;
                    float distance = step - continual->unkC;
                    if (length > 0.00001f) {
                        int count = lbl_27_data_14490;
                        EfID effectId = continual->m_effectId;
                        Vec3f dir = diff * (1.0f / length);
                        Vec3f rot(0.0f, 0.0f, 0.0f);
                        Vec3f scale(1.0f, 1.0f, 1.0f);
                        while (distance <= length) {
                            Vec3f effectPos;
                            Vec3fAdd(&effectPos, &prevPos, &(dir * distance));
                            g_ecMgr->setEffect(effectId, &effectPos, &rot, &scale);
                            distance += step;
                            if (--count < 0) {
                                OSReport("not enough continual effect.\n");
                                break;
                            }
                        }
                    }
                    continual->unkC = length - (distance - step);
                }
                g_ecMgr->popCurrentGroup();
            }
        }
        for (int i = m_times->size() - 1; i >= 0; i--) {
            if (m_times->at(i).m_frame > 0) {
                if (m_times->at(i).update(m_moduleAccesser) == true) {
                    m_times->erase(i);
                }
            }
        }
        num = static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).size();
        for (int i = 0; i < num; i++) {
            static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).at(i).m_frame += 1.0f;
        }
        if (isEndCommon()) {
            m_commonIndex = -1;
            while (isEndCommon() && static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).size() != 0) {
                soEffectCommonPreserver preserver = static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).at(0);
                static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).shift();
                m_commonIndex = -1;
                reqCommon(preserver.m_index, preserver.m_frame);
            }
        }
        u32 slow = static_cast<u8>(m_moduleAccesser->getSlowModule().getMag());
        if (unk134 != slow) {
            fn_800610BC(g_ecMgr, m_groupId, 0xFFFF00, slow);
            unk134 = slow;
        }
    }
}

u32 soEffectModuleImpl::req(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32 group, int anmIndex) {
    Vec3f effectScale(scale, scale, scale);
    float ownScale = m_moduleAccesser->getPostureModule().getScale();
    (this->*unk128)(m_groupId | group);
    if (anmIndex >= 0) {
        g_ecMgr->preSetAnmIdx(0, 0, 0, 0, anmIndex, 0);
    }
    if (m_isSyncScale == true && 1.0f != ownScale) {
        Vec3fScale(&effectScale, &effectScale, ownScale);
    }
    u32 handle = g_ecMgr->setEffect(effectID, pos, rot, &effectScale);
    if (handle != 0 && unk134 != 1) {
        g_ecMgr->setSlowRate(handle, unk134);
    }
    g_ecMgr->popCurrentGroup();
    g_ecMgr->preSetAnmIdx(0, 0, 0, 0, 0, 0);
    return handle;
}

u32 soEffectModuleImpl::req2D(EfID effectID, Vec3f* pos, Vec3f* rot, float scale, u32 group) {
    g_ecMgr->preSet2dScene(true);
    u32 handle = req(effectID, pos, rot, scale, group, -1);
    g_ecMgr->preSet2dScene(false);
    return handle;
}

u32 soEffectModuleImpl::req(EfID effectID, int node, Vec3f* pos, Vec3f* rot, float scale, Vec3f* posRange, Vec3f* rotRange, bool follow, u32 group) {
    int handle = 0xFFFF;
    return req(effectID, node, &handle, pos, rot, scale, posRange, rotRange, follow, group);
}

u32 soEffectModuleImpl::req(EfID effectID, int nodeId, const int* lineId, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* posRange, const Vec3f* rotRange, bool follow, u32 group) {
    u32 handle = 0;
    if (m_moduleAccesser->getModelModule().getScnMdl() != NULL && effectID != 0) {
        Vec3f effectPos;
        Vec3f effectRot;
        Vec3f nodePos;
        Vec3f nodeOffset;
        Vec3f effectScale(scale, scale, scale);
        float ownScale = m_moduleAccesser->getPostureModule().getScale();
        effectPos = *pos;
        effectPos.m_x += posRange->m_x * randf() - 0.5f * posRange->m_x;
        effectPos.m_y += posRange->m_y * randf() - 0.5f * posRange->m_y;
        effectPos.m_z += posRange->m_z * randf() - 0.5f * posRange->m_z;
        effectRot = *rot;
        effectRot.m_x += rotRange->m_x * randf() - 0.5f * rotRange->m_x;
        effectRot.m_y += rotRange->m_y * randf() - 0.5f * rotRange->m_y;
        effectRot.m_z += rotRange->m_z * randf() - 0.5f * rotRange->m_z;
        Vec3fScale(&effectRot, &effectRot, 0.017453292f);
        nodeId = getNode(nodeId, &nodeOffset);
        Vec3fAdd(&effectPos, &effectPos, &nodeOffset);
        if (m_isSyncScale == true && 1.0f != ownScale) {
            Vec3fScale(&effectScale, &effectScale, ownScale);
        }
        if (follow) {
            Matrix localMtx(true);
            Matrix nodeMtx(true);
            Vec3f mtxScale(scale, scale, scale);
            localMtx.setSRT(mtxScale, effectRot, effectPos);
            m_moduleAccesser->getModelModule().getNodeGlobalMtx(nodeId, &nodeMtx, false);
            nodeMtx.mul(&localMtx, &nodeMtx);
            float z = nodeMtx.m[2][3];
            float y = nodeMtx.m[1][3];
            float x = nodeMtx.m[0][3];
            effectPos.m_x = x;
            effectPos.m_y = y;
            effectPos.m_z = z;
            nodeMtx.getRotate(&effectRot);
        } else {
            float lr = m_moduleAccesser->getPostureModule().getLr();
            effectPos.m_x *= lr;
            if (m_isSyncScale == true && 1.0f != ownScale) {
                Vec3fScale(&effectPos, &effectPos, ownScale);
            }
            soGroundModule& groundModule = m_moduleAccesser->getGroundModule();
            if (static_cast<u32>(*lineId) == 0xFFFF && fn_8005F220(g_ecMgr, effectID) && groundModule.isTouch(fn_8005F2AC(g_ecMgr, effectID) ? 8 : 0xFF, 0)) {
                nodePos = groundModule.getCorrectPos(0);
            } else {
                nodePos = m_moduleAccesser->getModelModule().getNodeGlobalPosition(nodeId, false);
            }
            Vec3fAdd(&effectPos, &effectPos, &nodePos);
            effectRot.m_y += 1.5707964f * lr;
        }
        (this->*unk128)(m_groupId | group);
        if (fn_8005F194(g_ecMgr, effectID)) {
            if (static_cast<u32>(*lineId) != 0xFFFF) {
                grCollisionLineWork lineWork;
                // MATCH-ONLY: the volatile read keeps the native second load of the line id.
                u32 line = *static_cast<const volatile int*>(lineId);
                bool isValid = false;
                if (grCollision::getLineWork(&line, &lineWork)) {
                    bool hasLine = (lineWork.m_collisionLine != NULL && lineWork.m_collisionJoint != NULL && lineWork.m_collision != NULL) ? true : false;
                    if (hasLine) {
                        isValid = true;
                    }
                }
                if (isValid) {
                    float lr = m_moduleAccesser->getPostureModule().getLr();
                    Vec2f normal = lineWork.getNormalVec();
                    normal.normalize();
                    float angle = atan2f(normal.m_x, normal.m_y);
                    if (static_cast<int>(rot->m_y) == 180) {
                        effectRot.m_x += angle * -lr;
                    } else {
                        effectRot.m_x += angle * lr;
                    }
                    if (!follow) {
                        Vec3f diff;
                        diff = effectPos - nodePos;
                        effectPos.m_x = diff.m_x * normal.m_y - diff.m_y * normal.m_x;
                        effectPos.m_y = diff.m_y * normal.m_y - diff.m_x * normal.m_x;
                        effectPos.m_z = diff.m_z;
                        Vec3fAdd(&effectPos, &effectPos, &nodePos);
                    }
                    handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
                    g_ecMgr->setGroundAttach(handle, &lineWork);
                } else {
                    handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
                }
            } else {
                soGroundModule& groundModule = m_moduleAccesser->getGroundModule();
                int touchMask = fn_8005F2AC(g_ecMgr, effectID) ? 8 : 0xFF;
                if (groundModule.isTouch(touchMask, 0)) {
                    float lr = m_moduleAccesser->getPostureModule().getLr();
                    Vec2f normal = groundModule.getTouchNormal(touchMask, 0);
                    float angle = atan2f(normal.m_x, normal.m_y);
                    if (static_cast<int>(rot->m_y) == 180) {
                        effectRot.m_x += angle * -lr;
                    } else {
                        effectRot.m_x += angle * lr;
                    }
                    if (!follow) {
                        Vec3f diff;
                        diff = effectPos - nodePos;
                        effectPos.m_x = diff.m_x * normal.m_y - diff.m_y * normal.m_x;
                        effectPos.m_y = diff.m_y * normal.m_y - diff.m_x * normal.m_x;
                        effectPos.m_z = diff.m_z;
                        Vec3fAdd(&effectPos, &effectPos, &nodePos);
                    }
                    handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
                    g_ecMgr->setGroundAttach(handle, &groundModule);
                } else {
                    handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
                }
            }
        } else {
            handle = g_ecMgr->setEffect(effectID, &effectPos, &effectRot, &effectScale);
        }
        if (handle != 0 && unk134 != 1) {
            g_ecMgr->setSlowRate(handle, unk134);
        }
        g_ecMgr->popCurrentGroup();
    }
    return handle;
}

u32 soEffectModuleImpl::reqAttachGround(EfID effectID, const int* lineId, const Vec3f* pos, const Vec3f* rot, float scale, const Vec3f* rotRange, u32 group) {
    Vec3f effectRot;
    Vec3f effectScale(scale, scale, scale);
    float ownScale = m_moduleAccesser->getPostureModule().getScale();
    effectRot = *rot;
    effectRot.m_x += rotRange->m_x * randf() - 0.5f * rotRange->m_x;
    effectRot.m_y += rotRange->m_y * randf() - 0.5f * rotRange->m_y;
    effectRot.m_z += rotRange->m_z * randf() - 0.5f * rotRange->m_z;
    Vec3fScale(&effectRot, &effectRot, 0.017453292f);
    if (m_isSyncScale == true && 1.0f != ownScale) {
        Vec3fScale(&effectScale, &effectScale, ownScale);
    }
    (this->*unk128)(m_groupId | group);
    grCollisionLineWork lineWork;
    u32 line = *lineId;
    grCollision::getLineWork(&line, &lineWork);
    u32 handle = g_ecMgr->setEffect(effectID, pos, &effectRot, &effectScale);
    g_ecMgr->setGroundAttach(handle, &lineWork);
    g_ecMgr->popCurrentGroup();
    return handle;
}

u32 soEffectModuleImpl::reqFollow(EfID effectID, int nodeId, const Vec3f* pos, const Vec3f* rot, float scale, bool isLr, u32 group, u32 effectIDAdd, int anmIndex) {
    u32 handle = 0;
    if (m_moduleAccesser->getModelModule().getScnMdl() != NULL && effectID != 0) {
        // MATCH-ONLY: a variable keeps the native run-time division, assigned here so pi stays first in the literal pool.
        float degrees;
        Vec3f effectRot = *rot * 3.1415927f * (1.0f / (degrees = 180.0f));
        Vec3f offset(*pos);
        Vec3f effectScale(scale, scale, scale);
        float ownScale = m_moduleAccesser->getPostureModule().getScale();
        effectID = static_cast<EfID>(effectID + effectIDAdd);
        if (isLr) {
            effectRot.m_y += 1.5707964f * m_moduleAccesser->getPostureModule().getLr();
            if (m_isSyncScale == true && 1.0f != ownScale) {
                Vec3fScale(&effectScale, &effectScale, ownScale);
            }
        }
        (this->*unk128)(m_groupId | (group | 4));
        Vec3f nodeOffset;
        nodeId = m_moduleAccesser->getModelModule().getRealNodeId(getNode(nodeId, &nodeOffset));
        Vec3fAdd(&nodeOffset, &nodeOffset, &offset);
        Matrix nodeMtx(true);
        m_moduleAccesser->getModelModule().getNodeGlobalMtx(nodeId, &nodeMtx, false);
        if (fn_8005F194(g_ecMgr, effectID)) {
            soGroundModule& groundModule = m_moduleAccesser->getGroundModule();
            int touchMask = fn_8005F2AC(g_ecMgr, effectID) ? 8 : 0xFF;
            if (groundModule.isTouch(touchMask, 0)) {
                float lr = m_moduleAccesser->getPostureModule().getLr();
                Vec2f normal = groundModule.getTouchNormal(touchMask, 0);
                float angle = atan2f(normal.m_x, normal.m_y);
                if (static_cast<int>(rot->m_y) == 180) {
                    effectRot.m_x += angle * -lr;
                } else {
                    effectRot.m_x += angle * lr;
                }
            }
        }
        if (anmIndex >= 0) {
            g_ecMgr->preSetAnmIdx(0, 0, 0, 0, anmIndex, 0);
        }
        handle = g_ecMgr->setEffect(effectID, &nodeOffset, &effectRot, &effectScale);
        if (handle != 0) {
            ecMgr* effectManager = g_ecMgr;
            effectManager->setParent(handle, m_moduleAccesser->getModelModule().getScnMdl(), static_cast<u16>(nodeId), isLr);
            if (unk134 != 1) {
                g_ecMgr->setSlowRate(handle, unk134);
            }
            if (!m_isWhole) {
                g_ecMgr->setVisible(handle, false);
            }
        }
        g_ecMgr->popCurrentGroup();
        g_ecMgr->preSetAnmIdx(0, 0, 0, 0, 0, 0);
    }
    return handle;
}

int soEffectModuleImpl::reqContinual(EfID effectID, float interval, int nodeId, u32 flags, u32 index) {
    int slot = index;
    if (m_moduleAccesser->getModelModule().getScnMdl() != NULL && effectID != 0) {
        if (slot == -1) {
            for (slot = 0; slot < m_continuals->size(); slot++) {
                if (!m_continuals->at(slot).m_isActive) {
                    break;
                }
            }
        }
        if (slot < 0 || slot >= m_continuals->size()) {
            return -1;
        }
        Vec3f rot;
        nodeId = getNode(nodeId, &rot);
        m_continuals->at(slot).active(effectID, nodeId, interval, (flags & 1) ? true : false);
        if (unk135_1 == true) {
            m_continuals->at(slot).update(m_moduleAccesser);
            Vec3f pos(m_continuals->at(slot).m_pos);
            Vec3f scale(1.0f, 1.0f, 1.0f);
            u32 handle = g_ecMgr->setEffect(effectID, &pos, &rot, &scale);
            if (handle != 0 && unk134 != 1) {
                g_ecMgr->setSlowRate(handle, unk134);
            }
        }
    }
    return slot;
}

void soEffectModuleImpl::reqTime(EfID effectID, int frame, Vec3f* pos, Vec3f* rot, float scale, u32 p6) {
    u32 handle = req(effectID, pos, rot, scale, p6, -1);
    if (handle != 0) {
        soEffectTime time;
        time.set(effectID, handle, frame);
        m_times->push(time);
    }
}

void soEffectModuleImpl::reqTimeFollow(EfID effectID, int nodeId, int frame, Vec3f* pos, Vec3f* rot, float scale, u32 p7) {
    u32 handle = reqFollow(effectID, nodeId, pos, rot, scale, false, p7, 0, -1);
    if (handle != 0) {
        soEffectTime time;
        time.set(effectID, handle, frame);
        m_times->push(time);
    }
}

void soEffectModuleImpl::removeContinual(u32 index) {
    soEffectContinual& continual = m_continuals->at(index);
    continual.m_isActive = false;
}

void soEffectModuleImpl::removeAllContinual() {
    int num = m_continuals->size();
    for (int i = 0; i < num; i++) {
        if (m_continuals->at(i).m_isActive == true) {
            m_continuals->at(i).m_isActive = false;
        }
    }
}

void soEffectModuleImpl::removeTime(int effectID) {
    for (int i = m_times->size() - 1; i >= 0; i--) {
        if (effectID == m_times->at(i).m_effectId) {
            m_times->at(i).end();
            m_times->erase(i);
        }
    }
}

void soEffectModuleImpl::removeAllTime() {
    int num = m_times->size();
    for (int i = 0; i < num; i++) {
        if (m_times->at(i).m_frame > 0) {
            m_times->at(i).end();
        }
    }
    m_times->clear();
}

void soEffectModuleImpl::reqEmit(EfID effectID, u32 flags) {
    if (m_emitTable) {
        for (u32 i = 0; i < m_emitTable->m_count; ++i) {
            Vec3f pos;
            Vec3f rot(0.0f, 0.0f, 0.0f);
            soEffectEmitEntry* entry = &m_emitTable->m_entries[i];
            pos.m_x = entry->m_pos.m_x;
            pos.m_y = entry->m_pos.m_y;
            pos.m_z = entry->m_pos.m_z;
            reqFollow(effectID, m_emitTable->m_entries[i].m_nodeId, &pos, &rot, m_emitTable->m_entries[i].m_scale, false, flags, 0, -1);
        }
    }
}

void soEffectModuleImpl::remove(int handle) {
    g_ecMgr->endEffect(handle);
}

void soEffectModuleImpl::removeAll(u32 flags) {
    g_ecMgr->endEffectGroup(m_groupId | flags, flags | 0xFFFF00);
}

void soEffectModuleImpl::kill(int handle, bool p2, bool p3) {
    g_ecMgr->killEffect(handle, p2, p3);
}

void soEffectModuleImpl::killKind(int effectKind, bool p2, bool p3) {
    g_ecMgr->killEffectGroup(m_groupId, 0xFFFF00, p2, p3, effectKind);
}

void soEffectModuleImpl::killAll(u32 flags, bool p2, bool p3) {
    g_ecMgr->killEffectGroup(m_groupId | flags, flags | 0xFFFF00, p2, p3, 0);
}

int soEffectModuleImpl::reqAfterImage(int nodeID1, int nodeID2, int p3, int p4, Vec3f* offset1, Vec3f* offset2, u32 group, EfID effectId, int nodeIndex, Vec3f* pos, Vec3f* rot, float scale, u8 p13, u8 p14, float p15) {
    nw4r::g3d::ScnMdl* scnMdl = m_moduleAccesser->getModelModule().getScnMdl();
    Vec3f effectRot = *rot * 3.1415927f / 180.0f;
    (this->*unk128)(m_groupId | (group | 4));
    int node1 = m_moduleAccesser->getModelModule().getRealNodeId(nodeID1);
    int node2 = m_moduleAccesser->getModelModule().getRealNodeId(nodeID2);
    u32 handle = fn_80061160(g_ecMgr, p4, p3, scnMdl, node1, node2, p13, p14, p15);
    g_ecMgr->m_traceMgr.setOffset(handle, *offset1, *offset2);
    g_ecMgr->m_traceMgr.setAttachEffect(handle, effectId, scnMdl, static_cast<u16>(nodeIndex), pos, &effectRot, &Vec3f(scale, scale, scale));
    g_ecMgr->popCurrentGroup();
    return handle;
}

bool soEffectModuleImpl::removeAfterImage(int id, int p2) {
    return g_ecMgr->m_traceMgr.end(id, p2, 0);
}

void soEffectModuleImpl::removeAllAfterImage(u32 flags, int p2) {
    g_ecMgr->m_traceMgr.endGroup(m_groupId | flags, flags | 0xFFFF00, p2);
}

void soEffectModuleImpl::setPos(int handle, Vec3f* pos) {
    g_ecMgr->setPos(handle, pos);
}

void soEffectModuleImpl::setRot(int handle, Vec3f* rot) {
    g_ecMgr->setRot(handle, rot);
}

void soEffectModuleImpl::setScale(int handle, Vec3f* scale) {
    g_ecMgr->setScl(handle, scale);
}

bool soEffectModuleImpl::isExistEffect(int handle) {
    return g_ecMgr->isExistEffect(handle);
}

void soEffectModuleImpl::setVisible(int handle, bool isVisible) {
    g_ecMgr->setVisible(handle, isVisible);
}

void soEffectModuleImpl::setWhole(bool isWhole) {
    if (m_isWhole == isWhole) return;
    m_isWhole = isWhole;
    g_ecMgr->setVisibleGroup(m_isWhole, m_groupId | 4, 0x00FFFF04);
}

void soEffectModuleImpl::fillScreen(int index, u32 frames, const GXColor* color, int layer, int priority) {
    GXColor fillColor = *color;
    m_screen.fill(index, frames, fillColor, layer, priority);
}

void soEffectModuleImpl::clearScreen(int index, u32 frames) {
    reinterpret_cast<soEffectScreen*>(reinterpret_cast<char*>(this) + 0x124)->clear(index, frames);
}

float soEffectModuleImpl::getDeadEffectRotZ(Vec3f* pos, bool* isCorner, float cornerRate) {
    int dead = soGroundUtil::checkDeadArea(pos, 0.0f, 0.0f);
    float rate = soGroundUtil::checkDeadDivisionRate(pos);
    float rotZ = 0.0f;
    switch (dead) {
    case soGroundUtil::Dead_Area_Check_Result_Outside_Left:
        if (rate > 1.0f - cornerRate) { *isCorner = true; rotZ = 1.3f; }
        else if (rate < cornerRate) { *isCorner = true; rotZ = 1.7f; }
        else { *isCorner = false; rotZ = 1.5f; }
        break;
    case soGroundUtil::Dead_Area_Check_Result_Outside_Right:
        if (rate > 1.0f - cornerRate) { *isCorner = true; rotZ = 0.7f; }
        else if (rate < cornerRate) { *isCorner = true; rotZ = 0.3f; }
        else { *isCorner = false; rotZ = 0.5f; }
        break;
    case soGroundUtil::Dead_Area_Check_Result_Outside_Up:
        *isCorner = false;
        rotZ = 1.0f;
        break;
    case soGroundUtil::Dead_Area_Check_Result_Outside_Down:
        if (rate < cornerRate) { *isCorner = true; rotZ = 0.2f; }
        else if (rate > 1.0f - cornerRate) { *isCorner = true; rotZ = 1.8f; }
        else { *isCorner = false; }
        break;
    }
    return rotZ;
}

void soEffectModuleImpl::reqCommon(int index, float frame) {
    if (m_commonIndex == -1 || m_commonTable[m_commonIndex].m_priority <= m_commonTable[index].m_priority) {
        if (m_commonIndex != -1 && m_commonTable[m_commonIndex].m_isPreserve && !isExistCommon(index)) {
            float current = m_moduleAccesser->getAnimCmdModule().getAnimCmdFrame(m_commonInterpreter);
            soEffectCommonPreserver preserver;
            preserver.m_index = m_commonIndex;
            preserver.m_frame = current;
            commonEffects(this).unshift(preserver);
        }
        m_moduleAccesser->getAnimCmdModule().resetInterpreter(m_commonInterpreter, m_moduleAccesser, index, frame);
        m_moduleAccesser->getAnimCmdModule().interpretCmd(m_commonInterpreter, m_moduleAccesser, 1.0f);
        m_commonIndex = index;
        m_moduleAccesser->getColorBlendModule().offFlash(false);
        m_moduleAccesser->getColorBlendModule().setPri(m_commonTable[m_commonIndex].m_priority, m_commonTable[m_commonIndex].m_isStatusEnd);
    } else if (m_commonTable[index].m_isPreserve && !isExistCommon(index)) {
        soEffectCommonPreserver preserver;
        preserver.m_index = index;
        preserver.m_frame = frame;
        commonEffects(this).unshift(preserver);
    }
}

void soEffectModuleImpl::removeCommon(int index) {
    if (index == m_commonIndex) {
        m_moduleAccesser->getAnimCmdModule().resetInterpreter(m_commonInterpreter, nullptr, m_moduleAccesser);
        m_commonIndex = -1;
    }
    while (removeCommonPreserver(index)) {
    }
}

bool soEffectModuleImpl::removeCommonPreserver(int index) {
    soArrayListEnumerator<soEffectCommonPreserver, s8> enumerator;
    enumerator = m_commonEffects.getEnumerator();
    do {
        if (enumerator.getCurrent().m_index == index) {
            m_commonEffects.erase(enumerator);
            return true;
        }
    } while (enumerator.next());
    return false;
}

void soEffectModuleImpl::resetCommon() {
    if (m_commonInterpreter >= 0) {
        m_moduleAccesser->getAnimCmdModule().resetInterpreter(m_commonInterpreter, nullptr, m_moduleAccesser);
    }
    commonEffects(this).clear();
    m_commonIndex = -1;
}

bool soEffectModuleImpl::isEndCommon() {
    if (m_commonInterpreter >= 0) {
        return m_moduleAccesser->getAnimCmdModule().isAnimCmdEnd(m_commonInterpreter);
    }
    return false;
}

bool soEffectModuleImpl::isExistCommon(int index) {
    if (m_commonIndex != -1) {
        if (m_commonIndex == index) {
            return true;
        }
    }
    for (s32 i = 0; i < static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).size(); i++) {
        if (static_cast<soArray<soEffectCommonPreserver>&>(m_commonEffects).at(i).m_index == index) {
            return true;
        }
    }
    return false;
}

void soEffectModuleImpl::reqScreen(int index) {
    if (g_soEffectScreenManager == nullptr) {
        g_soEffectScreenManager = new (Heaps::System) soEffectScreenManager();
    }
    g_soEffectScreenManager->req(m_screenTable[index].m_cmd, m_screenTable[index].m_priority, reinterpret_cast<u32>(this));
}

void soEffectModuleImpl::removeScreen(int index) {
    if (g_soEffectScreenManager == nullptr) {
        g_soEffectScreenManager = new (Heaps::System) soEffectScreenManager();
    }
    g_soEffectScreenManager->remove(m_screenTable[index].m_cmd, reinterpret_cast<u32>(this));
}

void soEffectModuleImpl::ignoreScaleZ(bool ignore) {
    if (ignore == true) {
        if (unk128 == &soEffectModuleImpl::pushGroupScaleZ) {
            unk128 = &soEffectModuleImpl::pushGroupIgnoreScaleZ;
        }
    } else {
        if (unk128 == &soEffectModuleImpl::pushGroupIgnoreScaleZ) {
            unk128 = &soEffectModuleImpl::pushGroupScaleZ;
        }
    }
}

// HYPOTHESIS: the local names. MATCH-ONLY: the effect ids are s32 (the type getIntData returns) and the after-image
// command declares its locals ahead of the reads; the other forms move the callee-saved registers.
bool soEffectModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, s32 unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x21) {
        return false;
    }
    s32 type = acmd->getType();
    switch (type) {
    case 0:
    case 0x1a:
    case 0x1b:
    case 0x1c: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        s32 effect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int node = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f pos;
        if (arg.getArgType() == 1) {
            pos.m_x = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_x = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_y = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_y = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_z = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_z = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        Vec3f rot;
        rot.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        float scale;
        if (arg.getArgType() == 1) {
            scale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            scale = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        Vec3f posRange;
        posRange.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        posRange.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        posRange.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f rotRange;
        rotRange.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rotRange.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rotRange.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        bool isFollow = arg.getBoolData();
        if (type == 0x1a) {
            int material = moduleAccesser->getGroundModule().getTouchMaterialType(grCollStatus::TOUCH_MASK_DOWN, 0);
            if (material != 0) {
                soEffectCollisionAttrView* param = (soEffectCollisionAttrView*)g_Stage->m_collisionAttrParam.getCollisionAttrParamSet(material);
                req(param->unk10, node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
                if (!param->unk0C) {
                    effect = 0;
                }
            }
        } else if (type == 0x1b) {
            int material = moduleAccesser->getGroundModule().getTouchMaterialType(grCollStatus::TOUCH_MASK_DOWN, 0);
            if (material != 0) {
                soEffectCollisionAttrView* param = (soEffectCollisionAttrView*)g_Stage->m_collisionAttrParam.getCollisionAttrParamSet(material);
                req(param->unk28, node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
                if (!param->unk24) {
                    effect = 0;
                }
            }
        } else if (type == 0x1c) {
            int material = moduleAccesser->getGroundModule().getTouchMaterialType(grCollStatus::TOUCH_MASK_DOWN, 0);
            if (material != 0) {
                soEffectCollisionAttrView* param = (soEffectCollisionAttrView*)g_Stage->m_collisionAttrParam.getCollisionAttrParamSet(material);
                req(param->unk40, node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
                if (!param->unk3C) {
                    effect = 0;
                }
            }
        }
        req(static_cast<EfID>(effect), node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
        return true;
    }
    case 8:
    case 0xe:
    case 0xf: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        float scale;
        float randomScale = 0.0f;
        s32 effect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int node;
        if (type == 8 || type == 0xf) {
            node = moduleAccesser->getModelModule().getNodeId(arg.getStringData());
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            if (node == 0xffffffff) {
                return true;
            }
        } else {
            node = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        Vec3f pos;
        if (arg.getArgType() == 1) {
            pos.m_x = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_x = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_y = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_y = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_z = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_z = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        Vec3f rot;
        rot.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (arg.getArgType() == 1) {
            scale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            scale = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (type == 0xe || type == 0xf) {
            randomScale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        Vec3f posRange;
        posRange.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        posRange.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        posRange.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f rotRange;
        rotRange.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rotRange.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rotRange.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        bool isFollow = arg.getBoolData();
        if (type == 0xe || type == 0xf) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            float random;
            if (arg.getArgType() == 1) {
                random = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                random = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            if (0.0f != randomScale) {
                scale += randomScale * random;
            }
        }
        req(static_cast<EfID>(effect), node, &pos, &rot, scale, &posRange, &rotRange, isFollow, 0);
        return true;
    }
    case 1:
    case 2:
    case 9:
    case 0xa:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x19: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        float scale;
        float randomScale = 0.0f;
        s32 effect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        int node;
        if (type == 9 || type == 0xa || type == 0x12 || type == 0x13) {
            node = moduleAccesser->getModelModule().getNodeId(arg.getStringData());
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            if (node == 0xffffffff) {
                return true;
            }
        } else {
            node = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        Vec3f pos;
        if (arg.getArgType() == 1) {
            pos.m_x = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_x = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_y = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_y = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (arg.getArgType() == 1) {
            pos.m_z = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            pos.m_z = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        Vec3f rot;
        rot.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        if (arg.getArgType() == 1) {
            scale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else if (arg.getArgType() == 5) {
            scale = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        } else {
            return true;
        }
        if (type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13) {
            randomScale = arg.getFloatData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
        }
        bool isSyncVisibility = arg.getBoolData();
        if (type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            float random;
            if (arg.getArgType() == 1) {
                random = arg.getFloatData();
            } else if (arg.getArgType() == 5) {
                random = soValueAccesser::getValueFloat(moduleAccesser, arg.getValueIndexData(), 0);
            } else {
                return true;
            }
            if (0.0f != randomScale) {
                scale += randomScale * random;
            }
        }
        u32 idAdd = 0;
        int index = -1;
        acShiftCmdArg(args);
        if (!args.isEmpty()) {
            arg = acGetCmdArg(args, 0);
            if (arg.getArgType() == 0) {
                idAdd = arg.getIntData();
            } else if (arg.getArgType() == 5) {
                idAdd = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            }
            acShiftCmdArg(args);
            if (!args.isEmpty()) {
                arg = acGetCmdArg(args, 0);
                if (arg.getArgType() == 0) {
                    index = arg.getIntData();
                } else if (arg.getArgType() == 5) {
                    index = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
                }
            }
        }
        u32 flags = (type == 0x19) ? 0 : 2;
        if (isSyncVisibility == true) {
            flags |= 1;
        }
        bool isLr = false;
        if (type == 2 || type == 0xa || type == 0x11 || type == 0x13) {
            isLr = true;
        }
        reqFollow(static_cast<EfID>(effect), node, &pos, &rot, scale, isLr, flags, idAdd, index);
        return true;
    }
    case 3:
    case 4: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int p3;
        int p4;
        int nodeID1;
        int nodeID2;
        bool isSync;
        s32 effect;
        int nodeIndex;
        u8 p13;
        u8 p14;
        acCmdArg arg = acGetCmdArg(args, 0);
        float scale;
        float p15 = 1.0f;
        p13 = 0;
        p14 = 0;
        p3 = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        p4 = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        nodeID1 = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f offset1;
        offset1.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset1.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset1.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        nodeID2 = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f offset2;
        offset2.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset2.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        offset2.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        isSync = arg.getBoolData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        effect = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        nodeIndex = arg.getIntData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f pos;
        pos.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        pos.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        pos.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        Vec3f rot;
        rot.m_x = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_y = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        rot.m_z = arg.getFloatData();
        acShiftCmdArg(args);
        arg = acGetCmdArg(args, 0);
        scale = arg.getFloatData();
        if (type == 4) {
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            p13 = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            p14 = arg.getIntData();
            acShiftCmdArg(args);
            arg = acGetCmdArg(args, 0);
            p15 = arg.getFloatData();
        }
        u32 flags = 2;
        if (isSync == true) {
            flags |= 1;
        }
        reqAfterImage(nodeID1, nodeID2, p3, p4, &offset1, &offset2, flags, static_cast<EfID>(effect), nodeIndex, &pos, &rot, scale, p13, p14, p15);
        return true;
    }
    case 5: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        removeAllAfterImage(0, acGetCmdArg(args, 0).getIntData());
        return true;
    }
    case 6:
        soEffectModuleImpl::reqPause(true);
        return true;
    case 7:
        soEffectModuleImpl::reqPause(false);
        return true;
    case 0xb:
    case 0xc: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int index = acGetCmdArg(args, 0).getIntData();
        EfID effect = (EfID)acGetCmdArg(args, 1).getIntData();
        int node;
        if (type == 0xc) {
            soModelModule& modelModule = moduleAccesser->getModelModule();
            node = modelModule.getNodeId(acGetCmdArg(args, 2).getStringData());
            if (node == 0xffffffff) {
                return true;
            }
        } else {
            node = acGetCmdArg(args, 2).getIntData();
        }
        float interval = acGetCmdArg(args, 3).getFloatData();
        u32 flags = 2;
        if (acGetCmdArg(args, 4).getBoolData() == true) {
            flags |= 1;
        }
        reqContinual(effect, interval, node, flags, index);
        return true;
    }
    case 0xd: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int index = acGetCmdArg(args, 0).getIntData();
        if (index == -1) {
            removeAllContinual();
        } else {
            removeContinual(index);
        }
        return true;
    }
    case 0x14: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int flags = acGetCmdArg(args, 0).getIntData();
        bool p2;
        if (acGetCmdArg(args, 1).getArgType() == 3) {
            p2 = acGetCmdArg(args, 1).getBoolData();
        } else {
            return true;
        }
        killAll(flags, p2, true);
        return true;
    }
    case 0x15: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int kind = acGetCmdArg(args, 0).getIntData();
        bool p2 = acGetCmdArg(args, 1).getBoolData();
        bool p3 = acGetCmdArg(args, 2).getBoolData();
        if (static_cast<const soArrayFixed<const acCmdArgConv>&>(args).size() == 4) {
            acCmdArg arg = acGetCmdArg(args, 3);
            if (arg.getArgType() == 0) {
                kind += arg.getIntData();
            } else if (arg.getArgType() == 5) {
                kind += soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
            }
        }
        g_ecMgr->killEffectGroup(m_groupId, 0xFFFF00, p2, p3, kind);
        return true;
    }
    case 0x16: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        acCmdArg arg = acGetCmdArg(args, 0);
        int handle;
        if (arg.getArgType() == 5) {
            handle = soValueAccesser::getValueInt(moduleAccesser, arg.getValueIndexData(), 0);
        } else {
            return true;
        }
        remove(handle);
        return true;
    }
    case 0x1d: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        removeAll(acGetCmdArg(args, 0).getIntData());
        return true;
    }
    case 0x1e: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        int index = acGetCmdArg(args, 0).getIntData();
        float frame = 0.0f;
        if (acmd->getArgNum() > 1) {
            frame = acGetCmdArg(args, 1).getFloatData();
        }
        reqCommon(index, frame);
        return true;
    }
    case 0x1f: {
        soArrayContractibleTable<const acCmdArgConv> args = acmd->getArgList();
        removeCommon(acGetCmdArg(args, 0).getIntData());
        return true;
    }
    case 0x20:
        resetCommon();
        return true;
    default:
        return m_screen.notifyEventAnimCmd(acmd, moduleAccesser) == 1;
    }
}

bool soEffectModuleImpl::isObserv(char unk1) {
    return unk1 == 0x11;
}

void soEffectModuleImpl::notifyEventDestructInstance(soModuleAccesser* moduleAccesser) {
    killAll(4, true, true);
}

void soEffectModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (!statusData->m_isKeepEffect) {
        killAll(1, false, true);
        removeAllAfterImage(1, 0);
        int num = m_continuals->size();
        for (int i = 0; i < num; i++) {
            if (m_continuals->at(i).m_isActive == true) {
                if (m_continuals->at(i).unk2A == true) {
                    m_continuals->at(i).m_isActive = false;
                }
            }
        }
        int index = m_commonIndex;
        if (index != -1 && m_commonTable[index].m_isStatusEnd == true) {
            m_moduleAccesser->getAnimCmdModule().resetInterpreter(m_commonInterpreter, m_moduleAccesser, -1, 0.0f);
            m_commonIndex = -1;
        }
    }
}

void soEffectModuleImpl::notifyEventCollisionAttack(float power, const soCollisionLog* collisionLog, soModuleAccesser* moduleAccesser) {
    switch (collisionLog->m_kind) {
    case 0:
        if ((u8)collisionLog->_40 == 1) {
            // HYPOTHESIS: a plain hit kind of 1 spawns effect 0x20 at the hit position.
            Vec3f pos;
            Vec3f rot(0.0f, 0.0f, 0.0f);
            pos = collisionLog->m_pos;
            req(static_cast<EfID>(0x20), &pos, &rot, 1.0f, 0, -1);
        }
        break;
    }
}

void soEffectModuleImpl::notifyEventCollisionShield(soCollisionAttackModule* attackModule, float power, const soCollisionLog* collisionLog, int groupIndex, float posX, float posY, soModuleAccesser* moduleAccesser) {
    if (!attackModule->getData(collisionLog->m_collsionIndex, collisionLog->m_isAbsolute)->m_noTransaction) {
        Vec3f pos;
        Vec3f rot(0.0f, 0.0f, 0.0f);
        pos = collisionLog->m_pos;
        req(static_cast<EfID>(m_shieldEffect), &pos, &rot, 1.0f, 0, -1);
    }
}

void soEffectModuleImpl::notifyEventCollisionShieldSearch(soCollisionSearchModule* searchModule, const soCollisionLog* collisionLog, u32 groupIndex, soModuleAccesser* moduleAccesser) {
    if (searchModule->getData(collisionLog->m_collsionIndex)->m_unk14f) {
        Vec3f pos;
        Vec3f rot(0.0f, 0.0f, 0.0f);
        pos = collisionLog->m_pos;
        req(static_cast<EfID>(m_shieldEffect), &pos, &rot, 1.0f, 0, -1);
    }
}

void soCollisionShieldEventObserver::addObserver(short param1, s8 param2) {
    addObserverSub(param1, this, param2);
}

void soEffectModuleImpl::setShieldEffect(int shieldEffect) {
    m_shieldEffect = shieldEffect;
}

bool soEffectModuleImpl::isSyncScale() {
    return m_isSyncScale;
}

void soEffectModuleImpl::setSyncScale(bool sync) {
    m_isSyncScale = sync;
}

bool soEffectModuleImpl::isSyncVisibility() {
    return m_isSyncVisibility;
}

void soEffectModuleImpl::setSyncVisibility(bool sync) {
    m_isSyncVisibility = sync;
}

template bool soArrayListEnumerator<soEffectModuleImpl::soEffectCommonPreserver, s8>::isEnd() const;
template soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::~soArrayList();
template soEffectModuleImpl::soEffectCommonPreserver& soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::at(s32);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::unshift(const soEffectModuleImpl::soEffectCommonPreserver&);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::shift();
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::size() const;
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::clear();
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::capacity() const;
template soArrayListEnumerator<soEffectModuleImpl::soEffectCommonPreserver, s8> soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::getEnumerator();
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::getArrayIndex(s32) const;
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::insertSub(s32, s32);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::eraseSub(s32);
template void soEventObserver<soCollisionShieldEventObserver>::addObserver(s16, s8);
template soArray<soEffectModuleImpl::soEffectCommonPreserver>::~soArray();
template soArrayContractible<soEffectModuleImpl::soEffectCommonPreserver>::~soArrayContractible();
template bool soArrayFixed<soEffectModuleImpl::soEffectCommonPreserver>::isEmpty() const;
template soArrayFixed<soEffectModuleImpl::soEffectCommonPreserver>::~soArrayFixed();
template soArrayListUnit<soEffectModuleImpl::soEffectCommonPreserver, s8>::soArrayListUnit();
template soArrayListUnit<soEffectModuleImpl::soEffectCommonPreserver, s8>::~soArrayListUnit();
template const soEffectModuleImpl::soEffectCommonPreserver& soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::at(s32) const;
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::push(const soEffectModuleImpl::soEffectCommonPreserver&);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::pop();
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::insert(s32, const soEffectModuleImpl::soEffectCommonPreserver&);
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::erase(s32);
template bool soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::isFull() const;
template void soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::set(s32, const soEffectModuleImpl::soEffectCommonPreserver&, s32);
template bool soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::isNull() const;
template s32 soArrayList<soEffectModuleImpl::soEffectCommonPreserver, 10>::shiftFreeArrayIndex(s32);
