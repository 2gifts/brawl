#define SO_SWITCH_DECIDE_MODULE_INLINE_DTOR
#define SO_SWITCH_DECIDE_MODULE_IMPL_UNIT
#include <em/em_switch_decide_module_impl.h>
#include <mt/mt_prng.h>
#include <so/so_value_accesser.h>
#include <types.h>

// The common switch kinds: 10000 takes the value of a work variable (the first argument is its index, given as an int or
// as a value index), 10001 a random branch below the first argument.
int soSwitchDecideModuleImpl::decideSwitch(int kind, const soArrayContractibleTable<const acCmdArgConv>* args,
                                           soModuleAccesser* acc) {
    switch (kind) {
    case 10000: {
        soArrayContractibleTable<const acCmdArgConv> list = *args;
        u32 index = 0;
        const acCmdArg& arg = acGetCmdArg(list, 0);
        if (arg.getArgType() == 0) {
            index = arg.getIntData();
        } else if (arg.getArgType() == 5) {
            index = arg.getValueIndexData();
        }
        return soValueAccesser::getValueInt(acc, index, 0);
    }
    case 10001:
        if (acGetCmdArg(*args, 0).getArgType() == 0) {
            return randi(acGetCmdArg(*args, 0).getIntData());
        }
        return 0;
    }
    return 0;
}

soSwitchDecideModuleImpl::~soSwitchDecideModuleImpl() { }

// HYPOTHESIS: the null switch decide module the article builders hand out (wn_module_accesser_builder.h); unnamed in the
// map, so it keeps its address label.
soSwitchDecideModuleImpl lbl_27_bss_188;
