#define IT_CUSTOMIZER_DTORS_UNIT // the four customizers with inline overrides are defined inline, see it/it_customizer.h
#include <ft/ft_manager.h>
#include <it/it_customizer.h>
#include <types.h>

// MATCH-ONLY: deleting through each base forces its weak destructor (the base destructor of itCustomizerInterface stays out of this unit).
template class itCustomizer<itShadowCustomizer>;
void vela_itShadowCustomizer(itCustomizer<itShadowCustomizer>* p) { delete p; }
template class itCustomizer<itSlowCustomizer>;
void vela_itSlowCustomizer(itCustomizer<itSlowCustomizer>* p) { delete p; }
template class itCustomizer<itLittlemacCustomizer>;
void vela_itLittlemacCustomizer(itCustomizer<itLittlemacCustomizer>* p) { delete p; }
template class itCustomizer<itDiddyPeanutsCustomizer>;
void vela_itDiddyPeanutsCustomizer(itCustomizer<itDiddyPeanutsCustomizer>* p) { delete p; }
template class itCustomizer<itBadgeCustomizer>;
void vela_itBadgeCustomizer(itCustomizer<itBadgeCustomizer>* p) { delete p; }
template class itCustomizer<itKusudamaCustomizer>;
void vela_itKusudamaCustomizer(itCustomizer<itKusudamaCustomizer>* p) { delete p; }
void vela_d_itKusudamaCustomizer(itKusudamaCustomizer* p) { delete p; }
template class itCustomizer<itUsagiHatCustomizer>;
void vela_itUsagiHatCustomizer(itCustomizer<itUsagiHatCustomizer>* p) { delete p; }
template class itCustomizer<itJeffPencilCustomizer>;
void vela_itJeffPencilCustomizer(itCustomizer<itJeffPencilCustomizer>* p) { delete p; }
template class itCustomizer<itJeffCustomizer>;
void vela_itJeffCustomizer(itCustomizer<itJeffCustomizer>* p) { delete p; }
template class itCustomizer<itManaphyCustomizer>;
void vela_itManaphyCustomizer(itCustomizer<itManaphyCustomizer>* p) { delete p; }
template class itCustomizer<itCBoxCustomizer>;
void vela_itCBoxCustomizer(itCustomizer<itCBoxCustomizer>* p) { delete p; }
template class itCustomizer<itTingleCustomizer>;
void vela_itTingleCustomizer(itCustomizer<itTingleCustomizer>* p) { delete p; }
template class itCustomizer<itMoneyCustomizer>;
void vela_itMoneyCustomizer(itCustomizer<itMoneyCustomizer>* p) { delete p; }
template class itCustomizer<itHeririnCustomizer>;
void vela_itHeririnCustomizer(itCustomizer<itHeririnCustomizer>* p) { delete p; }
template class itCustomizer<itGokulinCustomizer>;
void vela_itGokulinCustomizer(itCustomizer<itGokulinCustomizer>* p) { delete p; }
template class itCustomizer<itTeamHealingCustomizer>;
void vela_itTeamHealingCustomizer(itCustomizer<itTeamHealingCustomizer>* p) { delete p; }
template class itCustomizer<itDoseisanCustomizer>;
void vela_itDoseisanCustomizer(itCustomizer<itDoseisanCustomizer>* p) { delete p; }
template class itCustomizer<itDevilCustomizer>;
void vela_itDevilCustomizer(itCustomizer<itDevilCustomizer>* p) { delete p; }
template class itCustomizer<itLinkBombCustomizer>;
void vela_itLinkBombCustomizer(itCustomizer<itLinkBombCustomizer>* p) { delete p; }
template class itCustomizer<itBombheiCustomizer>;
void vela_itBombheiCustomizer(itCustomizer<itBombheiCustomizer>* p) { delete p; }
template class itCustomizer<itGreenShellCustomizer>;
void vela_itGreenShellCustomizer(itCustomizer<itGreenShellCustomizer>* p) { delete p; }
template class itCustomizer<itPasaranCustomizer>;
void vela_itPasaranCustomizer(itCustomizer<itPasaranCustomizer>* p) { delete p; }
template class itCustomizer<itGoldenHammerCustomizer>;
void vela_itGoldenHammerCustomizer(itCustomizer<itGoldenHammerCustomizer>* p) { delete p; }
template class itCustomizer<itHammerCustomizer>;
void vela_itHammerCustomizer(itCustomizer<itHammerCustomizer>* p) { delete p; }
template class itCustomizer<itCurryShotCustomizer>;
void vela_itCurryShotCustomizer(itCustomizer<itCurryShotCustomizer>* p) { delete p; }
template class itCustomizer<itHarisenCustomizer>;
void vela_itHarisenCustomizer(itCustomizer<itHarisenCustomizer>* p) { delete p; }
template class itCustomizer<itWarpstarCustomizer>;
void vela_itWarpstarCustomizer(itCustomizer<itWarpstarCustomizer>* p) { delete p; }
template class itCustomizer<itDragoonSightCustomizer>;
void vela_itDragoonSightCustomizer(itCustomizer<itDragoonSightCustomizer>* p) { delete p; }
template class itCustomizer<itDragoonSetCustomizer>;
void vela_itDragoonSetCustomizer(itCustomizer<itDragoonSetCustomizer>* p) { delete p; }
template class itCustomizer<itRobotGyroCustomizer>;
void vela_itRobotGyroCustomizer(itCustomizer<itRobotGyroCustomizer>* p) { delete p; }
template class itCustomizer<itMetalBlockCustomizer>;
void vela_itMetalBlockCustomizer(itCustomizer<itMetalBlockCustomizer>* p) { delete p; }
template class itCustomizer<itThunderCustomizer>;
void vela_itThunderCustomizer(itCustomizer<itThunderCustomizer>* p) { delete p; }
template class itCustomizer<itTuchCustomizer>;
void vela_itTuchCustomizer(itCustomizer<itTuchCustomizer>* p) { delete p; }
template class itCustomizer<itMetroidCustomizer>;
void vela_itMetroidCustomizer(itCustomizer<itMetroidCustomizer>* p) { delete p; }
template class itCustomizer<itSmartBombCustomizer>;
void vela_itSmartBombCustomizer(itCustomizer<itSmartBombCustomizer>* p) { delete p; }
template class itCustomizer<itSmokeScreenCustomizer>;
void vela_itSmokeScreenCustomizer(itCustomizer<itSmokeScreenCustomizer>* p) { delete p; }
template class itCustomizer<itChewingCustomizer>;
void vela_itChewingCustomizer(itCustomizer<itChewingCustomizer>* p) { delete p; }
template class itCustomizer<itWarioBikeCustomizer>;
void vela_itWarioBikeCustomizer(itCustomizer<itWarioBikeCustomizer>* p) { delete p; }
template class itCustomizer<itSpringCustomizer>;
void vela_itSpringCustomizer(itCustomizer<itSpringCustomizer>* p) { delete p; }
template class itCustomizer<itNintendogsHiCustomizer>;
void vela_itNintendogsHiCustomizer(itCustomizer<itNintendogsHiCustomizer>* p) { delete p; }
template class itCustomizer<itFigureCustomizer>;
void vela_itFigureCustomizer(itCustomizer<itFigureCustomizer>* p) { delete p; }
template class itCustomizer<itBeamSwordCustomizer>;
void vela_itBeamSwordCustomizer(itCustomizer<itBeamSwordCustomizer>* p) { delete p; }
template class itCustomizer<itStarRodShotCustomizer>;
void vela_itStarRodShotCustomizer(itCustomizer<itStarRodShotCustomizer>* p) { delete p; }
void vela_d_itStarRodShotCustomizer(itStarRodShotCustomizer* p) { delete p; }
template class itCustomizer<itStarRodCustomizer>;
void vela_itStarRodCustomizer(itCustomizer<itStarRodCustomizer>* p) { delete p; }
template class itCustomizer<itRipStickFlowerCustomizer>;
void vela_itRipStickFlowerCustomizer(itCustomizer<itRipStickFlowerCustomizer>* p) { delete p; }
void vela_d_itRipStickFlowerCustomizer(itRipStickFlowerCustomizer* p) { delete p; }
template class itCustomizer<itRipStickCustomizer>;
void vela_itRipStickCustomizer(itCustomizer<itRipStickCustomizer>* p) { delete p; }
template class itCustomizer<itClackerCustomizer>;
void vela_itClackerCustomizer(itCustomizer<itClackerCustomizer>* p) { delete p; }
template class itCustomizer<itRayGunShotCustomizer>;
void vela_itRayGunShotCustomizer(itCustomizer<itRayGunShotCustomizer>* p) { delete p; }
template class itCustomizer<itRayGunCustomizer>;
void vela_itRayGunCustomizer(itCustomizer<itRayGunCustomizer>* p) { delete p; }
template class itCustomizer<itFireFlowerCustomizer>;
void vela_itFireFlowerCustomizer(itCustomizer<itFireFlowerCustomizer>* p) { delete p; }
template class itCustomizer<itSuperScopeCustomizer>;
void vela_itSuperScopeCustomizer(itCustomizer<itSuperScopeCustomizer>* p) { delete p; }
template class itCustomizer<itSandbagCustomizer>;
void vela_itSandbagCustomizer(itCustomizer<itSandbagCustomizer>* p) { delete p; }
template class itCustomizer<itSonansCustomizer>;
void vela_itSonansCustomizer(itCustomizer<itSonansCustomizer>* p) { delete p; }
template class itCustomizer<itKatanaAnaCustomizer>;
void vela_itKatanaAnaCustomizer(itCustomizer<itKatanaAnaCustomizer>* p) { delete p; }
template class itCustomizer<itSmashBallCustomizer>;
void vela_itSmashBallCustomizer(itCustomizer<itSmashBallCustomizer>* p) { delete p; }
template class itCustomizer<itBananaCustomizer>;
void vela_itBananaCustomizer(itCustomizer<itBananaCustomizer>* p) { delete p; }
template class itCustomizer<itAroarosCustomizer>;
void vela_itAroarosCustomizer(itCustomizer<itAroarosCustomizer>* p) { delete p; }
void vela_d_itAroarosCustomizer(itAroarosCustomizer* p) { delete p; }
template class itCustomizer<itResetsanCustomizer>;
void vela_itResetsanCustomizer(itCustomizer<itResetsanCustomizer>* p) { delete p; }

// The inline overrides of the four customizers that define them.
#pragma dont_inline on
void vela_o_itKusudamaCustomizer(itKusudamaCustomizer* p) { p->itKusudamaCustomizer::isUsePhysics(0); }
void vela_o_itStarRodShotCustomizer(itStarRodShotCustomizer* p) { p->itStarRodShotCustomizer::getKineticFlags(0); }
void vela_o_itRipStickFlowerCustomizer(itRipStickFlowerCustomizer* p) { p->itRipStickFlowerCustomizer::isUsePhysics(0); }
void vela_o_itAroarosCustomizer(itAroarosCustomizer* p) { p->itAroarosCustomizer::getKineticFlags(0); }
#pragma dont_inline reset
