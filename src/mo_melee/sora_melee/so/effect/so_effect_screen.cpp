#include <ef/ef_screen.h>
#include <ef/ef_screen_handle.h>
#include <so/effect/so_effect_screen.h>
#include <so/so_array.h>
#include <so/so_value_accesser.h>
#include <types.h>

soEffectScreen::soEffectScreen(soArray<efScreenHandle>* handles) : m_handles(handles) { }

soEffectScreen::~soEffectScreen() { }

// efScreen::cancelFill (the map name); src/mo_stage/st_dxzebes/st_dxzebes.cpp calls it by this stand-in name.
extern "C" void fn_8005E3C8(efScreen* screen, efScreenHandle* handle, float frames);

void soEffectScreen::fill(int index, int frames, const GXColor& color, int layer, int priority) {
    GXColor updateSource;
    if (index == -1) {
        GXColor fillColor = {color.r, color.g, color.b, color.a};
        efScreenHandle handle;
        handle.unk0 = (u32)g_efScreen->requestFill(0.0f, layer, priority, &fillColor) >> 24;
        fn_8005E3C8(g_efScreen, &handle, frames);
    } else if (m_handles->at(index).isValid() == true) {
        updateSource.r = color.r;
        updateSource.g = color.g;
        updateSource.b = color.b;
        updateSource.a = color.a;
        efScreenHandle handle = m_handles->at(index);
        GXColor updateColor = updateSource;
        g_efScreen->requestFill(handle, frames, &updateColor);
    } else {
        GXColor fillColor = {color.r, color.g, color.b, color.a};
        u8 handle = (u32)g_efScreen->requestFill(frames, layer, priority, &fillColor) >> 24;
        efScreenHandle& storedHandle = m_handles->at(index);
        storedHandle.unk0 = handle;
    }
}

void soEffectScreen::clear(int index, int frames) {
    if (m_handles->at(index).isValid() == true) {
        efScreenHandle handle = m_handles->at(index);
        fn_8005E3C8(g_efScreen, &handle, frames);
        efScreenHandle& storedHandle = m_handles->at(index);
        storedHandle.unk0 = -1;
    }
}

void soEffectScreen::clearAll() {
    for (int index = 0; index < m_handles->size(); ++index) {
        if (m_handles->at(index).isValid() == true) {
            efScreenHandle handle = m_handles->at(index);
            fn_8005E3C8(g_efScreen, &handle, 0.0f);
            m_handles->at(index).unk0 = -1;
        }
    }
}

// Screen fill anim cmds: type 0x17 fills (index, frames, r, g, b, a, [layer = 6], [priority = 0x80]; the frame count
// may be a value-accesser variable), type 0x18 clears (index, frames).
bool soEffectScreen::notifyEventAnimCmd(const acAnimCmd* constCmd, soModuleAccesser* accessor) {
    // HYPOTHESIS: the original acAnimCmd getters are const; ours are not, so the const parameter is cast away.
    acAnimCmd* cmd = const_cast<acAnimCmd*>(constCmd);
    switch (cmd->getType()) {
    case 0x17: {
        soArrayContractibleTable<const acCmdArgConv> args = cmd->getArgList();
        int index = acGetCmdArg(args, 0).getIntData();
        int frames;
        if (acGetCmdArg(args, 1).getArgType() == 5) {
            frames = soValueAccesser::getValueInt(accessor, acGetCmdArg(args, 1).getValueIndexData(), 0);
        } else {
            frames = acGetCmdArg(args, 1).getIntData();
        }
        GXColor color;
        color.r = acGetCmdArg(args, 2).getIntData();
        color.g = acGetCmdArg(args, 3).getIntData();
        color.b = acGetCmdArg(args, 4).getIntData();
        color.a = acGetCmdArg(args, 5).getIntData();
        int layer = 6;
        if (cmd->getArgNum() > 6) {
            layer = acGetCmdArg(args, 6).getIntData();
        }
        int priority = 0x80;
        if (cmd->getArgNum() > 7) {
            priority = acGetCmdArg(args, 7).getIntData();
        }
        fill(index, frames, color, layer, priority);
        return true;
    }
    case 0x18: {
        soArrayContractibleTable<const acCmdArgConv> args = cmd->getArgList();
        int index = acGetCmdArg(args, 0).getIntData();
        int frames = acGetCmdArg(args, 1).getIntData();
        clear(index, frames);
        return true;
    }
    }
    return false;
}
