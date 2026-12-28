#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// The template arguments are the RTTI string of the base in the data of the unit.
// TODO: identify the special moves the ExtendParam groups are for.

struct ftPokeFushigisouExtendParamClass1 {
    int unk0;
    float unk4;
    float unk8;
    int unkC;
    int unk10;
};

struct ftPokeFushigisouExtendParamClass2 {
    float unk0;
    int unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct ftPokeFushigisouExtendParamClass3 {
    float unk0;
};

// PokeFushigisou's part of ftData: what the extendParam[] slots of its data point to.
struct ftPokeFushigisouExtendParams {
    const void* unk0; // not read here
    const ftPokeFushigisouExtendParamClass1* group1;
    const ftPokeFushigisouExtendParamClass2* group2;
    const ftPokeFushigisouExtendParamClass3* group3;
};

class ftPokeFushigisouExtendParamAccesser : public ftExtendParamAccesserEx<3999, 10, 23999, 4> {
public:
    ftPokeFushigisouExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_PokeFushigisou) { }
    virtual ~ftPokeFushigisouExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx<3999, 10, 23999, 4>::setup(extData);
        const ftPokeFushigisouExtendParams& params = *reinterpret_cast<const ftPokeFushigisouExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk4;
            m_floats[i][1] = &params.group1->unk8;
            m_floats[i][2] = &params.group2->unk0;
            m_floats[i][3] = &params.group2->unk8;
            m_floats[i][4] = &params.group2->unkC;
            m_floats[i][5] = &params.group2->unk10;
            m_floats[i][6] = &params.group2->unk14;
            m_floats[i][7] = &params.group2->unk18;
            m_floats[i][8] = &params.group2->unk1C;
            m_floats[i][9] = &params.group3->unk0;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unkC;
            m_ints[i][2] = &params.group1->unk10;
            m_ints[i][3] = &params.group2->unk4;
        }
    }
};

extern ftPokeFushigisouExtendParamAccesser g_ftPokeFushigisouExtendParamAccesser;
