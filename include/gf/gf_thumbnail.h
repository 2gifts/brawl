#pragma once

#include <types.h>

// HYPOTHESIS: the thumbnail helper of the EFB copy manager; the map names its functions in gf_thumbnail.o, but they
// sit in the copy manager's text. Only the setup pass is decompiled.
class gfThumbnail {
public:
    // Sets up an orthographic screen-space pass the size of the EFB for drawing the thumbnail.
    static void drawSetup();
};
