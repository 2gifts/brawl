#include <st_mariopast/gr_mariopast.h>

// MATCH-ONLY: deadstripped function that makes this unit emit Ground::setMdlIndex first (as in gr_donkey.cpp)
static void emitSetMdlIndex(grMarioPast* ground, s32 mdlIndex) {
    ground->setMdlIndex(mdlIndex);
}

grMarioPast::grMarioPast(const char* taskName) : grYakumono(taskName) {
    m_state = 0;
    unk154 = 0.0f;
    setupMelee();
}

grMarioPast::~grMarioPast() {
}
