#include <so/anim/so_anim_cmd_interpreter_effect.h>
#include <so/so_module_accesser.h>

void soAnimCmdInterpreterEffect::interpretNotSystemCmd() {
    const acAnimCmd* currCmd = getCurrentCmd();
    if (currCmd->isNull() != true && currCmd->getGroup() == 0x11) {
        m_effectScreen->notifyEventAnimCmd(currCmd, &g_soModuleAccesserNull);
    }
}
