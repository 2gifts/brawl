// Local BrawlHeaders shadow: adds the screen-handle array, constructor and destructor of soEffectScreen.
#pragma once

// SO_EFFECT_SCREEN_FWD (opt-in, so_effect_module_impl): only the names, so the module accesser (and with it the anim-command
// wrapper type record) is defined after soEffectModuleImpl, as in the original .data.
#ifdef SO_EFFECT_SCREEN_FWD
class acAnimCmd;
class soModuleAccesser;
#else
#include <ac/ac_anim_cmd_impl.h>
#include <so/so_module_accesser.h>
#endif
#include <StaticAssert.h>

class efScreenHandle;
struct _GXColor;
template <class T> class soArray;

class soEffectScreen {
public:
    soArray<efScreenHandle>* m_handles;

    soEffectScreen(soArray<efScreenHandle>* handles);
    ~soEffectScreen();
    void fill(int index, int frames, const _GXColor& color, int layer, int priority);
    void clear(int index, int frames);
    void clearAll();
    bool notifyEventAnimCmd(const acAnimCmd* cmd, soModuleAccesser* accessor);
};
static_assert(sizeof(soEffectScreen) == 4, "Class is wrong size!");
