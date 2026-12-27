#include <so/kinetic/so_kinetic_module_impl.h>
#include <types.h>

void soKineticModule::enableEnergy(int index) {
    if (isContain(index) == true) {
        getEnergy(index)->enable();
    }
}

void soKineticModule::unableEnergy(int index) {
    if (isContain(index) == true) {
        getEnergy(index)->disable();
    }
}
