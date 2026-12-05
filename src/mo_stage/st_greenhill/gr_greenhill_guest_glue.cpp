// The guests of the Green Hill Zone stage and the run line they follow. The original is ONE translation unit
// (.text 0xC06C..0xCD70, .rodata 0xE0..0xF8 shared pool, .data 0x4280..0x46E0 with the GuestLine vtable before the Guest one).

#include <st_greenhill/gr_greenhill.h>
#include <st_greenhill/gr_greenhill_anim.h>
#include <st_greenhill/st_greenhill.h>
#include <gr/gr_calc_world_callback.h>

// unit in the original (.text 0xC06C..0xCD70): vtables come out in reverse class order (GuestLine .data 0x4280..0x44C0 before
// Guest 0x44C0..0x46E0, dtk reports a cyclic link order if they are carved as separate units) and both share the rodata
// pool at 0xE0..0xF8. Merge the six units, then carve .data 0x4280..0x46E0 and .rodata 0xE0..0xF8 on the merged unit.


inline grGreenhillGuest::grGreenhillGuest(const char* taskName) : grGreenhill(taskName) {
    unk158 = NULL;
    grCalcWorldCallBack* callback = &m_calcWorldCallBack;
    if (callback == NULL) {
        return;
    }
    callback->m_numNodeCallbackData = 1;
    callback->initialize(false, Heaps::StageInstance);
    callback->m_nodeCallbackDatas[0].m_flags |= 8;
}

grGreenhillGuest* grGreenhillGuest::create(int mdlIndex, const char* nodeName, const char* taskName) {
    grGreenhillGuest* ground = new (Heaps::StageInstance) grGreenhillGuest(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(nodeName);
    }
    return ground;
}

grGreenhillGuest::~grGreenhillGuest() {
}

void grGreenhillGuest::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateActive(deltaFrame);
        updateCallBack(deltaFrame);
    }
}

// A guest waits until the stage hands it a cheering state (3), plays its sound once its motion is far enough and
// advances its progress until the stage resets it (5).
void grGreenhillGuest::updateActive(float deltaFrame) {
    grGreenhillGuestParam* data = (grGreenhillGuestParam*)getStageData();
    if (data == NULL) {
        return;
    }

    switch (m_state) {
    case 0:
        setMotionLoop(true, 0);
        setVisibility(false);
        m_state = 1;
        // fall through
    case 1:
        if (unk158->unk00 == 3) {
            setVisibility(true);
            m_state = 8;
        }
        break;
    case 8:
        if (unk164 == 0 && getMotionFrame(0) >= 370.0f) {
            int sound;
            switch (unk158->unk01) {
            case 0:
                sound = 0x1d1b;
                break;
            case 1:
                sound = 0x1d1c;
                break;
            case 2:
                sound = 0x1d1a;
                break;
            default:
                return;
            }
            m_sndGenerator.playSE(static_cast<SndID>(sound), 0, 0, -1);
            unk164 = 1;
        }
        unk158->unk34 += data->unk40;
        if (unk158->unk34 > data->unk44) {
            unk158->unk34 = data->unk44;
        }
        if (unk158->unk00 == 5) {
            unk164 = 0;
            m_state = 0;
        }
        break;
    }
}

// The guest model follows the matrix the stage keeps for it (turned by a fixed angle), and its sound follows the model.
void grGreenhillGuest::updateCallBack(float deltaFrame) {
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
            Vec3f pos = unk158->unk04.getTranslation();
            Vec3f rot;
            unk158->unk04.getRotate(&rot);
            Matrix matrix;
            matrix = unk158->unk04;
            Matrix identity;
            matrix.rotY(1.5707964f);
            matrix.mul(&identity, &matrix);
            calcWorldCallBack->m_nodeCallbackDatas[0].m_matrix = matrix;
            m_sndGenerator.setPos(&pos);
        }
    }
}

inline grGreenhillGuestLine::grGreenhillGuestLine(const char* taskName) : grGreenhill(taskName) {
    unk158 = NULL;
    m_nodeIndex = 0;
    m_animId = 1;
    m_motionEndFrame = 0.0f;
}

grGreenhillGuestLine* grGreenhillGuestLine::create(int mdlIndex, const char* nodeName, const char* taskName) {
    grGreenhillGuestLine* ground = new (Heaps::StageInstance) grGreenhillGuestLine(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(nodeName);
    }
    return ground;
}

grGreenhillGuestLine::~grGreenhillGuestLine() {
}

// The guests' matrices follow the run line node.
void grGreenhillGuestLine::processAnim() {
    Ground::processAnim();
    if (unk158 != NULL) {
        getNodeMatrix(&unk158->unk04, 0, m_nodeIndex);
    }
}

void grGreenhillGuestLine::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateActive(deltaFrame);
    }
}

// The run line waits for the stage to start the guests (state 3), plays its animation at the guests' pace and
// tells the stage it is done (5) when the animation reaches its end frame.
void grGreenhillGuestLine::updateActive(float deltaFrame) {
    switch (m_state) {
    case 0:
        setMotion(1, false, true, NULL);
        setVisibility(false);
        m_state = 1;
        // fall through
    case 1:
        if (unk158->unk00 == 3) {
            setMotion(0, false, true, &m_motionEndFrame);
            setVisibility(true);
            m_state = 8;
        }
        break;
    case 8:
        m_motionRatio = unk158->unk34;
        if (getMotionFrame(0) >= m_motionEndFrame) {
            unk158->unk00 = 5;
            m_state = 0;
        }
        break;
    }
}

bool grGreenhillGuestLine::setNode() {
    bool result = grGimmick::setNode();
    getNodeIndex(&m_nodeIndex, 0, "ChrRunNode");
    return result;
}

// Only animation 0 exists on the run line.
void grGreenhillGuestLine::setMotion(u32 animId, bool shouldLoop, bool force, float* frameCount) {
    GR_GREENHILL_SET_MOTION(m_animId, 1)
}
