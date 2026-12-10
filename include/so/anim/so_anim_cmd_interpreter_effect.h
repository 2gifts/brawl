#pragma once

#include <ac/ac_cmd_interpreter.h>
#include <so/effect/so_effect_screen.h>

class soAnimCmdInterpreterEffect : public acCmdInterpreter {
    soEffectScreen* m_effectScreen;

public:
    virtual void interpretNotSystemCmd();
};
