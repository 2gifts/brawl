#define ST_ADVENTURE2_IMPL // opt-in: the stTriggerCB vtable carries the three update slots (see include/st/st_trigger.h)
#define MT_VEC3F_ADD_NATIVE_ORDER // BYTES: the sums stay in the right operand registers (as wn_poke_lizardon_rock)
#include <gf/gf_camera.h>
#include <gr/ground.h>
#include <mt/mt_vector.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/g3d/g3d_scnmdl.h>
#include <snd/snd_3d_generator.h>
#include <sr/sr_common.h>
#include <st/stage.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/st_trigger_actor_data.h>
#include <st/st_trigger.h>
#include <string.h>
#include <types.h>

// The report of the original lost its text in the release build.
static void srReportLessMastar(const char* format, ...);

stActTriggerSound::stActTriggerSound(stTriggerSoundData* data, int param)
    : m_count(1), m_infos(NULL), m_data(data), m_param(param), m_playCount(0), m_ground(NULL), m_active(true), m_snd(NULL) {
    m_infos = new (Heaps::StageInstance) stSoundInfo[m_count];
    memset(m_infos, 0, m_count * sizeof(stSoundInfo));
    m_snd = new (Heaps::StageInstance) snd3DGenerator;
}

stActTriggerSound::~stActTriggerSound() {
    if (m_snd != NULL) {
        for (u32 i = 0; i < m_count; i++) {
            if (m_infos[i].m_isPlaying != 0) {
                m_snd->stopSE(m_infos[i].m_handle, 0);
            }
        }
        delete m_snd;
    }
    m_snd = NULL;
    if (m_infos != NULL) {
        delete[] m_infos;
    }
    m_infos = NULL;
}

void stActTriggerSound::userProc() {
    for (u32 i = 0; i < m_count; i++) {
        if (m_active != false) {
            int index = findFreeInfo();
            if (index >= 0) {
                m_active = false;
                stSoundInfo* info = &m_infos[index];
                int handle = m_snd->prepareSE(m_data[0].m_sndId, -1);
                if (handle == -1) {
                    srReportLessMastar("Can't prepare SE. ID= %d\n", m_data[0].m_sndId);
                } else {
                    info->m_isPlaying = 1;
                    info->m_sndId = m_data[0].m_sndId;
                    info->m_state = 1;
                    info->m_timer = 0.0f;
                    info->m_handle = handle;
                    m_playCount++;
                }
            }
        }
    }
}

static void srReportLessMastar(const char* format, ...) { }

void stActTriggerSound::updatePos(int index) {
    stSoundInfo* info = &m_infos[index];
    Vec3f* offset = &m_data[index].m_offset;
    info->m_pos.m_x = offset->m_x;
    info->m_pos.m_y = offset->m_y;
    info->m_pos.m_z = offset->m_z;
    if (m_data[index].m_followCamera != 0) {
        gfCameraManager* manager = gfCameraManager::getManager();
        if (manager != NULL) {
            Vec3f camera;
            camera.m_x = manager->m_cameras[0].m_centerPos.m_x;
            camera.m_y = manager->m_cameras[0].m_centerPos.m_y;
            camera.m_z = manager->m_cameras[0].m_centerPos.m_z;
            info->m_pos = camera + m_data[index].m_offset;
        }
    } else if (m_ground != NULL) {
        nw4r::g3d::ResMdl resMdl = static_cast<nw4r::g3d::ScnMdlSimple*>(m_ground->m_sceneModels[0])->m_resMdl;
        nw4r::g3d::ResNode node = resMdl.GetResNode(m_data[index].m_nodeName);
        if (node.IsValid()) {
            Vec3f translation;
            translation.m_x = node.ptr()->m_translation.m_x;
            translation.m_y = node.ptr()->m_translation.m_y;
            translation.m_z = node.ptr()->m_translation.m_z;
            info->m_pos = translation + m_data[index].m_offset;
        }
    }
    if (m_snd != NULL) {
        m_snd->setPos(&info->m_pos);
    }
}

void stActTriggerSound::updateBegin() {
    stSoundInfo* info;
    u32 i;
    for (i = 0; i < m_count; i++) {
        info = &m_infos[i];
        if (info->m_isPlaying != 0) {
            switch (info->m_state) {
            case 1:
                info->m_timer = 0.0f;
                info->m_state = 2;
            case 2:
                if (m_snd->isPreparedSE(info->m_handle)) {
                    updatePos(i);
                    info->m_state = 3;
                }
                break;
            case 3:
                m_snd->startSE(info->m_handle, 0);
                info->m_state = 4;
                break;
            case 4:
            case 5:
                if (!m_snd->isPlay(info->m_handle)) {
                    info->m_state = 7;
                } else if (m_data[i].m_unk5 != 0) {
                    updatePos(i);
                }
                break;
            }
        }
    }
}

void stActTriggerSound::updateEnd() {
    for (u32 i = 0; i < m_count; i++) {
        stSoundInfo* info = &m_infos[i];
        if (info->m_isPlaying != 0) {
            switch (info->m_state) {
            case 7:
                info->m_state = 8;
            case 8:
                m_infos[i].m_isPlaying = 0;
                m_playCount--;
                break;
            }
        }
    }
}
