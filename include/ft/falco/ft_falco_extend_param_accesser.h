#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftFalcoExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
};

struct ftFalcoExtendParamClass2 {
    int unk0;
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
    int unk2C;
};

struct ftFalcoExtendParamClass3 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
    int unk1C;
    int unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    int unk3C;
};

struct ftFalcoExtendParamClass4 {
    int unk0;
};

struct ftFalcoExtendParamClass5 {
    float unk0;
    int unk4;
};

// Falco's part of ftData: what the extendParam[] slots of its data point to.
struct ftFalcoExtendParams {
    const ftFalcoExtendParamClass1* group1;
    const ftFalcoExtendParamClass2* group2;
    const ftFalcoExtendParamClass3* group3;
    const ftFalcoExtendParamClass4* group4;
    const ftFalcoExtendParamClass5* group5;
};

class ftFalcoExtendParamAccesser : public ftExtendParamAccesserEx<3999, 27, 23999, 11> {
public:
    ftFalcoExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Falco) { }
    virtual ~ftFalcoExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftFalcoExtendParams& params = *reinterpret_cast<const ftFalcoExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group1->unk10;
            m_floats[i][5] = &params.group1->unk14;
            m_floats[i][6] = &params.group2->unk4;
            m_floats[i][7] = &params.group2->unk8;
            m_floats[i][8] = &params.group2->unkC;
            m_floats[i][9] = &params.group2->unk10;
            m_floats[i][10] = &params.group2->unk14;
            m_floats[i][11] = &params.group2->unk18;
            m_floats[i][12] = &params.group2->unk1C;
            m_floats[i][13] = &params.group2->unk24;
            m_floats[i][14] = &params.group2->unk28;
            m_floats[i][15] = &params.group3->unk4;
            m_floats[i][16] = &params.group3->unk8;
            m_floats[i][17] = &params.group3->unkC;
            m_floats[i][18] = &params.group3->unk10;
            m_floats[i][19] = &params.group3->unk14;
            m_floats[i][20] = &params.group3->unk24;
            m_floats[i][21] = &params.group3->unk28;
            m_floats[i][22] = &params.group3->unk2C;
            m_floats[i][23] = &params.group3->unk30;
            m_floats[i][24] = &params.group3->unk34;
            m_floats[i][25] = &params.group3->unk38;
            m_floats[i][26] = &params.group5->unk0;
            m_ints[i][0] = &params.group1->unk18;
            m_ints[i][1] = &params.group2->unk0;
            m_ints[i][2] = &params.group2->unk20;
            m_ints[i][3] = &params.group2->unk2C;
            m_ints[i][4] = &params.group3->unk0;
            m_ints[i][5] = &params.group3->unk18;
            m_ints[i][6] = &params.group3->unk1C;
            m_ints[i][7] = &params.group3->unk20;
            m_ints[i][8] = &params.group3->unk3C;
            m_ints[i][9] = &params.group4->unk0;
            m_ints[i][10] = &params.group5->unk4;
        }
    }
};

extern ftFalcoExtendParamAccesser g_ftFalcoExtendParamAccesser;
