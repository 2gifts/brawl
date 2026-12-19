#pragma once

#include <ft/builder/ft_builder_kinetic.h>
#include <ft/ft_kinetic_energy.h>
#include <so/so_kinetic_energy_normal.h>
#include <types.h>
#include <wn/wn_kinetic_energy_gravity.h>

class soModuleAccesser;

// The follower's mediator owns five energies (those of the Diddy Kong barrel): the normal energy of its own movement (0),
// gravity (1), a normal energy for pushes from outside (2), the ground movement (3) and the wind (4). The pool types follow
// the template names of the mediator in the ft_dedede map.
typedef soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder,
                           soKineticEnergyInitInfo<0, 1> > wnDededeFollowerNormalInfo;
typedef soInstancePoolInfo<wnKineticEnergyGravity, 1, soKineticEnergyHolder,
                           soKineticEnergyInitInfo<1, 1> > wnDededeFollowerGravityInfo;
typedef soInstancePoolInfo<soKineticEnergyNormal, 1, soKineticEnergyHolder,
                           soKineticEnergyInitInfo<2, 2> > wnDededeFollowerOutsideInfo;
typedef soInstancePoolInfo<soKineticEnergyGroundMovement, 1, soKineticEnergyHolder,
                           soKineticEnergyInitInfo<3, 8> > wnDededeFollowerGroundMovementInfo;
typedef soInstancePoolInfo<soKineticEnergyWindNormal, 1, soKineticEnergyHolder,
                           soKineticEnergyInitInfo<4, 4> > wnDededeFollowerWindInfo;

typedef soTypeList<wnDededeFollowerNormalInfo, soTypeListNullType> wnDededeFollowerNormalList;
typedef soTypeList<wnDededeFollowerNormalInfo,
        soTypeList<wnDededeFollowerGravityInfo, soTypeListNullType> > wnDededeFollowerGravityList;
typedef soTypeList<wnDededeFollowerNormalInfo,
        soTypeList<wnDededeFollowerGravityInfo,
        soTypeList<wnDededeFollowerOutsideInfo, soTypeListNullType> > > wnDededeFollowerOutsideList;
typedef soTypeList<wnDededeFollowerNormalInfo,
        soTypeList<wnDededeFollowerGravityInfo,
        soTypeList<wnDededeFollowerOutsideInfo,
        soTypeList<wnDededeFollowerGroundMovementInfo, soTypeListNullType> > > > wnDededeFollowerGroundMovementList;
typedef soTypeList<wnDededeFollowerNormalInfo,
        soTypeList<wnDededeFollowerGravityInfo,
        soTypeList<wnDededeFollowerOutsideInfo,
        soTypeList<wnDededeFollowerGroundMovementInfo,
        soTypeList<wnDededeFollowerWindInfo, soTypeListNullType> > > > > wnDededeFollowerBuildEnergyTypeList;

typedef soLineInvertHierarchy<wnDededeFollowerNormalList, soInstancePool, soInstancePoolRoot> wnDededeFollowerNormalPool;
typedef soLineInvertHierarchy<wnDededeFollowerGravityList, soInstancePool, soInstancePoolRoot> wnDededeFollowerGravityPool;
typedef soLineInvertHierarchy<wnDededeFollowerOutsideList, soInstancePool, soInstancePoolRoot> wnDededeFollowerOutsidePool;
typedef soLineInvertHierarchy<wnDededeFollowerGroundMovementList, soInstancePool, soInstancePoolRoot>
    wnDededeFollowerGroundMovementPool;
typedef soLineInvertHierarchy<wnDededeFollowerBuildEnergyTypeList, soInstancePool, soInstancePoolRoot>
    wnDededeFollowerKineticPools;

class wnDededeFollowerKineticTransactor {
    // HYPOTHESIS: a zeroed one-byte temporary is observed; its field meaning is unknown, and the helpers never read this.
    u8 unk0;
public:
    // HYPOTHESIS: the mediator hands over the speed as an untyped pointer; both users read a Vec2f from it.
    static void addSpeed(void* speed, wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    static void addSpeedOutside(int type, void* speed, wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    static void changeKinetic(int mode, wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);

    // HYPOTHESIS: the numbered launch routines selected by changeKinetic modes 0x20..0x30 (names follow the map).
    void changeKineticSub(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub1(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub2(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub3(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub4(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub5(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub6(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub7(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub8(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub9(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub10(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub11(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub12(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub13(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
    void changeKineticSub14(wnDededeFollowerKineticPools* pools, soModuleAccesser* moduleAccesser);
};
