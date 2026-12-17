#pragma once

#include <st/operator/st_operator_appearance_fighter.h>
#include <types.h>

class stOperatorAppearanceFighterKumite : public stOperatorAppearanceFighter {
public:
    int unk1B8; // HYPOTHESIS: countdown (set to 2 by startAppearance)

    stOperatorAppearanceFighterKumite(u8 arg);
    virtual ~stOperatorAppearanceFighterKumite();
    virtual void startAppearance();
    virtual void processBegin();
    virtual bool isEnd();
};
