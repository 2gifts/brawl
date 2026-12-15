#include <types.h>

class csElement;

// The coin shooter game object (sora_minigame coinshooter.o) as the elements see it.
// HYPOTHESIS: the parameter of entryElement is the element's group; the type of the default (3) is a guess.
class csCoinshooter {
public:
    void entryElement(csElement* element, const int& group);
    void removeElement(csElement* element);
};

// The coin shooter of the module (bss 0x8).
// TODO: clean up - name it once coinshooter.cpp is decompiled.
extern csCoinshooter* lbl_20_bss_8;

// BYTES: not const: the original keeps the 3 in .data (the first word of the unit, before the vtable); a const would be
// placed in .rodata.
static int s_defaultElementGroup = 3;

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

csElement::csElement() {
    m_isActive = true;
    lbl_20_bss_8->entryElement(this, s_defaultElementGroup);
}

csElement::csElement(int group) {
    m_isActive = true;
    lbl_20_bss_8->entryElement(this, group);
}

csElement::~csElement() {
    lbl_20_bss_8->removeElement(this);
}
