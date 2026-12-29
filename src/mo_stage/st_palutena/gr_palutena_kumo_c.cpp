#define MT_VEC3F_ADD_FRESH_REGS_LEFT_FIRST
#define MT_VEC3F_LENGTH_SQ_PLAIN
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
#include <st_dxbigblue/gr_dxbigblue_util.h>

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
