#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// The template arguments are the RTTI string of the base in the data of the unit.
// TODO: identify the special moves the ExtendParam groups are for.

struct ftPokeZenigameExtendParamClass1 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    int unk1C;
    float unk20;
};

struct ftPokeZenigameExtendParamClass2 {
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
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    int unk50;
    int unk54;
    int unk58;
    float unk5C;
    float unk60;
    float unk64;
};

struct ftPokeZenigameExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
};

struct ftPokeZenigameExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
};

// PokeZenigame's part of ftData: what the extendParam[] slots of its data point to.
struct ftPokeZenigameExtendParams {
    const void* unk0; // not read here
    const ftPokeZenigameExtendParamClass1* group1;
    const ftPokeZenigameExtendParamClass2* group2;
    const ftPokeZenigameExtendParamClass3* group3;
    const ftPokeZenigameExtendParamClass4* group4;
};

class ftPokeZenigameExtendParamAccesser : public ftExtendParamAccesserEx<3999, 40, 23999, 5> {
public:
    ftPokeZenigameExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_PokeZenigame) { }
    virtual ~ftPokeZenigameExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx<3999, 40, 23999, 5>::setup(extData);
        const ftPokeZenigameExtendParams& params = *reinterpret_cast<const ftPokeZenigameExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk4;
            m_floats[i][1] = &params.group1->unk8;
            m_floats[i][2] = &params.group1->unkC;
            m_floats[i][3] = &params.group1->unk10;
            m_floats[i][4] = &params.group1->unk14;
            m_floats[i][5] = &params.group1->unk18;
            m_floats[i][6] = &params.group1->unk20;
            m_floats[i][7] = &params.group2->unk0;
            m_floats[i][8] = &params.group2->unk4;
            m_floats[i][9] = &params.group2->unk8;
            m_floats[i][10] = &params.group2->unkC;
            m_floats[i][11] = &params.group2->unk10;
            m_floats[i][12] = &params.group2->unk14;
            m_floats[i][13] = &params.group2->unk18;
            m_floats[i][14] = &params.group2->unk1C;
            m_floats[i][15] = &params.group2->unk20;
            m_floats[i][16] = &params.group2->unk24;
            m_floats[i][17] = &params.group2->unk28;
            m_floats[i][18] = &params.group2->unk2C;
            m_floats[i][19] = &params.group2->unk30;
            m_floats[i][20] = &params.group2->unk34;
            m_floats[i][21] = &params.group2->unk38;
            m_floats[i][22] = &params.group2->unk3C;
            m_floats[i][23] = &params.group2->unk40;
            m_floats[i][24] = &params.group2->unk44;
            m_floats[i][25] = &params.group2->unk48;
            m_floats[i][26] = &params.group2->unk4C;
            m_floats[i][27] = &params.group2->unk5C;
            m_floats[i][28] = &params.group2->unk60;
            m_floats[i][29] = &params.group2->unk64;
            m_floats[i][30] = &params.group3->unk0;
            m_floats[i][31] = &params.group3->unk4;
            m_floats[i][32] = &params.group3->unk8;
            m_floats[i][33] = &params.group3->unkC;
            m_floats[i][34] = &params.group3->unk10;
            m_floats[i][35] = &params.group3->unk14;
            m_floats[i][36] = &params.group3->unk18;
            m_floats[i][37] = &params.group4->unk0;
            m_floats[i][38] = &params.group4->unk4;
            m_floats[i][39] = &params.group4->unk8;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unk1C;
            m_ints[i][2] = &params.group2->unk50;
            m_ints[i][3] = &params.group2->unk54;
            m_ints[i][4] = &params.group2->unk58;
        }
    }
};

extern ftPokeZenigameExtendParamAccesser g_ftPokeZenigameExtendParamAccesser;
