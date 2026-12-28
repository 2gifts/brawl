#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftSamusExtendParamClass1 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftSamusExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
};

struct ftSamusExtendParamClass3 {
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
    int unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
};

struct ftSamusExtendParamClass4 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftSamusExtendParamClass5 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
};

struct ftSamusExtendParamClass6 {
    int unk0;
    int unk4;
};

struct ftSamusExtendParamClass7 {
    float unk0;
};

// Samus's part of ftData: what the extendParam[] slots of its data point to.
struct ftSamusExtendParams {
    const ftSamusExtendParamClass1* group1;
    const ftSamusExtendParamClass2* group2;
    const ftSamusExtendParamClass3* group3;
    const ftSamusExtendParamClass4* group4;
    const ftSamusExtendParamClass5* group5;
    const ftSamusExtendParamClass6* group6;
    const ftSamusExtendParamClass7* group7;
};

class ftSamusExtendParamAccesser : public ftExtendParamAccesserEx<3999, 38, 23999, 6> {
public:
    ftSamusExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Samus) { }
    virtual ~ftSamusExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftSamusExtendParams& params = *reinterpret_cast<const ftSamusExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk4;
            m_floats[i][1] = &params.group1->unk8;
            m_floats[i][2] = &params.group1->unkC;
            m_floats[i][3] = &params.group2->unk0;
            m_floats[i][4] = &params.group2->unk4;
            m_floats[i][5] = &params.group2->unk8;
            m_floats[i][6] = &params.group2->unkC;
            m_floats[i][7] = &params.group2->unk10;
            m_floats[i][8] = &params.group2->unk14;
            m_floats[i][9] = &params.group2->unk18;
            m_floats[i][10] = &params.group3->unk0;
            m_floats[i][11] = &params.group3->unk4;
            m_floats[i][12] = &params.group3->unk8;
            m_floats[i][13] = &params.group3->unkC;
            m_floats[i][14] = &params.group3->unk10;
            m_floats[i][15] = &params.group3->unk14;
            m_floats[i][16] = &params.group3->unk18;
            m_floats[i][17] = &params.group3->unk1C;
            m_floats[i][18] = &params.group3->unk20;
            m_floats[i][19] = &params.group3->unk24;
            m_floats[i][20] = &params.group3->unk28;
            m_floats[i][21] = &params.group3->unk2C;
            m_floats[i][22] = &params.group3->unk34;
            m_floats[i][23] = &params.group3->unk38;
            m_floats[i][24] = &params.group3->unk3C;
            m_floats[i][25] = &params.group3->unk40;
            m_floats[i][26] = &params.group3->unk44;
            m_floats[i][27] = &params.group3->unk48;
            m_floats[i][28] = &params.group4->unk4;
            m_floats[i][29] = &params.group4->unk8;
            m_floats[i][30] = &params.group4->unkC;
            m_floats[i][31] = &params.group5->unk0;
            m_floats[i][32] = &params.group5->unk4;
            m_floats[i][33] = &params.group5->unk8;
            m_floats[i][34] = &params.group5->unkC;
            m_floats[i][35] = &params.group5->unk10;
            m_floats[i][36] = &params.group5->unk14;
            m_floats[i][37] = &params.group7->unk0;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group3->unk30;
            m_ints[i][2] = &params.group4->unk0;
            m_ints[i][3] = &params.group5->unk18;
            m_ints[i][4] = &params.group6->unk0;
            m_ints[i][5] = &params.group6->unk4;
        }
    }
};

extern ftSamusExtendParamAccesser g_ftSamusExtendParamAccesser;
