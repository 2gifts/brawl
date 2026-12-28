#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftSnakeExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
};

struct ftSnakeExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    int unk24;
    float unk28;
    float unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
};

struct ftSnakeExtendParamClass3 {
    int unk0;
};

struct ftSnakeExtendParamClass4 {
    float unk0;
};

// Snake's part of ftData: what the extendParam[] slots of its data point to.
struct ftSnakeExtendParams {
    const ftSnakeExtendParamClass1* group1;
    const ftSnakeExtendParamClass2* group2;
    const ftSnakeExtendParamClass3* group3;
    const ftSnakeExtendParamClass4* group4;
};

class ftSnakeExtendParamAccesser : public ftExtendParamAccesserEx<3999, 25, 23999, 6> {
public:
    ftSnakeExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Snake) { }
    virtual ~ftSnakeExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftSnakeExtendParams& params = *reinterpret_cast<const ftSnakeExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group1->unk10;
            m_floats[i][5] = &params.group1->unk14;
            m_floats[i][6] = &params.group1->unk18;
            m_floats[i][7] = &params.group1->unk1C;
            m_floats[i][8] = &params.group1->unk20;
            m_floats[i][9] = &params.group2->unk0;
            m_floats[i][10] = &params.group2->unk4;
            m_floats[i][11] = &params.group2->unk8;
            m_floats[i][12] = &params.group2->unkC;
            m_floats[i][13] = &params.group2->unk10;
            m_floats[i][14] = &params.group2->unk14;
            m_floats[i][15] = &params.group2->unk18;
            m_floats[i][16] = &params.group2->unk1C;
            m_floats[i][17] = &params.group2->unk20;
            m_floats[i][18] = &params.group2->unk28;
            m_floats[i][19] = &params.group2->unk2C;
            m_floats[i][20] = &params.group2->unk40;
            m_floats[i][21] = &params.group2->unk44;
            m_floats[i][22] = &params.group2->unk48;
            m_floats[i][23] = &params.group2->unk4C;
            m_floats[i][24] = &params.group4->unk0;
            m_ints[i][0] = &params.group2->unk24;
            m_ints[i][1] = &params.group2->unk30;
            m_ints[i][2] = &params.group2->unk34;
            m_ints[i][3] = &params.group2->unk38;
            m_ints[i][4] = &params.group2->unk3C;
            m_ints[i][5] = &params.group3->unk0;
        }
    }
};


extern ftSnakeExtendParamAccesser g_ftSnakeExtendParamAccesser;
