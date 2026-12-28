#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftPitExtendParamClass1 {
    float unk0;
    int unk4;
    float unk8;
    float unkC;
};

struct ftPitExtendParamClass2 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
};

struct ftPitExtendParamClass3 {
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
    int unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
};

struct ftPitExtendParamClass4 {
    float unk0;
    int unk4;
    int unk8;
    float unkC;
    float unk10;
    int unk14;
    float unk18;
    float unk1C;
    float unk20;
};

// Pit's part of ftData: what the extendParam[] slots of its data point to.
struct ftPitExtendParams {
    const ftPitExtendParamClass1* group1;
    const ftPitExtendParamClass2* group2;
    const ftPitExtendParamClass3* group3;
    const ftPitExtendParamClass4* group4;
};

class ftPitExtendParamAccesser : public ftExtendParamAccesserEx<3999, 30, 23999, 7> {
public:
    ftPitExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Pit) { }
    virtual ~ftPitExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftPitExtendParams& params = *reinterpret_cast<const ftPitExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk8;
            m_floats[i][2] = &params.group1->unkC;
            m_floats[i][3] = &params.group2->unk4;
            m_floats[i][4] = &params.group2->unk8;
            m_floats[i][5] = &params.group2->unkC;
            m_floats[i][6] = &params.group2->unk10;
            m_floats[i][7] = &params.group2->unk14;
            m_floats[i][8] = &params.group2->unk18;
            m_floats[i][9] = &params.group3->unk0;
            m_floats[i][10] = &params.group3->unk4;
            m_floats[i][11] = &params.group3->unkC;
            m_floats[i][12] = &params.group3->unk10;
            m_floats[i][13] = &params.group3->unk14;
            m_floats[i][14] = &params.group3->unk18;
            m_floats[i][15] = &params.group3->unk1C;
            m_floats[i][16] = &params.group3->unk20;
            m_floats[i][17] = &params.group3->unk24;
            m_floats[i][18] = &params.group3->unk28;
            m_floats[i][19] = &params.group3->unk2C;
            m_floats[i][20] = &params.group3->unk34;
            m_floats[i][21] = &params.group3->unk38;
            m_floats[i][22] = &params.group3->unk3C;
            m_floats[i][23] = &params.group3->unk40;
            m_floats[i][24] = &params.group4->unk0;
            m_floats[i][25] = &params.group4->unkC;
            m_floats[i][26] = &params.group4->unk10;
            m_floats[i][27] = &params.group4->unk18;
            m_floats[i][28] = &params.group4->unk1C;
            m_floats[i][29] = &params.group4->unk20;
            m_ints[i][0] = &params.group1->unk4;
            m_ints[i][1] = &params.group2->unk0;
            m_ints[i][2] = &params.group3->unk8;
            m_ints[i][3] = &params.group3->unk30;
            m_ints[i][4] = &params.group4->unk4;
            m_ints[i][5] = &params.group4->unk8;
            m_ints[i][6] = &params.group4->unk14;
        }
    }
};

extern ftPitExtendParamAccesser g_ftPitExtendParamAccesser;
