#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftDiddyExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    int unk1C;
    float unk20;
    float unk24;
};

struct ftDiddyExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
};

struct ftDiddyExtendParamClass3 {
    float unk0;
    float unk4;
    int unk8;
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
    float unk34;
};

struct ftDiddyExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    int unkC;
};

struct ftDiddyExtendParamClass5 {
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
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    int unk48;
    int unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
};

// Diddy's part of ftData: what the extendParam[] slots of its data point to.
struct ftDiddyExtendParams {
    const ftDiddyExtendParamClass1* group1;
    const ftDiddyExtendParamClass2* group2;
    const ftDiddyExtendParamClass3* group3;
    const ftDiddyExtendParamClass4* group4;
    const ftDiddyExtendParamClass5* group5;
};

class ftDiddyExtendParamAccesser : public ftExtendParamAccesserEx<3999, 53, 23999, 5> {
public:
    ftDiddyExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Diddy) { }
    virtual ~ftDiddyExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftDiddyExtendParams& params = *reinterpret_cast<const ftDiddyExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group1->unk10;
            m_floats[i][5] = &params.group1->unk14;
            m_floats[i][6] = &params.group1->unk18;
            m_floats[i][7] = &params.group1->unk20;
            m_floats[i][8] = &params.group1->unk24;
            m_floats[i][9] = &params.group2->unk0;
            m_floats[i][10] = &params.group2->unk4;
            m_floats[i][11] = &params.group2->unk8;
            m_floats[i][12] = &params.group3->unk0;
            m_floats[i][13] = &params.group3->unk4;
            m_floats[i][14] = &params.group3->unkC;
            m_floats[i][15] = &params.group3->unk10;
            m_floats[i][16] = &params.group3->unk14;
            m_floats[i][17] = &params.group3->unk18;
            m_floats[i][18] = &params.group3->unk1C;
            m_floats[i][19] = &params.group3->unk20;
            m_floats[i][20] = &params.group3->unk24;
            m_floats[i][21] = &params.group3->unk28;
            m_floats[i][22] = &params.group3->unk2C;
            m_floats[i][23] = &params.group3->unk30;
            m_floats[i][24] = &params.group3->unk34;
            m_floats[i][25] = &params.group4->unk0;
            m_floats[i][26] = &params.group4->unk4;
            m_floats[i][27] = &params.group4->unk8;
            m_floats[i][28] = &params.group5->unk0;
            m_floats[i][29] = &params.group5->unk4;
            m_floats[i][30] = &params.group5->unk8;
            m_floats[i][31] = &params.group5->unkC;
            m_floats[i][32] = &params.group5->unk10;
            m_floats[i][33] = &params.group5->unk14;
            m_floats[i][34] = &params.group5->unk18;
            m_floats[i][35] = &params.group5->unk1C;
            m_floats[i][36] = &params.group5->unk20;
            m_floats[i][37] = &params.group5->unk24;
            m_floats[i][38] = &params.group5->unk28;
            m_floats[i][39] = &params.group5->unk2C;
            m_floats[i][40] = &params.group5->unk30;
            m_floats[i][41] = &params.group5->unk34;
            m_floats[i][42] = &params.group5->unk38;
            m_floats[i][43] = &params.group5->unk3C;
            m_floats[i][44] = &params.group5->unk40;
            m_floats[i][45] = &params.group5->unk44;
            m_floats[i][46] = &params.group5->unk50;
            m_floats[i][47] = &params.group5->unk54;
            m_floats[i][48] = &params.group5->unk58;
            m_floats[i][49] = &params.group5->unk5C;
            m_floats[i][50] = &params.group5->unk60;
            m_floats[i][51] = &params.group5->unk64;
            m_floats[i][52] = &params.group5->unk68;
            m_ints[i][0] = &params.group1->unk1C;
            m_ints[i][1] = &params.group3->unk8;
            m_ints[i][2] = &params.group4->unkC;
            m_ints[i][3] = &params.group5->unk48;
            m_ints[i][4] = &params.group5->unk4C;
        }
    }
};

extern ftDiddyExtendParamAccesser g_ftDiddyExtendParamAccesser;
