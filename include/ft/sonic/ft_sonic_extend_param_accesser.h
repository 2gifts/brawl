#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftSonicExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    int unkC;
    int unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    int unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    int unk48;
    float unk4C;
    float unk50;
    int unk54;
    float unk58;
    int unk5C;
};

struct ftSonicExtendParamClass2 {
    int unk0;
    int unk4;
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
    int unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
    int unk6C;
    float unk70;
    float unk74;
    float unk78;
    float unk7C;
};

struct ftSonicExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct ftSonicExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    int unk20;
    float unk24;
    float unk28;
};

struct ftSonicExtendParamClass5 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftSonicExtendParamClass6 {
    float unk0;
};

// Sonic's part of ftData: what the extendParam[] slots of its data point to.
struct ftSonicExtendParams {
    const ftSonicExtendParamClass1* group1;
    const ftSonicExtendParamClass2* group2;
    const ftSonicExtendParamClass3* group3;
    const ftSonicExtendParamClass4* group4;
    const ftSonicExtendParamClass5* group5;
    const ftSonicExtendParamClass6* group6;
};

class ftSonicExtendParamAccesser : public ftExtendParamAccesserEx<3999, 69, 23999, 11> {
public:
    ftSonicExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Sonic) { }
    virtual ~ftSonicExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx<3999, 69, 23999, 11>::setup(extData);
        const ftSonicExtendParams& params = *reinterpret_cast<const ftSonicExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unk14;
            m_floats[i][4] = &params.group1->unk18;
            m_floats[i][5] = &params.group1->unk1C;
            m_floats[i][6] = &params.group1->unk20;
            m_floats[i][7] = &params.group1->unk24;
            m_floats[i][8] = &params.group1->unk28;
            m_floats[i][9] = &params.group1->unk30;
            m_floats[i][10] = &params.group1->unk34;
            m_floats[i][11] = &params.group1->unk38;
            m_floats[i][12] = &params.group1->unk3C;
            m_floats[i][13] = &params.group1->unk40;
            m_floats[i][14] = &params.group1->unk44;
            m_floats[i][15] = &params.group1->unk4C;
            m_floats[i][16] = &params.group1->unk50;
            m_floats[i][17] = &params.group1->unk58;
            m_floats[i][18] = &params.group2->unk8;
            m_floats[i][19] = &params.group2->unkC;
            m_floats[i][20] = &params.group2->unk10;
            m_floats[i][21] = &params.group2->unk14;
            m_floats[i][22] = &params.group2->unk18;
            m_floats[i][23] = &params.group2->unk1C;
            m_floats[i][24] = &params.group2->unk20;
            m_floats[i][25] = &params.group2->unk24;
            m_floats[i][26] = &params.group2->unk28;
            m_floats[i][27] = &params.group2->unk2C;
            m_floats[i][28] = &params.group2->unk34;
            m_floats[i][29] = &params.group2->unk38;
            m_floats[i][30] = &params.group2->unk3C;
            m_floats[i][31] = &params.group2->unk40;
            m_floats[i][32] = &params.group2->unk44;
            m_floats[i][33] = &params.group2->unk48;
            m_floats[i][34] = &params.group2->unk4C;
            m_floats[i][35] = &params.group2->unk50;
            m_floats[i][36] = &params.group2->unk54;
            m_floats[i][37] = &params.group2->unk58;
            m_floats[i][38] = &params.group2->unk5C;
            m_floats[i][39] = &params.group2->unk60;
            m_floats[i][40] = &params.group2->unk64;
            m_floats[i][41] = &params.group2->unk68;
            m_floats[i][42] = &params.group2->unk70;
            m_floats[i][43] = &params.group2->unk74;
            m_floats[i][44] = &params.group2->unk78;
            m_floats[i][45] = &params.group2->unk7C;
            m_floats[i][46] = &params.group3->unk0;
            m_floats[i][47] = &params.group3->unk4;
            m_floats[i][48] = &params.group3->unk8;
            m_floats[i][49] = &params.group3->unkC;
            m_floats[i][50] = &params.group3->unk10;
            m_floats[i][51] = &params.group3->unk14;
            m_floats[i][52] = &params.group3->unk18;
            m_floats[i][53] = &params.group3->unk1C;
            m_floats[i][54] = &params.group4->unk0;
            m_floats[i][55] = &params.group4->unk4;
            m_floats[i][56] = &params.group4->unk8;
            m_floats[i][57] = &params.group4->unkC;
            m_floats[i][58] = &params.group4->unk10;
            m_floats[i][59] = &params.group4->unk14;
            m_floats[i][60] = &params.group4->unk18;
            m_floats[i][61] = &params.group4->unk1C;
            m_floats[i][62] = &params.group4->unk24;
            m_floats[i][63] = &params.group4->unk28;
            m_floats[i][64] = &params.group5->unk0;
            m_floats[i][65] = &params.group5->unk4;
            m_floats[i][66] = &params.group5->unk8;
            m_floats[i][67] = &params.group5->unkC;
            m_floats[i][68] = &params.group6->unk0;
            m_ints[i][0] = &params.group1->unkC;
            m_ints[i][1] = &params.group1->unk10;
            m_ints[i][2] = &params.group1->unk2C;
            m_ints[i][3] = &params.group1->unk48;
            m_ints[i][4] = &params.group1->unk54;
            m_ints[i][5] = &params.group1->unk5C;
            m_ints[i][6] = &params.group2->unk0;
            m_ints[i][7] = &params.group2->unk4;
            m_ints[i][8] = &params.group2->unk30;
            m_ints[i][9] = &params.group2->unk6C;
            m_ints[i][10] = &params.group4->unk20;
        }
    }
};


extern ftSonicExtendParamAccesser g_ftSonicExtendParamAccesser;
