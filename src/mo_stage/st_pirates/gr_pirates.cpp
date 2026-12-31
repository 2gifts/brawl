#define GR_GROUND_SET_MDL_INDEX // BYTES: Ground::setMdlIndex comes first in this unit (gr/ground.h, as gr_plankton_bg)
#include <gr/gr_pirates.h>

grPirates::grPirates(const char* taskName) : grYakumono(taskName) {
    m_state = 0;
    m_timer = 0.0f;
    m_ctrlFrame = NULL;
    unk15C = NULL;
    setupMelee();
}

grPirates::~grPirates() { }
