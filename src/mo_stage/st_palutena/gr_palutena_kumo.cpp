#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_LENGTH_SQ_INLINE
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#include <gr/gr_calc_world_callback.h>
#include <math.h>
#include <memory.h>
#include <mt/mt_prng.h>
#include <mt/mt_trig.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <nw4r/math/math_triangular.h>
#include <snd/snd_system.h>

#include <st_palutena/gr_palutena.h>

grPalutenaAshibaKumo* grPalutenaAshibaKumo::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grPalutenaAshibaKumo* ground = new (Heaps::StageInstance) grPalutenaAshibaKumo(taskName, true);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

// MATCH-ONLY: create() uses the inline two-argument overload; this copy keeps the base constructor call out of line.
#pragma push
#pragma dont_inline on
grPalutenaAshibaKumo::grPalutenaAshibaKumo(const char* taskName) : grPalutena(taskName) {
    m_posGimmick = NULL;
}
#pragma pop

grPalutenaAshibaKumo::~grPalutenaAshibaKumo() {
}

grPalutenaAshibaKumoC* grPalutenaAshibaKumoC::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grPalutenaAshibaKumoC* ground = new (Heaps::StageInstance) grPalutenaAshibaKumoC(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grPalutenaAshibaKumoC::grPalutenaAshibaKumoC(const char* taskName) : grPalutenaAshibaKumo(taskName) {
}

grPalutenaAshibaKumoC::~grPalutenaAshibaKumoC() {
}

// The position of the node of the cloud is published for the chain.
void grPalutenaAshibaKumoC::processAnim() {
    Ground::processAnim();
    if (m_posGimmick != NULL) {
        getNodePosition(m_posGimmick, 0, m_nodeIndex);
    }
}

grPalutenaAshibaKumoD* grPalutenaAshibaKumoD::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grPalutenaAshibaKumoD* ground = new (Heaps::StageInstance) grPalutenaAshibaKumoD(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grPalutenaAshibaKumoD::grPalutenaAshibaKumoD(const char* taskName) : grPalutenaAshibaKumo(taskName) {
    m_phase = 0;
    m_landState = 0;
    m_time = 0.0f;
    m_time2 = 0.0f;
    m_landTime = 0.0f;
    m_landed = 0;
    m_fromLeft = 0;
    unk16E = 0;
    m_flyOut = 0;
    m_unk170 = 1;
    unk174 = 44.0f;
    unk178 = 5.0f;
    unk17C = 56.0f;
    m_flyTime = 0.0f;
    m_flyRate = 1.0f;
    unk188 = 0.0f;
    m_scale = 1.0f;
    m_scaleMul = 0.97f;
    m_speed = 0.0f;
    m_angle = 0.0f;
    m_translate.m_x = 0.0f;
    m_translate.m_y = 0.0f;
    m_translate.m_z = 0.0f;
    m_landing.m_x = 0.0f;
    m_landing.m_y = 0.0f;
    m_landing.m_z = 0.0f;
    unk1BC.m_x = 0.0f;
    unk1BC.m_y = 0.0f;
    unk1BC.m_z = 0.0f;
    m_node = 0;
    m_landTimer = 0.0f;
    m_ashibaLevel = 0;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 0x10;
}

grPalutenaAshibaKumoD::~grPalutenaAshibaKumoD() {
}

bool grPalutenaAshibaKumoD::setNode() {
    bool result = grGimmick::setNode();
    getNodeIndex(&m_node, 0, "AshibaDKumo_kusari");
    return result;
}

void grPalutenaAshibaKumoD::processAnim() {
    Ground::processAnim();
    if (m_posGimmick != NULL) {
        getNodePosition(m_posGimmick + 1, 0, m_node);
    }
}

void grPalutenaAshibaKumoD::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateMove(deltaFrame);
        updateLanding(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// The cloud flies in at an angle (state 1 picks the way), slows down (2 / 3), turns to follow the line to the chain's end
// (4) and shrinks away (5) when it leaves the picture.
void grPalutenaAshibaKumoD::updateMove(float deltaFrame) {
    // MATCH-ONLY: mention the later constants first so the literal pool has the original order.
    (void)0.25f;
    (void)2.0f;
    (void)0.017453292f;
    (void)32768.0f;
    (void)(1.0f / 256.0f);
    (void)0.75f;
    (void)16384.0f;
    (void)0.024543693f;
    (void)57.29578f;
    (void)360.0f;
    (void)180.0f;
    (void)210.0f;
    (void)-1.0f;
    (void)0.125f;
    stPalutenaData* data = static_cast<stPalutenaData*>(getStageData());
    if (data == NULL) {
        return;
    }
    m_time = m_time + deltaFrame;
    m_time2 = m_time2 + deltaFrame;
    switch (m_phase) {
    case 0: {
        if (m_time >= m_flyTime) {
            m_phase = 1;
        }
        break;
    }
    case 1: {
        m_flyTime = data->unk30 + (data->unk34 - data->unk30) * randf();
        m_flyRate = data->unk38 + (data->unk3C - data->unk38) * randf();
        float angle;
        if (m_fromLeft == 1) {
            angle = data->unk48 + data->unk4C * 0.25f + data->unk4C * randf();
        } else {
            angle = (data->unk48 - data->unk4C) + (data->unk4C * 2.0f) * randf();
        }
        m_fromLeft = 0;
        float radian = angle * 0.017453292f;
        m_scale = 1.0f;
        m_angle = radian;
        unk16E = 0;
        m_flyOut = 0;
        m_unk170 = 0;
        float speed = data->unk40 + (data->unk44 - data->unk40) * randf();
        m_landed = 0;
        m_time = 0.0f;
        m_time2 = 0.0f;
        m_speed = speed;
        m_phase = 2;
        break;
    }
    case 2: {
        Vec3f pos;
        pos.m_x = m_translate.m_x;
        pos.m_y = m_translate.m_y;
        pos.m_z = m_translate.m_z;
        float rate = m_time2 / (m_flyTime * m_flyRate);
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        float eased = nw4r::math::SinFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32((u16)(int)(rate * 32768.0f))));
        float distance = eased * (m_speed * deltaFrame);
        if (m_time2 >= m_flyTime * m_flyRate * 0.75f) {
            m_time2 = 0.0f;
            m_speed = distance;
            m_phase = 3;
            unk188 = 0.25f;
            m_landed = 1;
        } else {
            float sine;
            float cosine;
            mtSinCosf(m_angle, &sine, &cosine);
            pos.m_x = pos.m_x + cosine * distance;
            pos.m_y = pos.m_y + sine * distance;
            m_translate = pos;
            if (m_time >= m_flyTime) {
                m_phase = 1;
            }
        }
        break;
    }
    case 3: {
        Vec3f pos;
        pos.m_x = m_translate.m_x;
        pos.m_y = m_translate.m_y;
        pos.m_z = m_translate.m_z;
        float rate = m_time2 / (m_flyTime * (1.0f - m_flyRate) + unk188 * (m_flyTime * m_flyRate));
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        float eased = nw4r::math::SinFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32((u16)(int)(rate * 16384.0f))));
        float distance = m_scale * ((1.0f - eased) * (m_speed * deltaFrame));
        float sine;
        float cosine;
        mtSinCosf(m_angle, &sine, &cosine);
        pos.m_x = pos.m_x + cosine * distance;
        pos.m_y = pos.m_y + sine * distance;
        m_translate = pos;
        if (m_time >= m_flyTime) {
            m_phase = 1;
        }
        break;
    }
    case 4: {
        // the cloud turns towards the line that runs from one end of the chain to the other
        Vec3f* ends = m_posGimmick;
        Vec3f line;
        line = ends[0] - ends[1];
        float degree = nw4r::math::Atan2FIdx(line.m_y, line.m_x) * 0.024543693f * 57.29578f;
        if (degree < 0.0f) {
            degree += 360.0f;
        }
        float current = m_angle * 57.29578f;
        if (180.0f < current) {
            current = current - 360.0f;
        }
        float target;
        if (degree < 210.0f) {
            degree = degree + current * 0.125f * -1.0f;
            degree = nw4r::math::FSelect(degree - 180.0f, degree, 180.0f);
            target = nw4r::math::FSelect(degree - 210.0f, 210.0f, degree);
        } else if (degree < 240.0f) {
            degree = degree + current * 0.35f * -1.0f;
            degree = nw4r::math::FSelect(degree - 210.0f, degree, 210.0f);
            target = nw4r::math::FSelect(degree - 240.0f, 240.0f, degree);
        } else {
            degree = degree + current * 0.125f * -1.0f;
            degree = nw4r::math::FSelect(degree - 240.0f, degree, 240.0f);
            target = nw4r::math::FSelect(degree - 270.0f, 270.0f, degree);
        }
        m_angle = target * 0.017453292f;
        if (m_landed == 1) {
            m_speed = m_speed * data->unk50;
            m_phase = 3;
        } else {
            float rate = m_time2 / (m_flyTime * m_flyRate);
            if (rate < 0.0f) {
                rate = 0.0f;
            }
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            float eased = nw4r::math::SinFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32((u16)(int)(rate * 32768.0f))));
            float speed = m_speed * eased;
            m_time2 = 0.0f;
            unk188 = 1.0f - eased;
            m_phase = 3;
            m_landed = 1;
            m_speed = speed * data->unk50;
        }
        Vec3f soundPos;
        soundPos = m_translate + m_landing;
        m_snd.setPos(&soundPos);
        m_snd.playSE(static_cast<SndID>(0x1CE0), 0, 0, -1);
        break;
    }
    case 5: {
        if (m_landed == 1) {
            m_phase = 3;
        } else {
            float rate = m_time2 / (m_flyTime * m_flyRate);
            if (rate < 0.0f) {
                rate = 0.0f;
            }
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            float eased = nw4r::math::SinFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32((u16)(int)(rate * 32768.0f))));
            m_phase = 3;
            m_speed *= eased;
            m_time2 = 0.0f;
            unk188 = 1.0f - eased;
            m_landed = 1;
        }
        break;
    }
    }
    if (m_unk170 != 1) {
        Vec3f* ends = m_posGimmick;
        Vec3f line;
        line = ends[1] - ends[0];
        float length;
        float lengthSq = line.lengthSq();
        if ((float)fabs(lengthSq) <= 1.17549435e-38f) {
            length = 0.0f;
        } else {
            length = lengthSq * rsqrtf(lengthSq);
        }
        if (length >= unk174) {
            m_phase = 4;
            m_unk170 = 1;
        }
    }
    if (m_flyOut == 1) {
        m_scale = m_scale * m_scaleMul;
        if (m_scale < 0.0f) {
            m_scale = 0.0f;
        }
    } else {
        if (m_angle < 0.0f && m_angle > -3.1415927f && m_posGimmick[1].m_y < unk178) {
            m_fromLeft = 1;
            m_flyOut = 1;
        }
        if ((m_angle > 1.5707964f || m_angle < -1.5707964f) && m_posGimmick[1].m_x < unk17C) {
            unk16E = 1;
            m_flyOut = 1;
        }
        if (m_flyOut == 1) {
            m_phase = 5;
        }
    }
}

void grPalutenaAshibaKumoD::updateLanding(float deltaFrame) {
    m_landTimer = m_landTimer - deltaFrame;
    if (m_landTimer < 0.0f) {
        m_landTimer = 0.0f;
    }
    switch (m_landState) {
    // MATCH-ONLY: the empty case gives the original's compare tree.
    case 0:
        break;
    case 1: {
        m_landTime = m_landTime + deltaFrame;
        float rate = m_landTime / 8.0f;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        if (rate == 1.0f) {
            m_landState = 2;
            m_landTime = 0.0f;
        }
        m_landing.m_y = nw4r::math::SinFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32((u16)(int)(rate * 16384.0f)))) * -3.0f;
        break;
    }
    case 2: {
        m_landTime = m_landTime + deltaFrame;
        float rate = m_landTime / 12.0f;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        if (rate == 1.0f) {
            m_landState = 0;
            m_landTime = 0.0f;
        }
        m_landing.m_y = -0.5f - (1.0f - nw4r::math::SinFIdx(NW4R_MATH_IDX_TO_FIDX(nw4r::math::U16ToF32((u16)(int)(rate * 16384.0f))))) * 2.5f;
        break;
    }
    }
    if (m_landTimer == 0.0f) {
        m_landing.m_y = m_landing.m_y + deltaFrame * 0.025f;
        if (m_landing.m_y > 0.0f) {
            m_landing.m_y = 0.0f;
        }
    }
}

void grPalutenaAshibaKumoD::updateCallBack(float deltaFrame) {
    grCalcWorldCallBack* calcWorldCallBack = &m_calcWorldCallBack;
    if (calcWorldCallBack != NULL) {
        nw4r::g3d::ScnMdl* scnMdl = m_sceneModels[0];
        if (scnMdl != NULL) {
            if (scnMdl->m_calcWorldCallBack == NULL) {
                calcWorldCallBack->m_index = 0;
                scnMdl->m_calcWorldCallBack = calcWorldCallBack;
                scnMdl->EnableScnMdlCallbackTiming(1);
                scnMdl->m_nodeIndex = m_nodeIndex;
            }
            grNodeCallbackData* data = &calcWorldCallBack->m_nodeCallbackDatas[0];
            Vec3f offset = grPalutenaAddVec(&m_translate, &m_landing);
            data->m_offsetPos.m_x = offset.m_x;
            data->m_offsetPos.m_y = offset.m_y;
            data->m_offsetPos.m_z = offset.m_z;

        }
    }
}

void grPalutenaAshibaKumoD::getTranslate_Delta(Vec3f* out) {
    if (out == NULL) {
        return;
    }
    out->m_x = m_translate.m_x;
    out->m_y = m_translate.m_y;
    out->m_z = m_translate.m_z;
}

// A fighter lands on the cloud (only while the platform it carries is broken).
void grPalutenaAshibaKumoD::receiveCollMsg_Landing(grCollStatus* collStatus, grCollisionJoint* collisionJoint, bool isFirstContact) {
    if (m_ashibaLevel != 4) {
        return;
    }
    bool start = false;
    if (m_landTimer == 0.0f) {
        start = true;
    }
    if (isFirstContact == 1) {
        start = true;
    }
    m_landTimer = 5.0f;
    if (start == 1) {
        m_landState = 1;
    }
}
