#include <nw4r/g3d/g3d_scnmdlsmpl.h>
#include <sora_adv_stage/gr_adventure_background.h>

grAdventureFighterPos* grAdventureFighterPos::create(int mdlIndex, const char* taskName) {
    grAdventureFighterPos* ground = new (Heaps::StageInstance) grAdventureFighterPos(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventureFighterPos::grAdventureFighterPos(const char* taskName) : grGimmick(taskName) {
    unk14C = 0;
    m_transparencySettings = 0;
}

grAdventureFighterPos::~grAdventureFighterPos() { }

void grAdventureFighterPos::update(float deltaFrame) { }

bool grAdventureFighterPos::getLocaterNodePosition(Vec3f* pos, const char* nodeName) {
    for (u32 i = 0; i < getModelCount(); i++) {
        nw4r::g3d::ScnMdl* sceneModel = m_sceneModels[i];
        if (sceneModel != NULL) {
            nw4r::g3d::ResMdl resMdl = static_cast<nw4r::g3d::ScnMdlSimple*>(sceneModel)->m_resMdl;
            if (resMdl.IsValid()) {
                nw4r::g3d::ResNode node = resMdl.GetResNode(nodeName);
                if (node.IsValid()) {
                    pos->m_x = node.ptr()->m_translation.m_x;
                    pos->m_y = node.ptr()->m_translation.m_y;
                    pos->m_z = node.ptr()->m_translation.m_z;
                    return true;
                }
            }
        }
    }
    return false;
}
