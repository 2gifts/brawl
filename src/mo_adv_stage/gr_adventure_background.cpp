#define ST_ADVENTURE2_IMPL
#include <gf/gf_camera.h>
#include <nw4r/g3d/g3d_scnmdlsmpl.h>
#include <sora_adv_stage/gr_adventure_background.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <st/stage.h>
#include <string.h>

grAdventureBackGround::grAdventureBackGround(int index, const char* nodeName) {
    m_index = index;
    m_isFound = false;
    m_node = nw4r::g3d::ResNode();
    unk10 = 0;
    m_nodePos.m_x = 0.0f;
    m_nodePos.m_y = 0.0f;
    m_nodePos.m_z = 0.0f;
    m_offset.m_x = 0.0f;
    m_offset.m_y = 0.0f;
    m_offset.m_z = 0.0f;
    m_scale.m_x = 0.0f;
    m_scale.m_y = 0.0f;
    memset(m_nodeName, 0, sizeof(m_nodeName));
    strncpy(m_nodeName, nodeName, sizeof(m_nodeName) - 1);
}

grAdventureBackGround::~grAdventureBackGround() { }

// TODO(match): 92.29%. Only the float registers and the order of the loads differ (the original keeps the camera x/y in
// f9/f8 and z in f7, ours in f7/f6/f4); declaration, statement and initializer orders of cameraPos and pos, a Vec3f
// constructor and plain float locals were tried (the permuter reached 19.5 from 23.75).
void grAdventureBackGround::update(float deltaFrame) {
    if (m_isFound && m_node.IsValid()) {
        gfCameraManager* cameraManager = gfCameraManager::getManager();
        if (cameraManager != NULL) {
            Vec3f cameraPos;
            Vec3f pos;
            cameraPos = cameraManager->m_cameras[0].m_centerPos;
            pos.m_x = m_nodePos.m_x + (cameraPos.m_x * m_scale.m_x - m_offset.m_x);
            pos.m_y = m_nodePos.m_y + (cameraPos.m_y * m_scale.m_y - m_offset.m_y);
            pos.m_z = m_nodePos.m_z - m_offset.m_z;
            m_node.SetTranslate(pos.m_x, pos.m_y, pos.m_z);
        }
    }
}

bool grAdventureBackGround::setBackGround(nw4r::g3d::ScnMdl* sceneModel) {
    m_isFound = false;
    m_scale.m_x = 0.0f;
    m_scale.m_y = 0.0f;
    m_nodePos.m_x = 0.0f;
    m_nodePos.m_y = 0.0f;
    m_nodePos.m_z = 0.0f;
    m_offset.m_x = 0.0f;
    m_offset.m_y = 0.0f;
    m_offset.m_z = 0.0f;
    nw4r::g3d::ResMdl resMdl = static_cast<nw4r::g3d::ScnMdlSimple*>(sceneModel)->m_resMdl;
    if (!resMdl.IsValid()) {
        return false;
    }
    nw4r::g3d::ResNode node = resMdl.GetResNode(m_nodeName);
    if (!node.IsValid()) {
        return false;
    }
    m_isFound = true;
    m_node = node;
    m_nodePos.m_x = node.ptr()->m_translation.m_x;
    m_nodePos.m_y = node.ptr()->m_translation.m_y;
    m_nodePos.m_z = node.ptr()->m_translation.m_z;
    stAdventure2* stage = dynamic_cast<stAdventure2*>(g_Stage);
    const float* params = stage->m_backGroundParams;
    if (params != NULL) {
        m_scale.m_x = params[m_index];
        params += m_index;
        m_scale.m_y = params[4];
        m_offset.m_x = params[8];
        m_offset.m_y = params[12];
        m_offset.m_z = params[16];
    }
    return true;
}
