#pragma once

#include <ft/ft_general_term_decide_module_impl.h>

class ftPokeTrainerGeneralTermDecideModuleImpl : public ftGeneralTermDisideModuleImpl {
public:
    virtual bool checkEstablishSub(int termId, soGeneralTerm* term, soModuleAccesser* moduleAccesser,
                                   u32* returnWord, soGeneralTermCache* cache);
    // The recovery check: the map names it as a second checkEstablishSub. HYPOTHESIS: the first parameter is a flag
    // pointer (the caller hands the address of a false local; the body never reads it).
    bool checkEstablishSub(bool* flag, soGeneralTerm* term, soModuleAccesser* moduleAccesser,
                                  u32* returnWord, soGeneralTermCache* cache);
};
