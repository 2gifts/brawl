#pragma force_active off
#include <types.h>

class stLoader {
public:
    bool isLoad();
};

// MATCH-ONLY: forwards to the base loader.
extern "C" bool fn_27_23EB6C(stLoader* self) {
    return self->isLoad();
}
