#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// The extend parameter groups of Giga Bowser: Bowser's four float groups one slot later (group 0 holds the transformation
// timer ints). Same form as the other fighters' accessers (see ft/koopa/ft_koopa_extend_param_accesser.h).
// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftGKoopaExtendParamClass0 {
    int unk0;
    int unk4;
    int unk8;
};

struct ftGKoopaExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    int unk3C;
    int unk40;
    float unk44;
    float unk48;
    float unk4C;
};

struct ftGKoopaExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
};

struct ftGKoopaExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct ftGKoopaExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
};

// GKoopa's part of ftData: what the extendParam[] slots of its data point to.
struct ftGKoopaExtendParams {
    const ftGKoopaExtendParamClass0* group0;
    const ftGKoopaExtendParamClass1* group1;
    const ftGKoopaExtendParamClass2* group2;
    const ftGKoopaExtendParamClass3* group3;
    const ftGKoopaExtendParamClass4* group4;
};

class ftGKoopaExtendParamAccesser : public ftExtendParamAccesserEx<3999, 46, 23999, 10> {
public:
    ftGKoopaExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_GKoopa) { }
    virtual ~ftGKoopaExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftGKoopaExtendParams& params = *reinterpret_cast<const ftGKoopaExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group1->unk10;
            m_floats[i][5] = &params.group1->unk14;
            m_floats[i][6] = &params.group1->unk1C;
            m_floats[i][7] = &params.group1->unk20;
            m_floats[i][8] = &params.group1->unk24;
            m_floats[i][9] = &params.group1->unk28;
            m_floats[i][10] = &params.group1->unk2C;
            m_floats[i][11] = &params.group1->unk30;
            m_floats[i][12] = &params.group1->unk34;
            m_floats[i][13] = &params.group1->unk38;
            m_floats[i][14] = &params.group1->unk44;
            m_floats[i][15] = &params.group1->unk48;
            m_floats[i][16] = &params.group1->unk4C;
            m_floats[i][17] = &params.group2->unk0;
            m_floats[i][18] = &params.group2->unk4;
            m_floats[i][19] = &params.group2->unk8;
            m_floats[i][20] = &params.group2->unkC;
            m_floats[i][21] = &params.group2->unk10;
            m_floats[i][22] = &params.group2->unk14;
            m_floats[i][23] = &params.group2->unk18;
            m_floats[i][24] = &params.group2->unk1C;
            m_floats[i][25] = &params.group3->unk0;
            m_floats[i][26] = &params.group3->unk4;
            m_floats[i][27] = &params.group3->unk8;
            m_floats[i][28] = &params.group3->unkC;
            m_floats[i][29] = &params.group3->unk10;
            m_floats[i][30] = &params.group3->unk14;
            m_floats[i][31] = &params.group3->unk18;
            m_floats[i][32] = &params.group3->unk1C;
            m_floats[i][33] = &params.group4->unk0;
            m_floats[i][34] = &params.group4->unk4;
            m_floats[i][35] = &params.group4->unk8;
            m_floats[i][36] = &params.group4->unkC;
            m_floats[i][37] = &params.group4->unk10;
            m_floats[i][38] = &params.group4->unk14;
            m_floats[i][39] = &params.group4->unk18;
            m_floats[i][40] = &params.group4->unk1C;
            m_floats[i][41] = &params.group4->unk20;
            m_floats[i][42] = &params.group4->unk24;
            m_floats[i][43] = &params.group4->unk28;
            m_floats[i][44] = &params.group4->unk2C;
            m_floats[i][45] = &params.group4->unk30;
            m_ints[i][0] = &params.group0->unk0;
            m_ints[i][1] = &params.group0->unk4;
            m_ints[i][2] = &params.group0->unk8;
            m_ints[i][3] = &params.group1->unk18;
            m_ints[i][4] = &params.group1->unk3C;
            m_ints[i][5] = &params.group1->unk40;
            m_ints[i][6] = &params.group2->unk20;
            m_ints[i][7] = &params.group2->unk24;
            m_ints[i][8] = &params.group2->unk28;
            m_ints[i][9] = &params.group2->unk2C;
        }
    }
};
