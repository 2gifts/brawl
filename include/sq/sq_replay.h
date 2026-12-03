#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqReplay : public gfSequence {
public:
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12[0x2];

    static sqReplay* create();
    sqReplay(const char* name) : gfSequence(name), unk8(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
    void setupKumiteReplay();
    bool checkHomerunVirsusReplay();
};
static_assert(sizeof(sqReplay) == 0x14, "Class is wrong size!");
