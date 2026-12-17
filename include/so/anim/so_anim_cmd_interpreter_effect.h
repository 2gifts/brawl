#pragma once

#include <ac/ac_cmd_interpreter.h>
#include <so/effect/so_effect_screen.h>

class soAnimCmdInterpreterEffect : public acCmdInterpreter {
    soEffectScreen* m_effectScreen;

public:
    // HYPOTHESIS: the screen-effect interpreter has no fixed time step (-1.0f) and no reset mode.
    soAnimCmdInterpreterEffect(soArrayVector<acCmdInterpreterStackData, 8>* stack, soEffectScreen* effectScreen, u8 resetMode = 0) :
        acCmdInterpreter(stack, 1, 0, &resetMode, -1.0f), m_effectScreen(effectScreen) { }
    virtual void interpretNotSystemCmd();
};
