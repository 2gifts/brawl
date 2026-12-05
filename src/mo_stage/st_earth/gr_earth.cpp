#include <memory.h>
#include <types.h>

#include <st_earth/gr_earth.h>

// MATCH-ONLY: the original emits the weak Ground::setMdlIndex before the constructor, as if a function using it came
// first and was dropped; this unused static helper reproduces that position (a source-level cause was not found; same as
// gr_pirates.cpp, gr_norfair.cpp).
static void unusedSetMdlIndex(grEarth* ground) {
    ground->setMdlIndex(0);
}

grEarth::grEarth(const char* taskName) : grYakumono(taskName) {
    m_state = 0;
    m_timer = 0.0f;
    setupMelee();
}

grEarth::~grEarth() {
}
