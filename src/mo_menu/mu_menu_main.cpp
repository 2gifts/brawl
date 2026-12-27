// The scene of the menus is linked into two modules. sora_scene runs it; this module only keeps the members its screens
// call (getBuffer, addCommonObject, exitScene) and the base methods of the screens. The linker drops the rest.
#include "../src/mo_scene/sora_scene/mu_menu_main.cpp"
