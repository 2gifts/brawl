// Local BrawlHeaders shadow: adds an accessor of the state bit (scMelee::process tests it before it ends the kept screen).
#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>

class gfKeepFrameBuffer {
    bool m_isActive : 1;
    bool m_needsUpdate : 1;
public:
    bool isActive() const { return m_isActive; }
    void endKeepScreen();
    void startKeepScreen();
    void render();
    void update();
};
static_assert(sizeof(gfKeepFrameBuffer) == 1, "Class is the wrong size!");
