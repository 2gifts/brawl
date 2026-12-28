#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftPokeLizardonExtendParamClass1 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    int unk3C;
    int unk40;
    float unk44;
    float unk48;
    float unk4C;
};

struct ftPokeLizardonExtendParamClass2 {
    float unk0;
};

struct ftPokeLizardonExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftPokeLizardonExtendParamClass4 {
    float unk0;
    float unk4;
    float unk8;
};

// PokeLizardon's part of ftData: what the extendParam[] slots of its data point to.
struct ftPokeLizardonExtendParams {
    const void* unk0; // not read here
    const ftPokeLizardonExtendParamClass1* group1;
    const ftPokeLizardonExtendParamClass2* group2;
    const ftPokeLizardonExtendParamClass3* group3;
    const ftPokeLizardonExtendParamClass4* group4;
};

class ftPokeLizardonExtendParamAccesser : public ftExtendParamAccesserEx<3999, 26, 23999, 3> {
public:
    ftPokeLizardonExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_PokeLizardon) { }
    virtual ~ftPokeLizardonExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx<3999, 26, 23999, 3>::setup(extData);
        const ftPokeLizardonExtendParams& params = *reinterpret_cast<const ftPokeLizardonExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk0;
            m_floats[i][1] = &params.group1->unk4;
            m_floats[i][2] = &params.group1->unk8;
            m_floats[i][3] = &params.group1->unkC;
            m_floats[i][4] = &params.group1->unk10;
            m_floats[i][5] = &params.group1->unk14;
            m_floats[i][6] = &params.group1->unk1C;
            m_floats[i][7] = &params.group1->unk20;
            m_floats[i][8] = &params.group1->unk24;
            m_floats[i][9] = &params.group1->unk28;
            m_floats[i][10] = &params.group1->unk2C;
            m_floats[i][11] = &params.group1->unk30;
            m_floats[i][12] = &params.group1->unk34;
            m_floats[i][13] = &params.group1->unk38;
            m_floats[i][14] = &params.group1->unk44;
            m_floats[i][15] = &params.group1->unk48;
            m_floats[i][16] = &params.group1->unk4C;
            m_floats[i][17] = &params.group2->unk0;
            m_floats[i][18] = &params.group3->unk0;
            m_floats[i][19] = &params.group3->unk4;
            m_floats[i][20] = &params.group3->unk8;
            m_floats[i][21] = &params.group3->unkC;
            m_floats[i][22] = &params.group3->unk10;
            m_floats[i][23] = &params.group4->unk0;
            m_floats[i][24] = &params.group4->unk4;
            m_floats[i][25] = &params.group4->unk8;
            m_ints[i][0] = &params.group1->unk18;
            m_ints[i][1] = &params.group1->unk3C;
            m_ints[i][2] = &params.group1->unk40;
        }
    }
};

extern ftPokeLizardonExtendParamAccesser g_ftPokeLizardonExtendParamAccesser;
