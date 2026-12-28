#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftGameWatchExtendParamClass1 {
    float unk0;
    int unk4;
};

struct ftGameWatchExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftGameWatchExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftGameWatchExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct ftGameWatchExtendParamClass5 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftGameWatchExtendParamClass6 {
    float unk0;
};

// GameWatch's part of ftData: what the extendParam[] slots of its data point to.
struct ftGameWatchExtendParams {
    const ftGameWatchExtendParamClass1* group1;
    const ftGameWatchExtendParamClass2* group2;
    const ftGameWatchExtendParamClass3* group3;
    const ftGameWatchExtendParamClass4* group4;
    const ftGameWatchExtendParamClass5* group5;
    const ftGameWatchExtendParamClass6* group6;
};

class ftGameWatchExtendParamAccesser : public ftExtendParamAccesserEx<3999, 24, 23999, 1> {
public:
    ftGameWatchExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_GameWatch) { }
    virtual ~ftGameWatchExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftGameWatchExtendParams& params = *reinterpret_cast<const ftGameWatchExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group2->unk0;
            m_floats[i][2] = &params.group2->unk4;
            m_floats[i][3] = &params.group2->unk8;
            m_floats[i][4] = &params.group2->unkC;
            m_floats[i][5] = &params.group2->unk10;
            m_floats[i][6] = &params.group3->unk0;
            m_floats[i][7] = &params.group3->unk4;
            m_floats[i][8] = &params.group3->unk8;
            m_floats[i][9] = &params.group3->unkC;
            m_floats[i][10] = &params.group4->unk0;
            m_floats[i][11] = &params.group4->unk4;
            m_floats[i][12] = &params.group4->unk8;
            m_floats[i][13] = &params.group4->unkC;
            m_floats[i][14] = &params.group4->unk10;
            m_floats[i][15] = &params.group4->unk14;
            m_floats[i][16] = &params.group4->unk18;
            m_floats[i][17] = &params.group4->unk1C;
            m_floats[i][18] = &params.group5->unk0;
            m_floats[i][19] = &params.group5->unk4;
            m_floats[i][20] = &params.group5->unk8;
            m_floats[i][21] = &params.group5->unkC;
            m_floats[i][22] = &params.group5->unk10;
            m_floats[i][23] = &params.group6->unk0;
            m_ints[i][0] = &params.group1->unk4;
        }
    }
};

extern ftGameWatchExtendParamAccesser g_ftGameWatchExtendParamAccesser;
