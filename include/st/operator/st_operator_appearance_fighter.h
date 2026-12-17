#pragma once

#include <StaticAssert.h>
#include <mt/mt_vector.h>
#include <st/operator/st_operator.h>
#include <types.h>

class stOperatorAppearanceFighter : public stOperator {
public:
    u8 unk48;
    float unk4C;
    Vec3f unk50;
    Vec3f unk5C;
    float unk68;
    float unk6C;
    float unk70; // HYPOTHESIS: the camera distance the stage parameters give (startAppearance copies it to the camera)
    void* unk74[7];
    void* unk90;
    u8 unk94;
    u8 unk95;
    char _96[0x128 - 0x96];
    Vec3f m_startPos[4]; // 0x128: HYPOTHESIS: the stage start position of each entered fighter (startAppearance)
    Vec3f unk158;        // HYPOTHESIS: camera target of the appearance shot
    Vec3f unk164;        // HYPOTHESIS: camera position of the appearance shot
    char _170[0xC];
    Vec3f unk17C;       // HYPOTHESIS: the middle of the fighters' start positions
    float unk188;
    char _18C[4];
    u32 unk190;
    char _194[4];
    float unk198;
    float unk19C;
    char _1A0[4];
    u8 unk1A4;
    float unk1A8;
    u32 unk1AC;
    u32 unk1B0;
    u8 unk1B4;
    bool unk1B5;
    u8 unk1B6;

    stOperatorAppearanceFighter();
    // HYPOTHESIS: the player index is an int, used to select unk74.
    bool isEntryFighter(int player);
    virtual void processBegin();
    virtual ~stOperatorAppearanceFighter();
    virtual bool isEnd();
    virtual void startAppearance();
};
static_assert(sizeof(stOperatorAppearanceFighter) == 0x1B8, "Class is wrong size!");
