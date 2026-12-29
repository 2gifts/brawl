#include <ef/ef_screen.h>
#include <ef/ef_screen_handle.h>
#include <so/effect/so_effect_screen.h>
#include <so/so_array.h>
#include <so/so_value_accesser.h>
#include <types.h>

soEffectScreen::soEffectScreen(soArray<efScreenHandle>* handles) : m_handles(handles) { }

soEffectScreen::~soEffectScreen() { }

#pragma inline_max_auto_size(2000)
// The by-value color makes each call pass a stack copy of its own (the original frame order of fill).
static inline u32 soRequestFill(float frames, int layer, int priority, GXColor color) {
    return (u32)g_efScreen->requestFill(frames, layer, priority, &color) >> 24;
}
static inline u32 soRequestFill(int frames, int layer, int priority, GXColor color) {
    return (u32)g_efScreen->requestFill(frames, layer, priority, &color) >> 24;
}
static inline void soRequestFill(efScreenHandle handle, int frames, GXColor color) {
    g_efScreen->requestFill(handle, frames, &color);
}
void soEffectScreen::fill(int index, int frames, const GXColor& color, int layer, int priority) {
    if (index == -1) {
        efScreenHandle handle;
        handle.unk0 = (u32)soRequestFill(0.0f, layer, priority, color);
        g_efScreen->cancelFill(&handle, frames);
    } else if (m_handles->at(index).isValid() == true) {
        GXColor updateSource = color;
        efScreenHandle handle = m_handles->at(index);
        soRequestFill(handle, frames, updateSource);
    } else {
        u8 handle = soRequestFill(frames, layer, priority, color);
        efScreenHandle& storedHandle = m_handles->at(index);
        storedHandle.unk0 = handle;
    }
}

void soEffectScreen::clear(int index, int frames) {
    if (m_handles->at(index).isValid() == true) {
        efScreenHandle handle = m_handles->at(index);
        g_efScreen->cancelFill(&handle, frames);
        efScreenHandle& storedHandle = m_handles->at(index);
        storedHandle.unk0 = -1;
    }
}

void soEffectScreen::clearAll() {
    for (int index = 0; index < m_handles->size(); ++index) {
        if (m_handles->at(index).isValid() == true) {
            efScreenHandle handle = m_handles->at(index);
            g_efScreen->cancelFill(&handle, 0.0f);
            m_handles->at(index).unk0 = -1;
        }
    }
}

// Screen fill anim cmds: type 0x17 fills (index, frames, r, g, b, a, [layer = 6], [priority = 0x80]; the frame count
// may be a value-accesser variable), type 0x18 clears (index, frames).
// The original inlines fill and clear here (see the pragma above fill).
bool soEffectScreen::notifyEventAnimCmd(const acAnimCmd* constCmd, soModuleAccesser* accessor) {
    // HYPOTHESIS: the original acAnimCmd getters are const; ours are not, so the const parameter is cast away.
    int index;
    int frames;
    acAnimCmd* cmd = const_cast<acAnimCmd*>(constCmd);
    switch (cmd->getType()) {
    case 0x17: {
        soArrayContractibleTable<const acCmdArgConv> args = cmd->getArgList();
        index = acGetCmdArg(args, 0).getIntData();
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
        fill(index, frames, color, layer, (u8)priority);
        return true;
    }
    case 0x18: {
        soArrayContractibleTable<const acCmdArgConv> args = cmd->getArgList();
        index = acGetCmdArg(args, 0).getIntData();
        frames = acGetCmdArg(args, 1).getIntData();
        clear(index, frames);
        return true;
    }
    }
    return false;
}
