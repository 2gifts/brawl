// HYPOTHESIS: the free controller has its own translation unit (the file name is not known): its vtable and type name
// follow the strings of cmAdventureController in .data, and the initialiser behind it only fills the gimmick id tables,
// which cm_controller_adventure.cpp does not use.
#include <cm/cm_controller_adventure.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>

cmAdventureFreeController::cmAdventureFreeController() {
    unkB_3 = 1;
}
