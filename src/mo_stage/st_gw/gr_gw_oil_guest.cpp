#define YK_STAGE_NO_BIND_TAIL // the native st_gw soDamageTransactor vtables stop at checkDownDamage
#define SO_ARRAY_VECTOR_NATIVE // native soArrayVector declaration order ...
#define SO_ARRAY_VECTOR_STAGE_ORDER // ... in the stage-REL order of the weak hit-part vector members
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#define YK_STAGE_INLINE // inline members of the shared SO headers that the stage RELs emit themselves
#define YK_STAGE_FULL // ... and the ones of the hit objects with an attack module and an event observer
#define YK_DATA_INLINE_CTOR // the ykData / ykDataGroup constructors are inline in this REL
#define SO_COLLISION_GROUP_ALIGNED // the hit object embeds soArrayVector<soCollisionGroup, 1> with 4-byte aligned elements
#define SO_COLLISION_GROUP_MEMBERWISE // ... and copies the group member by member

#include <ai/ai_mgr.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <types.h>
#include <yk/yk_no_hit_normal.h>
#include <yk/yk_normal.h>

// BYTES: instantiation order. The original completes soArrayVector<soCollisionHitPart, 1> before the grGWOilGuest class, which moves their
// vtables and RTTI against it in .data; the size check comes first (as gr_norfair_wall, so_null's sizeof order).
static_assert(sizeof(soArrayVector<soCollisionHitPart, 1>) == 0x74, "Class is wrong size!");
#include <st_gw/gr_gw_anim.h>
#include <st_gw/gr_gw_item.h>
#include <st_gw/gr_gw_oil_guest.h>

grGWOilGuest* grGWOilGuest::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grGWOilGuest* ground = new (Heaps::StageInstance) grGWOilGuest(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grGWOilGuest::grGWOilGuest(const char* taskName) : grGW(taskName), m_snd() {
    m_dataGuest = NULL;
    m_sceneWork = NULL;
    m_sceneNo = 4;
    m_pos.m_x = 0.0f;
    m_pos.m_y = 0.0f;
    m_pos.m_z = 0.0f;
    m_type = 0x10;
    m_played = 0;
    m_yakumonoMade = 0;
    m_hitData = NULL;
    m_hitSimple = NULL;
    m_hitSet = NULL;
    m_dataGroup = NULL;
    m_data = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_nodeCallbackDatas[0].m_flags |= 1;
}

grGWOilGuest::~grGWOilGuest() {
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

void grGWOilGuest::update(float deltaFrame) {
    if (m_isUpdate) {
        updateYakumono(deltaFrame);
        updateScaleBase(deltaFrame);
        updateActive(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The hit object is made when the guest is first updated; after that it follows the place of the guest.
void grGWOilGuest::updateYakumono(float deltaFrame) {
    if (m_yakumonoMade == 1) {
        Vec3f pos;
        getNodePosition(&pos, 0, static_cast<u32>(0));
        setPos(&pos);
    } else {
        setHit();
        if (m_yakumono != NULL) {
            m_yakumonoMade = 1;
        }
    }
}

// The guest is shown while its scene plays, walks to the place of the guest data (the index changes every few frames) and is
// hidden while the oil spills on it (the guest data says it is angry).
void grGWOilGuest::updateActive(float deltaFrame) {
    float* data = static_cast<float*>(getStageData());
    if (data != NULL) {
        m_timer -= deltaFrame;
        if (m_timer < 0.0f) {
            m_timer = 0.0f;
        }
        switch (m_state) {
        case 0:
            setMotion(1, false, true, NULL);
            setVisibility(0);
            disableHit(0, 0);
            m_dataGuest->unk60 = 0;
            m_state = 1;
            break;
        case 1:
            if (*m_sceneWork == m_sceneNo) {
                setMotion(0, true, true, &m_frameCount);
                setMotionFrame(m_frameCount, 0);
                m_frameLast = m_frameCount;
                if (m_motionRatio > 0.0f) {
                    m_motionRatio *= -1.0f;
                }
                m_played = 0;
                m_state = 3;
            }
            break;
        case 3:
            if (*m_sceneWork != m_sceneNo) {
                setMotion(0, false, true, &m_frameCount);
                if (m_motionRatio < 0.0f) {
                    m_motionRatio *= -1.0f;
                }
                disableHit(0, 0);
                m_state = 4;
            } else {
                if (m_dataGuest->unk60 == 1) {
                    switch (m_type) {
                    case 0:
                        setVisibility(0);
                        break;
                    }
                    disableHit(0, 0);
                    m_state = 5;
                } else {
                    if (!m_isVisible) {
                        setVisibility(1);
                    }
                    if (m_played == 0) {
                        if (getMotionFrame(0) > m_frameLast && m_motion == 0) {
                            setMotion(1, false, false, NULL);
                            m_played = 1;
                            enableHit(0, 0);
                        } else {
                            m_frameLast = getMotionFrame(0);
                        }
                    }
                    if (m_timer == 0.0f) {
                        float r = randf();
                        if (r < 0.25f) {
                            m_dataGuest->unk61 = 0;
                        } else if (r < 0.5f) {
                            m_dataGuest->unk61 = 1;
                        } else if (r < 0.75f) {
                            m_dataGuest->unk61 = 2;
                        } else {
                            m_dataGuest->unk61 = 3;
                        }
                        m_timer = data[24] + (data[25] - data[24]) * randf();
                    }
                }
            }
            break;
        case 5:
            if (*m_sceneWork != m_sceneNo) {
                setMotion(0, false, true, &m_frameCount);
                if (m_motionRatio < 0.0f) {
                    m_motionRatio *= -1.0f;
                }
                disableHit(0, 0);
                m_state = 4;
            } else {
                if (m_dataGuest->unk60 == 0) {
                    setVisibility(1);
                    enableHit(0, 0);
                    m_state = 3;
                } else {
                    switch (m_type) {
                    case 2:
                        if (m_dataGuest->unk61 < 4) {
                            setVisibility(1);
                        } else {
                            setVisibility(0);
                        }
                        break;
                    }
                }
            }
            break;
        case 4:
            if (getMotionFrame(0) >= m_frameCount) {
                m_state = 0;
            }
            break;
        }
        Vec3f* pos = &m_dataGuest->unk0[m_dataGuest->unk61];
        m_pos.m_x = pos->m_x;
        m_pos.m_y = pos->m_y;
        m_pos.m_z = pos->m_z;
    }
}

void grGWOilGuest::updateCallBack(float deltaFrame) {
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
            grNodeCallbackData* data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_pos.m_x = m_pos.m_x;
            data->m_pos.m_y = m_pos.m_y;
            data->m_pos.m_z = m_pos.m_z;
            Vec3f scale = m_scale * 0.9f;
            data = calcWorldCallBack->m_nodeCallbackDatas;
            data->m_scale.m_x = scale.m_x;
            data->m_scale.m_y = scale.m_y;
            data->m_scale.m_z = scale.m_z;
        }
    }
}

// The hit object of the guest: one capsule (from 20 units over the guest down to the guest, 10 wide) that fighters hit.
void grGWOilGuest::setHit() {
    m_hitData = new (Heaps::StageInstance) soCollisionHitData;
    m_hitSimple = new (Heaps::StageInstance) soCollisionHitData::Simple;
    m_hitSet = new (Heaps::StageInstance) soSet<soCollisionHitData::Simple>;
    m_dataGroup = new (Heaps::StageInstance) ykDataGroup;
    m_data = new (Heaps::StageInstance) ykData;

    m_hitData->m_startOffsetPos.m_x = 0.0f;
    m_hitData->m_startOffsetPos.m_y = 20.0f;
    m_hitData->m_startOffsetPos.m_z = 0.0f;
    m_hitData->m_endOffsetPos.m_x = 0.0f;
    m_hitData->m_endOffsetPos.m_y = 0.0f;
    m_hitData->m_endOffsetPos.m_z = 0.0f;
    m_hitData->m_size = 10.0f;
    m_hitData->m_shapeType = soCollision::Shape_Capsule;
    *m_hitSimple = *m_hitData;
    m_hitSimple->m_height = soCollisionHitData::Height_Low;
    m_hitSimple->m_nodeIndex = 0;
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
    typedef ykNormal<soCollisionAttackModuleBuildConfig<soCollision::Category_Gimmick, 1, 0, soCollisionAttackModuleImpl, 1, false, true>,
                     soCollisionHitModuleBuildConfig<soCollision::Category_Gimmick, 1, 1, soCollisionHitModuleImpl, 0x3FF, true> >
        Config;
    Config* yakumono = new (Heaps::StageInstance) Config(&info);
    setYakumono(yakumono);
}

// The guest was hit (the oil spilled on it): it turns angry (the guest data says so) and makes a sound.
void grGWOilGuest::onDamage(int index, soDamage* damage, soDamageAttackerInfo* attackerInfo) {
    m_yakumono->getDamage();
    if (m_dataGuest != NULL) {
        if (m_dataGuest->unk60 != 1) {
            m_snd.playSE(static_cast<SndID>(0x1C94), 0, 0, -1);
            m_snd.setPos(&m_pos);
        }
        m_dataGuest->unk60 = 1;
    }
}
