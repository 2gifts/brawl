#pragma once

#include <StaticAssert.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <ft/ft_common_data_accesser.h>
#include <types.h>

// TODO: identify the special moves these ExtendParam classes are for

struct ftMarioExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftMarioExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
};

struct ftMarioExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftMarioExtendParamClass4 {
    int unk0;
    float unk4;
    int unk8;
    float unkC;
    int unk10;
};

// Mario's part of ftData: what the extendParam[] slots of his data point to.
struct ftMarioExtendParams {
    const ftMarioExtendParamClass1* group1;
    const ftMarioExtendParamClass2* group2;
    const ftMarioExtendParamClass3* group3;
    const ftMarioExtendParamClass4* group4;
};

// ftMario and ftMarioD (Dr. Mario) have the same parameter layout; they are separate classes with the same code.
// The setup argument is the fighter's ftData.
// TODO: UBFIX endianness
#define FT_MARIO_EXTEND_PARAM_ACCESSER(Name, Kind) \
class Name : public ftExtendParamAccesserEx<3999, 15, 23999, 3> { \
public: \
    Name() : ftExtendParamAccesserEx(Kind) { } \
    virtual ~Name() { } \
    virtual void setup(const u8* extData) { \
        ftExtendParamAccesserEx::setup(extData); \
        const ftMarioExtendParams& params = *reinterpret_cast<const ftMarioExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam); \
        for (s32 i = 0; i < NumVariations; i++) { \
            m_floats[i][0] = &params.group1->unk0; \
            m_floats[i][1] = &params.group1->unk4; \
            m_floats[i][2] = &params.group1->unk8; \
            m_floats[i][3] = &params.group1->unkC; \
            m_floats[i][4] = &params.group1->unk10; \
            m_floats[i][5] = &params.group2->unk0; \
            m_floats[i][6] = &params.group2->unk4; \
            m_floats[i][7] = &params.group2->unk8; \
            m_floats[i][8] = &params.group3->unk0; \
            m_floats[i][9] = &params.group3->unk4; \
            m_floats[i][10] = &params.group3->unk8; \
            m_floats[i][11] = &params.group3->unkC; \
            m_floats[i][12] = &params.group3->unk10; \
            m_floats[i][13] = &params.group4->unk4; \
            m_floats[i][14] = &params.group4->unkC; \
            m_ints[i][0] = &params.group4->unk0; \
            m_ints[i][1] = &params.group4->unk8; \
            m_ints[i][2] = &params.group4->unk10; \
        } \
    } \
}

FT_MARIO_EXTEND_PARAM_ACCESSER(ftMarioExtendParamAccesser, Fighter_Mario);
FT_MARIO_EXTEND_PARAM_ACCESSER(ftMarioDExtendParamAccesser, Fighter_MarioD);

extern ftMarioExtendParamAccesser g_ftMarioExtendParamAccesser;
extern ftMarioDExtendParamAccesser g_ftMarioDExtendParamAccesser;
