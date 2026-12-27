#define IT_MANAGER_IMPL
#define IT_GEN_SHEET_KIND_INLINE_CTOR // the static sheets are set directly by the initializer
#define SO_EVENT_OBSERVER_CHECK_ORDER
#include <it/it_figure_manager.h>
#include <it/it_manager.h>
#include <ft/ft_manager.h>

// This translation unit owns the static initializer emitted after it_manager's template functions.
// MATCH-ONLY: keep the manager BSS in its original order to share a single base register.
extern "C" {
extern itGenSheetKind lbl_27_bss_6490(static_cast<Stages::srStageKind>(0xFF), 0);
extern itGenSheetKind lbl_27_bss_6498(static_cast<Stages::srStageKind>(0xFF), 1);
// per kind: whether it is a weapon item (0 unknown, 1 yes, 2 no)
extern int lbl_27_bss_64A0[NUM_IT_KINDS] = { 0 };
// per kind customizers and their initialization flag
extern itCustomizerInterface* lbl_27_bss_6768[NUM_IT_KINDS] = { 0 };
extern signed char lbl_27_bss_6A30 = 0;
// HYPOTHESIS: the item manager singleton (ftManager reads the same word as an "items enabled" flag).
extern itManager* g_ftItemEnabled = NULL;
itItemStartupArchive lbl_27_bss_6A38(NULL, NULL, NULL, NULL, NULL, NULL, 0);
// the buffer the generator sheet path is built in
extern char lbl_27_bss_6A58[0x100] = { 0 };
}
// HYPOTHESIS: each customizer owns one static instance. The compiler emits the guards and
// registration records in the order of these explicit instantiations.
template <typename T> T itCustomizer<T>::unk0;

template itShadowCustomizer itCustomizer<itShadowCustomizer>::unk0;
template itSlowCustomizer itCustomizer<itSlowCustomizer>::unk0;
template itLittlemacCustomizer itCustomizer<itLittlemacCustomizer>::unk0;
template itDiddyPeanutsCustomizer itCustomizer<itDiddyPeanutsCustomizer>::unk0;
template itBadgeCustomizer itCustomizer<itBadgeCustomizer>::unk0;
template itKusudamaCustomizer itCustomizer<itKusudamaCustomizer>::unk0;
template itUsagiHatCustomizer itCustomizer<itUsagiHatCustomizer>::unk0;
template itJeffPencilCustomizer itCustomizer<itJeffPencilCustomizer>::unk0;
template itJeffCustomizer itCustomizer<itJeffCustomizer>::unk0;
template itManaphyCustomizer itCustomizer<itManaphyCustomizer>::unk0;
template itCBoxCustomizer itCustomizer<itCBoxCustomizer>::unk0;
template itTingleCustomizer itCustomizer<itTingleCustomizer>::unk0;
template itMoneyCustomizer itCustomizer<itMoneyCustomizer>::unk0;
template itHeririnCustomizer itCustomizer<itHeririnCustomizer>::unk0;
template itGokulinCustomizer itCustomizer<itGokulinCustomizer>::unk0;
template itTeamHealingCustomizer itCustomizer<itTeamHealingCustomizer>::unk0;
template itDoseisanCustomizer itCustomizer<itDoseisanCustomizer>::unk0;
template itDevilCustomizer itCustomizer<itDevilCustomizer>::unk0;
template itLinkBombCustomizer itCustomizer<itLinkBombCustomizer>::unk0;
template itBombheiCustomizer itCustomizer<itBombheiCustomizer>::unk0;
template itGreenShellCustomizer itCustomizer<itGreenShellCustomizer>::unk0;
template itPasaranCustomizer itCustomizer<itPasaranCustomizer>::unk0;
template itGoldenHammerCustomizer itCustomizer<itGoldenHammerCustomizer>::unk0;
template itHammerCustomizer itCustomizer<itHammerCustomizer>::unk0;
template itCurryShotCustomizer itCustomizer<itCurryShotCustomizer>::unk0;
template itHarisenCustomizer itCustomizer<itHarisenCustomizer>::unk0;
template itWarpstarCustomizer itCustomizer<itWarpstarCustomizer>::unk0;
template itDragoonSightCustomizer itCustomizer<itDragoonSightCustomizer>::unk0;
template itDragoonSetCustomizer itCustomizer<itDragoonSetCustomizer>::unk0;
template itRobotGyroCustomizer itCustomizer<itRobotGyroCustomizer>::unk0;
template itMetalBlockCustomizer itCustomizer<itMetalBlockCustomizer>::unk0;
template itThunderCustomizer itCustomizer<itThunderCustomizer>::unk0;
template itTuchCustomizer itCustomizer<itTuchCustomizer>::unk0;
template itMetroidCustomizer itCustomizer<itMetroidCustomizer>::unk0;
template itSmartBombCustomizer itCustomizer<itSmartBombCustomizer>::unk0;
template itSmokeScreenCustomizer itCustomizer<itSmokeScreenCustomizer>::unk0;
template itChewingCustomizer itCustomizer<itChewingCustomizer>::unk0;
template itWarioBikeCustomizer itCustomizer<itWarioBikeCustomizer>::unk0;
template itSpringCustomizer itCustomizer<itSpringCustomizer>::unk0;
template itNintendogsHiCustomizer itCustomizer<itNintendogsHiCustomizer>::unk0;
template itFigureCustomizer itCustomizer<itFigureCustomizer>::unk0;
template itBeamSwordCustomizer itCustomizer<itBeamSwordCustomizer>::unk0;
template itStarRodShotCustomizer itCustomizer<itStarRodShotCustomizer>::unk0;
template itStarRodCustomizer itCustomizer<itStarRodCustomizer>::unk0;
template itRipStickFlowerCustomizer itCustomizer<itRipStickFlowerCustomizer>::unk0;
template itRipStickCustomizer itCustomizer<itRipStickCustomizer>::unk0;
template itClackerCustomizer itCustomizer<itClackerCustomizer>::unk0;
template itRayGunShotCustomizer itCustomizer<itRayGunShotCustomizer>::unk0;
template itRayGunCustomizer itCustomizer<itRayGunCustomizer>::unk0;
template itFireFlowerCustomizer itCustomizer<itFireFlowerCustomizer>::unk0;
template itSuperScopeCustomizer itCustomizer<itSuperScopeCustomizer>::unk0;
template itSandbagCustomizer itCustomizer<itSandbagCustomizer>::unk0;
template itSonansCustomizer itCustomizer<itSonansCustomizer>::unk0;
template itKatanaAnaCustomizer itCustomizer<itKatanaAnaCustomizer>::unk0;
template itSmashBallCustomizer itCustomizer<itSmashBallCustomizer>::unk0;
template itBananaCustomizer itCustomizer<itBananaCustomizer>::unk0;
template itAroarosCustomizer itCustomizer<itAroarosCustomizer>::unk0;
template itResetsanCustomizer itCustomizer<itResetsanCustomizer>::unk0;
template itNullCustomizer itCustomizer<itNullCustomizer>::unk0;
