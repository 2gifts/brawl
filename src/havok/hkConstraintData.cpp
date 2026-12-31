#include <havok/hkConstraintData.h>
#include <havok/hkString.h>
#include <havok/hkConstraintAtom.h>
#include <havok/hkSimpleContactConstraintAtom.h>

void hkConstraintData::addInstance(hkConstraintInstance* constraint, hkConstraintRuntime* runtime, int sizeOfRuntime) const {
    if (runtime) {
        hkString::memSet(runtime, 0, sizeOfRuntime);
    }
}

hkSolverResults* hkConstraintData::getSolverResults(hkConstraintRuntime* runtime) const {
    return (hkSolverResults*)runtime;
}

void hkConstraintData::getConstraintInfoUtil(const hkConstraintAtom* atoms, int sizeOfAllAtoms, ConstraintInfo& infoOut) {
    infoOut.m_atoms = atoms;
    infoOut.m_sizeOfAllAtoms = sizeOfAllAtoms;
    infoOut.m_maxSizeOfJacobians = 0;
    infoOut.m_sizeOfJacobians = 0;
    infoOut.m_numSolverResults = 0;
    infoOut.m_sizeOfSchemas = 0x18;

    if (atoms->isContact()) {
        int n = ((const hkSimpleContactConstraintAtom*)atoms)->m_numContactPoints;
        infoOut.m_numSolverResults = n + 2;
        infoOut.m_maxSizeOfJacobians = n * 0x30 + 0x80;
        infoOut.m_sizeOfJacobians = n * 0x30 + 0x60;
        infoOut.m_sizeOfSchemas = n * 4 + 0x30;
        if (n >= 2) {
            infoOut.m_sizeOfJacobians += 0x20;
            infoOut.m_sizeOfSchemas += 4;
            infoOut.m_numSolverResults += 1;
        }
        return;
    }

    const hkConstraintAtom* atomsEnd = (const hkConstraintAtom*)((const u8*)atoms + sizeOfAllAtoms);
    const u8* atom = (const u8*)atoms;
    while (atom < (const u8*)atomsEnd) {
    nextAtom:
        switch (((const hkConstraintAtom*)atom)->m_type) {
        case hkConstraintAtom::TYPE_INVALID:
            atom = (const u8*)(((u32)atom + 15) & ~15);
            goto nextAtom;
        case hkConstraintAtom::TYPE_BALL_SOCKET:
            atom += 2;
            infoOut.m_sizeOfSchemas += 0xc;
            infoOut.m_sizeOfJacobians += 0x90;
            infoOut.m_numSolverResults += 3;
            break;
        case hkConstraintAtom::TYPE_STIFF_SPRING:
            atom += 8;
            infoOut.m_sizeOfSchemas += 4;
            infoOut.m_sizeOfJacobians += 0x30;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_LIN:
            atom += 4;
            infoOut.m_sizeOfSchemas += 4;
            infoOut.m_sizeOfJacobians += 0x30;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_LIN_SOFT:
            atom += 0xc;
            infoOut.m_sizeOfSchemas += 0xc;
            infoOut.m_sizeOfJacobians += 0x30;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_LIN_LIMIT:
            atom += 0xc;
            infoOut.m_sizeOfSchemas += 0xc;
            infoOut.m_sizeOfJacobians += 0x30;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_LIN_FRICTION:
            atom += 8;
            infoOut.m_sizeOfSchemas += 0xc;
            infoOut.m_sizeOfJacobians += 0x30;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_LIN_MOTOR:
            atom += 0x10;
            infoOut.m_sizeOfSchemas += 0x1c;
            infoOut.m_sizeOfJacobians += 0x30;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_2D_ANG:
            atom += 4;
            infoOut.m_sizeOfSchemas += 8;
            infoOut.m_sizeOfJacobians += 0x40;
            infoOut.m_numSolverResults += 2;
            break;
        case hkConstraintAtom::TYPE_ANG: {
            int numAxes = atom[3];
            atom += 4;
            infoOut.m_sizeOfSchemas += numAxes * 4;
            infoOut.m_sizeOfJacobians += numAxes * 0x20;
            infoOut.m_numSolverResults += numAxes;
            break;
        }
        case hkConstraintAtom::TYPE_ANG_LIMIT:
            atom += 0x10;
            infoOut.m_sizeOfSchemas += 0x10;
            infoOut.m_sizeOfJacobians += 0x20;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_CONE_LIMIT:
            atom += 0x14;
            infoOut.m_sizeOfSchemas += 0x10;
            infoOut.m_sizeOfJacobians += 0x20;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_TWIST_LIMIT:
            atom += 0x14;
            infoOut.m_sizeOfSchemas += 0x10;
            infoOut.m_sizeOfJacobians += 0x20;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_ANG_FRICTION: {
            int numAxes = atom[4];
            atom += 0xc;
            infoOut.m_sizeOfSchemas += numAxes * 0xc;
            infoOut.m_sizeOfJacobians += numAxes * 0x20;
            infoOut.m_numSolverResults += numAxes;
            break;
        }
        case hkConstraintAtom::TYPE_ANG_MOTOR:
            atom += 0x14;
            infoOut.m_sizeOfSchemas += 0x1c;
            infoOut.m_sizeOfJacobians += 0x20;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_RAGDOLL_MOTOR:
            atom += 0x50;
            infoOut.m_sizeOfSchemas += 0x54;
            infoOut.m_sizeOfJacobians += 0x60;
            infoOut.m_numSolverResults += 3;
            break;
        case hkConstraintAtom::TYPE_PULLEY:
            atom += 0x40;
            infoOut.m_sizeOfSchemas += 0xc;
            infoOut.m_sizeOfJacobians += 0x40;
            infoOut.m_numSolverResults += 1;
            break;
        case hkConstraintAtom::TYPE_SET_LOCAL_TRANSFORMS:
            atom += 0x90;
            break;
        case hkConstraintAtom::TYPE_SET_LOCAL_ROTATIONS:
            atom += 0x70;
            break;
        case hkConstraintAtom::TYPE_SET_LOCAL_TRANSLATIONS:
            atom += 0x30;
            break;
        case hkConstraintAtom::TYPE_BRIDGE:
        case hkConstraintAtom::TYPE_MODIFIER_SOFT_CONTACT:
        case hkConstraintAtom::TYPE_MODIFIER_MASS_CHANGER:
        case hkConstraintAtom::TYPE_MODIFIER_VISCOUS_SURFACE:
        case hkConstraintAtom::TYPE_MODIFIER_MOVING_SURFACE:
            atom = (const u8*)atomsEnd;
            break;
        case hkConstraintAtom::TYPE_OVERWRITE_PIVOT:
        case hkConstraintAtom::TYPE_CONTACT:
            break;
        }
    }
}
