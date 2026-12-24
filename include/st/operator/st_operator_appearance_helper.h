#pragma once

#include <st/operator/st_operator.h>
#include <types.h>

class stLoaderPlayer;

class stOperatorAppearanceHelper : public stOperator {
public:
    s32 unk48; // HYPOTHESIS: set to 1 by startOperator

#ifdef SC_MELEE_FULL
    stLoaderPlayer* m_loaderPlayer; // 0x4C: the player that can join later
    bool unk50;

    stOperatorAppearanceHelper() : stOperator("stOperatorAppearanceHelper"), unk48(0), m_loaderPlayer(NULL), unk50(true) { }
#endif
    void startOperator();
    void endOperator();
    virtual void processBegin();
    virtual ~stOperatorAppearanceHelper();
};
