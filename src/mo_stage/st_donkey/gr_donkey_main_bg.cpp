#define MT_VEC3F_SUB_FRESH_REGS_RESULT_FIRST
#define MT_VEC3F_MUL_INLINE
#define MT_VEC3F_SCALE_FRESH_REGS
#include <gr/gr_calc_world_callback.h>
#include <math.h>
#include <memory.h>
#include <string.h>
#include <stdlib.h>

#include <st_donkey/gr_donkey.h>
#include <st_donkey/gr_donkey_anim.h>

// ---- main background ----

inline grDonkeyMainBg::grDonkeyMainBg(const char* taskName) : grDonkey(taskName) {
    m_motion = 5;
    m_posGimmickWork = NULL;
    memset(m_node, 0, sizeof(m_node));
}

grDonkeyMainBg* grDonkeyMainBg::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grDonkeyMainBg* ground = new (Heaps::StageInstance) grDonkeyMainBg(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grDonkeyMainBg::~grDonkeyMainBg() { }

// Publishes the positions of all the nodes to the stage.
void grDonkeyMainBg::processAnim() {
    Ground::processAnim();
    if (m_posGimmickWork != NULL) {
        getNodePosition(&m_posGimmickWork[0], 0, m_node[0]);
        getNodePosition(&m_posGimmickWork[1], 0, m_node[1]);
        getNodePosition(&m_posGimmickWork[2], 0, m_node[2]);
        getNodePosition(&m_posGimmickWork[3], 0, m_node[3]);
        getNodePosition(&m_posGimmickWork[4], 0, m_node[4]);
        getNodePosition(&m_posGimmickWork[5], 0, m_node[5]);
        getNodePosition(&m_posGimmickWork[6], 0, m_node[6]);
        getNodePosition(&m_posGimmickWork[7], 0, m_node[7]);
        getNodePosition(&m_posGimmickWork[8], 0, m_node[8]);
        getNodePosition(&m_posGimmickWork[9], 0, m_node[9]);
        getNodePosition(&m_posGimmickWork[10], 0, m_node[10]);
        getNodePosition(&m_posGimmickWork[11], 0, m_node[11]);
        getNodePosition(&m_posGimmickWork[12], 0, m_node[12]);
        getNodePosition(&m_posGimmickWork[13], 0, m_node[13]);
        getNodePosition(&m_posGimmickWork[14], 0, m_node[14]);
        getNodePosition(&m_posGimmickWork[15], 0, m_node[15]);
        getNodePosition(&m_posGimmickWork[16], 0, m_node[16]);
        getNodePosition(&m_posGimmickWork[17], 0, m_node[17]);
        getNodePosition(&m_posGimmickWork[18], 0, m_node[18]);
        getNodePosition(&m_posGimmickWork[19], 0, m_node[19]);
        getNodePosition(&m_posGimmickWork[20], 0, m_node[20]);
        getNodePosition(&m_posGimmickWork[21], 0, m_node[21]);
        getNodePosition(&m_posGimmickWork[22], 0, m_node[22]);
        getNodePosition(&m_posGimmickWork[23], 0, m_node[23]);
        getNodePosition(&m_posGimmickWork[24], 0, m_node[24]);
        getNodePosition(&m_posGimmickWork[25], 0, m_node[25]);
        getNodePosition(&m_posGimmickWork[26], 0, m_node[26]);
        getNodePosition(&m_posGimmickWork[27], 0, m_node[27]);
        getNodePosition(&m_posGimmickWork[28], 0, m_node[28]);
        getNodePosition(&m_posGimmickWork[29], 0, m_node[29]);
        getNodePosition(&m_posGimmickWork[30], 0, m_node[30]);
        getNodePosition(&m_posGimmickWork[31], 0, m_node[31]);
        getNodePosition(&m_posGimmickWork[32], 0, m_node[32]);
        getNodePosition(&m_posGimmickWork[33], 0, m_node[33]);
        getNodePosition(&m_posGimmickWork[34], 0, m_node[34]);
        getNodePosition(&m_posGimmickWork[35], 0, m_node[35]);
        getNodePosition(&m_posGimmickWork[36], 0, m_node[36]);
        getNodePosition(&m_posGimmickWork[37], 0, m_node[37]);
        getNodePosition(&m_posGimmickWork[38], 0, m_node[38]);
        getNodePosition(&m_posGimmickWork[39], 0, m_node[39]);
        getNodePosition(&m_posGimmickWork[40], 0, m_node[40]);
        getNodePosition(&m_posGimmickWork[41], 0, m_node[41]);
        getNodePosition(&m_posGimmickWork[42], 0, m_node[42]);
    }
}

// The node names: Donkey Kong, Jack, the four lift ends, the twelve score digits, the ten ladders, the two fireball tracks
// (five and seven waypoints) and the three items.
bool grDonkeyMainBg::setNode() {
    bool result = grGimmick::setNode();
    getNodeIndex(&m_node[0], 0, "Position_DonkeyKong");
    getNodeIndex(&m_node[1], 0, "Position_Jack");
    getNodeIndex(&m_node[2], 0, "Position_Elevator_L1");
    getNodeIndex(&m_node[3], 0, "Position_Elevator_L2");
    getNodeIndex(&m_node[4], 0, "Position_Elevator_R1");
    getNodeIndex(&m_node[5], 0, "Position_Elevator_R2");
    getNodeIndex(&m_node[6], 0, "Position__Score_01");
    getNodeIndex(&m_node[7], 0, "Position__Score_02");
    getNodeIndex(&m_node[8], 0, "Position__Score_03");
    getNodeIndex(&m_node[9], 0, "Position__Score_04");
    getNodeIndex(&m_node[10], 0, "Position__Score_05");
    getNodeIndex(&m_node[11], 0, "Position__Score_06");
    getNodeIndex(&m_node[12], 0, "Position__Score_07");
    getNodeIndex(&m_node[13], 0, "Position__Score_08");
    getNodeIndex(&m_node[14], 0, "Position__Score_09");
    getNodeIndex(&m_node[15], 0, "Position__Score_10");
    getNodeIndex(&m_node[16], 0, "Position__Score_11");
    getNodeIndex(&m_node[17], 0, "Position__Score_12");
    getNodeIndex(&m_node[18], 0, "hasigo_09");
    getNodeIndex(&m_node[19], 0, "hasigo_07");
    getNodeIndex(&m_node[20], 0, "hasigo_08");
    getNodeIndex(&m_node[21], 0, "hasigo_06");
    getNodeIndex(&m_node[22], 0, "hasigo_02");
    getNodeIndex(&m_node[23], 0, "hasigo_01");
    getNodeIndex(&m_node[24], 0, "hasigo_05");
    getNodeIndex(&m_node[25], 0, "hasigo_11");
    getNodeIndex(&m_node[26], 0, "hasigo_10");
    getNodeIndex(&m_node[27], 0, "hasigo_04");
    getNodeIndex(&m_node[28], 0, "Position_fireball_A_01");
    getNodeIndex(&m_node[29], 0, "Position_fireball_A_02");
    getNodeIndex(&m_node[30], 0, "Position_fireball_A_03");
    getNodeIndex(&m_node[31], 0, "Position_fireball_A_04");
    getNodeIndex(&m_node[32], 0, "Position_fireball_A_05");
    getNodeIndex(&m_node[33], 0, "Position_fireball_B_01");
    getNodeIndex(&m_node[34], 0, "Position_fireball_B_02");
    getNodeIndex(&m_node[35], 0, "Position_fireball_B_03");
    getNodeIndex(&m_node[36], 0, "Position_fireball_B_04");
    getNodeIndex(&m_node[37], 0, "Position_fireball_B_05");
    getNodeIndex(&m_node[38], 0, "Position_fireball_B_06");
    getNodeIndex(&m_node[39], 0, "Position_fireball_B_07");
    getNodeIndex(&m_node[40], 0, "Position_Parasol");
    getNodeIndex(&m_node[41], 0, "Position_Handbag");
    getNodeIndex(&m_node[42], 0, "Position_Hat");
    return result;
}

// The animation of the backdrop (5 animations).
void grDonkeyMainBg::setMotion(u32 animId, bool shouldLoop, bool force, float* frameCount) {
    if (m_motion == animId && force == 0) {
        return;
    }

    nw4r::g3d::ScnMdl* sceneMdl = *m_sceneModels;
    if (sceneMdl == NULL) {
        return;
    }

    gfModelAnimation* modelAnim = *m_modelAnims;
    if (modelAnim == NULL) {
        return;
    }

    nw4r::g3d::ResMdl model = sceneMdl->m_resMdl;
    if (!model.IsValid()) {
        return;
    }

    modelAnim->unbindNodeAnim(sceneMdl);
    modelAnim->unbindVisibleAnim(sceneMdl);
    modelAnim->unbindTexAnim(sceneMdl);
    modelAnim->unbindTexSrtAnim(sceneMdl);
    modelAnim->unbindMatColAnim(sceneMdl);
    m_motion = animId;

    if (animId >= 5) {
        return;
    }

    bool result = (modelAnim->m_resFile.GetResAnmChrNumEntries() > animId);
    if (result) {
        grDonkeySetChrAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmVisNumEntries() > animId);
    if (result) {
        grDonkeySetVisibilityAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexPatNumEntries() > animId);
    if (result) {
        grDonkeySetTexPatAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmTexSrtNumEntries() > animId);
    if (result) {
        grDonkeySetTexSrtAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    result = (modelAnim->m_resFile.GetResAnmClrNumEntries() > animId);
    if (result) {
        grDonkeySetColorAnim2(animId, model, modelAnim, Heaps::StageInstance);
    }

    gfModelAnimation::bind(sceneMdl, modelAnim);
    modelAnim->setFrame(0.0);
    modelAnim->setUpdateRate(1.0);
    modelAnim->setLoop(shouldLoop);

    if (frameCount != NULL) {
        *frameCount = modelAnim->getFrameCount();
    }
}
