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
