#pragma once

#include <StaticAssert.h>
#include <gf/gf_task.h>
#include <sc/sc_melee.h>
#include <types.h>

// The scene of the stage builder (module sora_scene): a melee scene on the edit stage, with the edit protocol rule.
class scEdit : public scMelee {
public:
    scEdit(const char* name) : scMelee(name) { }
    static scEdit* create();
    virtual void start();
    virtual s32 exit();
    virtual ~scEdit() { }
    virtual void setModule();
};
static_assert(sizeof(scEdit) == 0x100, "Class is wrong size!");
