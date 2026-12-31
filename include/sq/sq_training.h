#pragma once

#include <StaticAssert.h>
#include <gf/gf_scene.h>
#include <types.h>

class sqTraining : public gfSequence {
public:
    s32 m_step;                 // 0x08
    s32 m_nextStep;             // 0x0C the step after the change of the memory layout
    u8 m_memoryLayout;          // 0x10 what scMemoryChange is started with

    static sqTraining* create();
    sqTraining(const char* name) : gfSequence(name), m_step(0) { }
    virtual void start();
    virtual void setNext();
    virtual void exit();
};
static_assert(sizeof(sqTraining) == 0x14, "Class is wrong size!");
