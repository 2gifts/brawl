#pragma once

#include <ft/ft_general_term_decide_module_impl.h>

class ftPokeTrainerGeneralTermDecideModuleImpl : public ftGeneralTermDisideModuleImpl {
public:
    virtual bool checkEstablishSub(int termId, soGeneralTerm* term, soModuleAccesser* moduleAccesser,
                                   u32* returnWord, soGeneralTermCache* cache);
    bool checkEstablishSubRecover(int termId, soGeneralTerm* term, soModuleAccesser* moduleAccesser,
                                  u32* returnWord, soGeneralTermCache* cache);
};
