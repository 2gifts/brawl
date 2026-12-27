#pragma once

#include <st/operator/st_operator.h>
#include <types.h>

class stLoaderPlayer;

class stOperatorFighterChange : public stOperator {
public:
    stLoaderPlayer* m_loaderPlayers[7]; // 0x48
    stOperatorFighterChange();
    virtual ~stOperatorFighterChange();
    virtual void processBegin();
};
