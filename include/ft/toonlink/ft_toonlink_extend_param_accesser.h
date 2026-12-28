#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftToonLinkExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftToonLinkExtendParamClass2 {
    int unk0;
    float unk4;
};

struct ftToonLinkExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    int unk14;
};

struct ftToonLinkExtendParamClass4 {
    float unk0;
    float unk4;
};

struct ftToonLinkExtendParamClass5 {
    float unk0;
    float unk4;
    int unk8;
    float unkC;
    int unk10;
    float unk14;
};

struct ftToonLinkExtendParamClass6 {
    float unk0;
    int unk4;
};

struct ftToonLinkExtendParamClass7 {
    float unk0;
    float unk4;
    float unk8;
};

// ToonLink's part of ftData: what the extendParam[] slots of its data point to.
struct ftToonLinkExtendParams {
    const ftToonLinkExtendParamClass1* group1;
    const ftToonLinkExtendParamClass2* group2;
    const ftToonLinkExtendParamClass3* group3;
    const ftToonLinkExtendParamClass4* group4;
    const ftToonLinkExtendParamClass5* group5;
    const ftToonLinkExtendParamClass6* group6;
    const ftToonLinkExtendParamClass7* group7;
};

class ftToonLinkExtendParamAccesser : public ftExtendParamAccesserEx<3999, 20, 23999, 5> {
public:
    ftToonLinkExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_ToonLink) { }
    virtual ~ftToonLinkExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftToonLinkExtendParams& params = *reinterpret_cast<const ftToonLinkExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group2->unk4;
            m_floats[i][5] = &params.group3->unk0;
            m_floats[i][6] = &params.group3->unk4;
            m_floats[i][7] = &params.group3->unk8;
            m_floats[i][8] = &params.group3->unkC;
            m_floats[i][9] = &params.group3->unk10;
            m_floats[i][10] = &params.group4->unk0;
            m_floats[i][11] = &params.group4->unk4;
            m_floats[i][12] = &params.group5->unk0;
            m_floats[i][13] = &params.group5->unk4;
            m_floats[i][14] = &params.group5->unkC;
            m_floats[i][15] = &params.group5->unk14;
            m_floats[i][16] = &params.group6->unk0;
            m_floats[i][17] = &params.group7->unk0;
            m_floats[i][18] = &params.group7->unk4;
            m_floats[i][19] = &params.group7->unk8;
            m_ints[i][0] = &params.group2->unk0;
            m_ints[i][1] = &params.group3->unk14;
            m_ints[i][2] = &params.group5->unk8;
            m_ints[i][3] = &params.group5->unk10;
            m_ints[i][4] = &params.group6->unk4;
        }
    }
};

extern ftToonLinkExtendParamAccesser g_ftToonLinkExtendParamAccesser;
