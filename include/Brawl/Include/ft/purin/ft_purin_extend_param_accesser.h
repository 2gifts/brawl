#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

#pragma once

// TODO: identify the special moves these ExtendParam classes are for

struct ftPurinExtendParamClass1 {
    int unk0;
    int unk4;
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
    int unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    int unk68;
    float unk6C;
    float unk70;
    float unk74;
    float unk78;
    float unk7C;
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    float unk90;
    float unk94;
    float unk98;
    float unk9C;
    float unkA0;
    float unkA4;
};

struct ftPurinExtendParamClass2 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
};

struct ftPurinExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

// TODO: UBFIX endianness

// Purin's part of ftData: what the extendParam[] slots of its data point to.
struct ftPurinExtendParams {
    const ftPurinExtendParamClass1* group1;
    const ftPurinExtendParamClass2* group2;
    const ftPurinExtendParamClass3* group3;
};

class ftPurinExtendParamAccesser : public ftExtendParamAccesserEx<3999, 49, 23999, 4> {
public:
    ftPurinExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Jigglypuff) { }
    virtual ~ftPurinExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftPurinExtendParams& params = *reinterpret_cast<const ftPurinExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk8;
            m_floats[i][1] = &params.group1->unkC;
            m_floats[i][2] = &params.group1->unk10;
            m_floats[i][3] = &params.group1->unk14;
            m_floats[i][4] = &params.group1->unk18;
            m_floats[i][5] = &params.group1->unk1C;
            m_floats[i][6] = &params.group1->unk20;
            m_floats[i][7] = &params.group1->unk24;
            m_floats[i][8] = &params.group1->unk28;
            m_floats[i][9] = &params.group1->unk2C;
            m_floats[i][10] = &params.group1->unk30;
            m_floats[i][11] = &params.group1->unk34;
            m_floats[i][12] = &params.group1->unk38;
            m_floats[i][13] = &params.group1->unk40;
            m_floats[i][14] = &params.group1->unk44;
            m_floats[i][15] = &params.group1->unk48;
            m_floats[i][16] = &params.group1->unk4C;
            m_floats[i][17] = &params.group1->unk50;
            m_floats[i][18] = &params.group1->unk54;
            m_floats[i][19] = &params.group1->unk58;
            m_floats[i][20] = &params.group1->unk5C;
            m_floats[i][21] = &params.group1->unk60;
            m_floats[i][22] = &params.group1->unk64;
            m_floats[i][23] = &params.group1->unk6C;
            m_floats[i][24] = &params.group1->unk70;
            m_floats[i][25] = &params.group1->unk74;
            m_floats[i][26] = &params.group1->unk78;
            m_floats[i][27] = &params.group1->unk7C;
            m_floats[i][28] = &params.group1->unk80;
            m_floats[i][29] = &params.group1->unk84;
            m_floats[i][30] = &params.group1->unk88;
            m_floats[i][31] = &params.group1->unk8C;
            m_floats[i][32] = &params.group1->unk90;
            m_floats[i][33] = &params.group1->unk94;
            m_floats[i][34] = &params.group1->unk98;
            m_floats[i][35] = &params.group1->unk9C;
            m_floats[i][36] = &params.group1->unkA0;
            m_floats[i][37] = &params.group1->unkA4;

            m_floats[i][38] = &params.group2->unk0;
            m_floats[i][39] = &params.group2->unk4;
            m_floats[i][40] = &params.group2->unk8;
            m_floats[i][41] = &params.group2->unkC;
            m_floats[i][42] = &params.group2->unk10;
            m_floats[i][43] = &params.group2->unk14;
            m_floats[i][44] = &params.group2->unk18;

            m_floats[i][45] = &params.group3->unk0;
            m_floats[i][46] = &params.group3->unk4;
            m_floats[i][47] = &params.group3->unk8;
            m_floats[i][48] = &params.group3->unkC;

            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unk4;
            m_ints[i][2] = &params.group1->unk3C;
            m_ints[i][3] = &params.group1->unk68;
        }
    }
};
static_assert(sizeof(ftPurinExtendParamAccesser) == 0x1C8, "Class is the wrong size!");

extern ftPurinExtendParamAccesser g_ftPurinExtendParamAccesser;
