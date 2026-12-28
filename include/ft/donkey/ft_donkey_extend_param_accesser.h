#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftDonkeyExtendParamClass1 {
    int unk0;
    int unk4;
    float unk8;
    float unkC;
};

struct ftDonkeyExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
};

struct ftDonkeyExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct ftDonkeyExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
};

struct ftDonkeyExtendParamClass5 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    int unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
};

// Donkey's part of ftData: what the extendParam[] slots of its data point to.
struct ftDonkeyExtendParams {
    const ftDonkeyExtendParamClass1* group1;
    const ftDonkeyExtendParamClass2* group2;
    const ftDonkeyExtendParamClass3* group3;
    const ftDonkeyExtendParamClass4* group4;
    const ftDonkeyExtendParamClass5* group5;
};

class ftDonkeyExtendParamAccesser : public ftExtendParamAccesserEx<3999, 26, 23999, 14> {
public:
    ftDonkeyExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Donkey) { }
    virtual ~ftDonkeyExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx<3999, 26, 23999, 14>::setup(extData);
        const ftDonkeyExtendParams& params = *reinterpret_cast<const ftDonkeyExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk8;
            m_floats[i][1] = &params.group1->unkC;
            m_floats[i][2] = &params.group2->unk0;
            m_floats[i][3] = &params.group2->unk4;
            m_floats[i][4] = &params.group2->unk8;
            m_floats[i][5] = &params.group3->unk0;
            m_floats[i][6] = &params.group3->unk4;
            m_floats[i][7] = &params.group3->unk8;
            m_floats[i][8] = &params.group3->unkC;
            m_floats[i][9] = &params.group3->unk10;
            m_floats[i][10] = &params.group3->unk14;
            m_floats[i][11] = &params.group3->unk18;
            m_floats[i][12] = &params.group3->unk1C;
            m_floats[i][13] = &params.group4->unk0;
            m_floats[i][14] = &params.group4->unk4;
            m_floats[i][15] = &params.group4->unk8;
            m_floats[i][16] = &params.group5->unk4;
            m_floats[i][17] = &params.group5->unk8;
            m_floats[i][18] = &params.group5->unkC;
            m_floats[i][19] = &params.group5->unk10;
            m_floats[i][20] = &params.group5->unk18;
            m_floats[i][21] = &params.group5->unk1C;
            m_floats[i][22] = &params.group5->unk20;
            m_floats[i][23] = &params.group5->unk24;
            m_floats[i][24] = &params.group5->unk28;
            m_floats[i][25] = &params.group5->unk2C;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unk4;
            m_ints[i][2] = &params.group5->unk0;
            m_ints[i][3] = &params.group5->unk14;
            m_ints[i][4] = &params.group5->unk30;
            m_ints[i][5] = &params.group5->unk34;
            m_ints[i][6] = &params.group5->unk38;
            m_ints[i][7] = &params.group5->unk3C;
            m_ints[i][8] = &params.group5->unk40;
            m_ints[i][9] = &params.group5->unk44;
            m_ints[i][10] = &params.group5->unk48;
            m_ints[i][11] = &params.group5->unk4C;
            m_ints[i][12] = &params.group5->unk50;
            m_ints[i][13] = &params.group5->unk54;
        }
    }
};

extern ftDonkeyExtendParamAccesser g_ftDonkeyExtendParamAccesser;
