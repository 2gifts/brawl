#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftPikminExtendParamClass1 {
    float unk0;
    float unk4;
};

struct ftPikminExtendParamClass2 {
    int unk0;
    float unk4;
    float unk8;
};

struct ftPikminExtendParamClass3 {
    float unk0;
    float unk4;
};

struct ftPikminExtendParamClass4 {
    float unk0;
    float unk4;
};

struct ftPikminExtendParamClass5 {
    float unk0;
    float unk4;
};

struct ftPikminExtendParamClass6 {
    float unk0;
    float unk4;
};

struct ftPikminExtendParamClass7 {
    float unk0;
};

struct ftPikminExtendParamClass8 {
    float unk0;
};

// Pikmin's part of ftData: what the extendParam[] slots of its data point to.
struct ftPikminExtendParams {
    const void* unk0[2]; // not read here
    const ftPikminExtendParamClass1* group1;
    const ftPikminExtendParamClass2* group2;
    const ftPikminExtendParamClass3* group3;
    const ftPikminExtendParamClass4* group4;
    const ftPikminExtendParamClass5* group5;
    const ftPikminExtendParamClass6* group6;
    const ftPikminExtendParamClass7* group7;
    const ftPikminExtendParamClass8* group8;
};

class ftPikminExtendParamAccesser : public ftExtendParamAccesserEx<3999, 14, 23999, 1> {
public:
    ftPikminExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Pikmin) { }
    virtual ~ftPikminExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
#ifdef FT_PIKMIN_LINK_FORM
        ftExtendParamAccesserEx::setup(extData); // BYTES, link order: the empty base setup follows this one
#endif
        const ftPikminExtendParams& params = *reinterpret_cast<const ftPikminExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group2->unk4;
            m_floats[i][3] = &params.group2->unk8;
            m_floats[i][4] = &params.group3->unk0;
            m_floats[i][5] = &params.group3->unk4;
            m_floats[i][6] = &params.group4->unk0;
            m_floats[i][7] = &params.group4->unk4;
            m_floats[i][8] = &params.group5->unk0;
            m_floats[i][9] = &params.group5->unk4;
            m_floats[i][10] = &params.group6->unk0;
            m_floats[i][11] = &params.group6->unk4;
            m_floats[i][12] = &params.group7->unk0;
            m_floats[i][13] = &params.group8->unk0;
            m_ints[i][0] = &params.group2->unk0;
        }
    }
};

extern ftPikminExtendParamAccesser g_ftPikminExtendParamAccesser;
