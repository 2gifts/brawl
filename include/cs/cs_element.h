#pragma once

#include <types.h>

// The base of everything that takes part in the coin shooter (sora_minigame cs_element.o): elements register themselves
// with the game when they are made and leave it when they are destroyed. The three pure virtuals fill the vtable
// slots csArticle and csWorld override (begin/after operation and the debug draw).
class csElement {
public:
    csElement();
    csElement(int group);
    virtual ~csElement();
    virtual void beginOperation() = 0;
    virtual void afterOperation() = 0;
    virtual void debugDraw() = 0;

    u8 m_isActive; // 0x4 (the vtable pointer comes first because the virtuals are declared before the member)
};
