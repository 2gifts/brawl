#pragma once

#include <StaticAssert.h>
#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

// TODO: identify the special moves the ExtendParam groups are for
// TODO: UBFIX endianness

struct ftKirbyExtendParamClass1 {
    int unk0;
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
    int unk2C;
    float unk30;
    float unk34;
};

struct ftKirbyExtendParamClass2 {
    float unk0;
    int unk4;
    int unk8;
};

struct ftKirbyExtendParamClass3 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
};

struct ftKirbyExtendParamClass4 {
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
};

struct ftKirbyExtendParamClass5 {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    float unk1C;
    int unk20;
    int unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    int unk60;
    float unk64;
};

struct ftKirbyExtendParamClass6 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftKirbyExtendParamClass7 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    int unk10;
};

struct ftKirbyExtendParamClass8 {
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
    int unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    int unk40;
    float unk44;
    float unk48;
};

struct ftKirbyExtendParamClass9 {
    float unk0;
    float unk4;
    float unk8;
    int unkC;
    int unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    int unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    int unk48;
    float unk4C;
    float unk50;
    int unk54;
    float unk58;
    int unk5C;
};

struct ftKirbyExtendParamClass10 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
};

struct ftKirbyExtendParamClass11 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
};

struct ftKirbyExtendParamClass12 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    int unk18;
};

struct ftKirbyExtendParamClass13 {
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

struct ftKirbyExtendParamClass14 {
    int unk0;
    float unk4;
    float unk8;
    int unkC;
    int unk10;
};

struct ftKirbyExtendParamClass15 {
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

struct ftKirbyExtendParamClass16 {
    int unk0;
    int unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    int unk24;
};

struct ftKirbyExtendParamClass17 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    int unk14;
};

struct ftKirbyExtendParamClass18 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftKirbyExtendParamClass19 {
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

struct ftKirbyExtendParamClass20 {
    float unk0;
    int unk4;
    float unk8;
    float unkC;
};

struct ftKirbyExtendParamClass21 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftKirbyExtendParamClass22 {
    int unk0;
    int unk4;
    int unk8;
    float unkC;
    float unk10;
};

struct ftKirbyExtendParamClass23 {
    int unk0;
    int unk4;
    int unk8;
    float unkC;
    float unk10;
};

struct ftKirbyExtendParamClass24 {
    int unk0;
    int unk4;
    float unk8;
    float unkC;
};

struct ftKirbyExtendParamClass25 {
    int unk0;
    int unk4;
    int unk8;
    float unkC;
    float unk10;
    float unk14;
};

struct ftKirbyExtendParamClass26 {
    int unk0;
    int unk4;
    int unk8;
    float unkC;
    float unk10;
};

struct ftKirbyExtendParamClass27 {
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

struct ftKirbyExtendParamClass28 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    int unk1C;
    float unk20;
    float unk24;
};

struct ftKirbyExtendParamClass29 {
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
    int unk2C;
    int unk30;
    float unk34;
    float unk38;
    float unk3C;
};

struct ftKirbyExtendParamClass30 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    int unk20;
    float unk24;
    float unk28;
    float unk2C;
};

struct ftKirbyExtendParamClass31 {
    float unk0;
    float unk4;
};

struct ftKirbyExtendParamClass32 {
    int unk0;
    float unk4;
    float unk8;
};

struct ftKirbyExtendParamClass33 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
    float unk10;
};

struct ftKirbyExtendParamClass34 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftKirbyExtendParamClass35 {
    float unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftKirbyExtendParamClass36 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
    int unk10;
    float unk14;
    float unk18;
    float unk1C;
};

struct ftKirbyExtendParamClass37 {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
};

struct ftKirbyExtendParamClass38 {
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

struct ftKirbyExtendParamClass39 {
    float unk0;
    int unk4;
    float unk8;
    float unkC;
};

struct ftKirbyExtendParamClass40 {
    float unk0;
    int unk4;
};

struct ftKirbyExtendParamClass41 {
    float unk0;
    float unk4;
};

// Kirby's part of ftData: what the extendParam[] slots of its data point to.
struct ftKirbyExtendParams {
    const ftKirbyExtendParamClass1* group1;
    const ftKirbyExtendParamClass2* group2;
    const ftKirbyExtendParamClass3* group3;
    const ftKirbyExtendParamClass4* group4;
    const ftKirbyExtendParamClass5* group5;
    const ftKirbyExtendParamClass6* group6;
    const ftKirbyExtendParamClass7* group7;
    const ftKirbyExtendParamClass8* group8;
    const ftKirbyExtendParamClass9* group9;
    const ftKirbyExtendParamClass10* group10;
    const ftKirbyExtendParamClass11* group11;
    const ftKirbyExtendParamClass12* group12;
    const ftKirbyExtendParamClass13* group13;
    const ftKirbyExtendParamClass14* group14;
    const ftKirbyExtendParamClass15* group15;
    const ftKirbyExtendParamClass16* group16;
    const ftKirbyExtendParamClass17* group17;
    const ftKirbyExtendParamClass18* group18;
    const ftKirbyExtendParamClass19* group19;
    const ftKirbyExtendParamClass20* group20;
    const ftKirbyExtendParamClass21* group21;
    const ftKirbyExtendParamClass22* group22;
    const ftKirbyExtendParamClass23* group23;
    const ftKirbyExtendParamClass24* group24;
    const ftKirbyExtendParamClass25* group25;
    const ftKirbyExtendParamClass26* group26;
    const ftKirbyExtendParamClass27* group27;
    const ftKirbyExtendParamClass28* group28;
    const ftKirbyExtendParamClass29* group29;
    const ftKirbyExtendParamClass30* group30;
    const ftKirbyExtendParamClass31* group31;
    const ftKirbyExtendParamClass32* group32;
    const ftKirbyExtendParamClass33* group33;
    const ftKirbyExtendParamClass34* group34;
    const ftKirbyExtendParamClass35* group35;
    const ftKirbyExtendParamClass36* group36;
    const ftKirbyExtendParamClass37* group37;
    const ftKirbyExtendParamClass38* group38;
    const ftKirbyExtendParamClass39* group39;
    const ftKirbyExtendParamClass40* group40;
    const ftKirbyExtendParamClass41* group41;
};

class ftKirbyExtendParamAccesser : public ftExtendParamAccesserEx<3999, 291, 23999, 78> {
public:
    ftKirbyExtendParamAccesser() : ftExtendParamAccesserEx(Fighter_Kirby) { }
    virtual ~ftKirbyExtendParamAccesser() { }

    virtual void setup(const u8* extData) {
        ftExtendParamAccesserEx::setup(extData);
        const ftKirbyExtendParams& params = *reinterpret_cast<const ftKirbyExtendParams*>(reinterpret_cast<const ftData*>(extData)->extendParam);
        for (s32 i = 0; i < NumVariations; i++) {
            m_floats[i][0] = &params.group1->unk4;
            m_floats[i][1] = &params.group1->unk8;
            m_floats[i][2] = &params.group1->unkC;
            m_floats[i][3] = &params.group1->unk10;
            m_floats[i][4] = &params.group1->unk14;
            m_floats[i][5] = &params.group1->unk18;
            m_floats[i][6] = &params.group1->unk1C;
            m_floats[i][7] = &params.group1->unk20;
            m_floats[i][8] = &params.group1->unk24;
            m_floats[i][9] = &params.group1->unk28;
            m_floats[i][10] = &params.group1->unk30;
            m_floats[i][11] = &params.group1->unk34;
            m_floats[i][12] = &params.group2->unk0;
            m_floats[i][13] = &params.group3->unk0;
            m_floats[i][14] = &params.group3->unk4;
            m_floats[i][15] = &params.group3->unk8;
            m_floats[i][16] = &params.group3->unkC;
            m_floats[i][17] = &params.group3->unk10;
            m_floats[i][18] = &params.group3->unk14;
            m_floats[i][19] = &params.group4->unk8;
            m_floats[i][20] = &params.group4->unkC;
            m_floats[i][21] = &params.group4->unk10;
            m_floats[i][22] = &params.group4->unk14;
            m_floats[i][23] = &params.group4->unk18;
            m_floats[i][24] = &params.group4->unk1C;
            m_floats[i][25] = &params.group4->unk20;
            m_floats[i][26] = &params.group4->unk24;
            m_floats[i][27] = &params.group4->unk28;
            m_floats[i][28] = &params.group5->unk1C;
            m_floats[i][29] = &params.group5->unk28;
            m_floats[i][30] = &params.group5->unk2C;
            m_floats[i][31] = &params.group5->unk30;
            m_floats[i][32] = &params.group5->unk34;
            m_floats[i][33] = &params.group5->unk4C;
            m_floats[i][34] = &params.group5->unk50;
            m_floats[i][35] = &params.group5->unk54;
            m_floats[i][36] = &params.group5->unk58;
            m_floats[i][37] = &params.group5->unk5C;
            m_floats[i][38] = &params.group5->unk64;
            m_floats[i][39] = &params.group6->unk0;
            m_floats[i][40] = &params.group6->unk4;
            m_floats[i][41] = &params.group6->unk8;
            m_floats[i][42] = &params.group6->unkC;
            m_floats[i][43] = &params.group6->unk10;
            m_floats[i][44] = &params.group7->unk0;
            m_floats[i][45] = &params.group7->unk4;
            m_floats[i][46] = &params.group7->unk8;
            m_floats[i][47] = &params.group7->unkC;
            m_floats[i][48] = &params.group8->unk0;
            m_floats[i][49] = &params.group8->unk4;
            m_floats[i][50] = &params.group8->unk8;
            m_floats[i][51] = &params.group8->unkC;
            m_floats[i][52] = &params.group8->unk10;
            m_floats[i][53] = &params.group8->unk14;
            m_floats[i][54] = &params.group8->unk18;
            m_floats[i][55] = &params.group8->unk1C;
            m_floats[i][56] = &params.group8->unk20;
            m_floats[i][57] = &params.group8->unk24;
            m_floats[i][58] = &params.group8->unk28;
            m_floats[i][59] = &params.group8->unk30;
            m_floats[i][60] = &params.group8->unk34;
            m_floats[i][61] = &params.group8->unk38;
            m_floats[i][62] = &params.group8->unk3C;
            m_floats[i][63] = &params.group8->unk44;
            m_floats[i][64] = &params.group8->unk48;
            m_floats[i][72] = &params.group9->unk0;
            m_floats[i][73] = &params.group9->unk4;
            m_floats[i][74] = &params.group9->unk8;
            m_floats[i][75] = &params.group9->unk14;
            m_floats[i][76] = &params.group9->unk18;
            m_floats[i][77] = &params.group9->unk1C;
            m_floats[i][78] = &params.group9->unk20;
            m_floats[i][79] = &params.group9->unk24;
            m_floats[i][80] = &params.group9->unk28;
            m_floats[i][81] = &params.group9->unk30;
            m_floats[i][82] = &params.group9->unk34;
            m_floats[i][83] = &params.group9->unk38;
            m_floats[i][84] = &params.group9->unk3C;
            m_floats[i][85] = &params.group9->unk40;
            m_floats[i][86] = &params.group9->unk44;
            m_floats[i][87] = &params.group9->unk4C;
            m_floats[i][88] = &params.group9->unk50;
            m_floats[i][89] = &params.group9->unk58;
            m_floats[i][90] = &params.group10->unk0;
            m_floats[i][91] = &params.group10->unk4;
            m_floats[i][92] = &params.group10->unk8;
            m_floats[i][93] = &params.group10->unkC;
            m_floats[i][94] = &params.group10->unk10;
            m_floats[i][95] = &params.group10->unk14;
            m_floats[i][96] = &params.group11->unk0;
            m_floats[i][97] = &params.group11->unk4;
            m_floats[i][98] = &params.group11->unk8;
            m_floats[i][99] = &params.group11->unkC;
            m_floats[i][100] = &params.group11->unk10;
            m_floats[i][101] = &params.group11->unk14;
            m_floats[i][102] = &params.group12->unk0;
            m_floats[i][103] = &params.group12->unk4;
            m_floats[i][104] = &params.group12->unk8;
            m_floats[i][105] = &params.group12->unkC;
            m_floats[i][106] = &params.group12->unk10;
            m_floats[i][107] = &params.group12->unk14;
            m_floats[i][108] = &params.group13->unk0;
            m_floats[i][109] = &params.group13->unk4;
            m_floats[i][110] = &params.group13->unk8;
            m_floats[i][111] = &params.group13->unkC;
            m_floats[i][112] = &params.group13->unk10;
            m_floats[i][113] = &params.group13->unk14;
            m_floats[i][114] = &params.group13->unk1C;
            m_floats[i][115] = &params.group13->unk20;
            m_floats[i][116] = &params.group13->unk24;
            m_floats[i][117] = &params.group13->unk28;
            m_floats[i][118] = &params.group13->unk2C;
            m_floats[i][119] = &params.group13->unk30;
            m_floats[i][120] = &params.group13->unk34;
            m_floats[i][121] = &params.group13->unk38;
            m_floats[i][122] = &params.group13->unk44;
            m_floats[i][123] = &params.group13->unk48;
            m_floats[i][124] = &params.group13->unk4C;
            m_floats[i][125] = &params.group14->unk4;
            m_floats[i][126] = &params.group14->unk8;
            m_floats[i][127] = &params.group15->unk4;
            m_floats[i][128] = &params.group15->unk8;
            m_floats[i][129] = &params.group15->unkC;
            m_floats[i][130] = &params.group15->unk10;
            m_floats[i][131] = &params.group15->unk14;
            m_floats[i][132] = &params.group15->unk18;
            m_floats[i][133] = &params.group15->unk20;
            m_floats[i][65] = &params.group16->unk8;
            m_floats[i][66] = &params.group16->unkC;
            m_floats[i][67] = &params.group16->unk10;
            m_floats[i][68] = &params.group16->unk14;
            m_floats[i][69] = &params.group16->unk18;
            m_floats[i][70] = &params.group16->unk1C;
            m_floats[i][71] = &params.group16->unk20;
            m_floats[i][134] = &params.group17->unk0;
            m_floats[i][135] = &params.group17->unk4;
            m_floats[i][136] = &params.group17->unk8;
            m_floats[i][137] = &params.group17->unkC;
            m_floats[i][138] = &params.group17->unk10;
            m_floats[i][139] = &params.group18->unk0;
            m_floats[i][140] = &params.group18->unk4;
            m_floats[i][141] = &params.group18->unk8;
            m_floats[i][142] = &params.group18->unkC;
            m_floats[i][143] = &params.group19->unk0;
            m_floats[i][144] = &params.group19->unk4;
            m_floats[i][145] = &params.group19->unk8;
            m_floats[i][146] = &params.group19->unkC;
            m_floats[i][147] = &params.group19->unk10;
            m_floats[i][148] = &params.group19->unk14;
            m_floats[i][149] = &params.group19->unk18;
            m_floats[i][150] = &params.group19->unk1C;
            m_floats[i][151] = &params.group19->unk20;
            m_floats[i][152] = &params.group20->unk0;
            m_floats[i][153] = &params.group20->unk8;
            m_floats[i][154] = &params.group20->unkC;
            m_floats[i][155] = &params.group21->unk0;
            m_floats[i][156] = &params.group21->unk4;
            m_floats[i][157] = &params.group21->unk8;
            m_floats[i][158] = &params.group21->unkC;
            m_floats[i][159] = &params.group21->unk10;
            m_floats[i][160] = &params.group22->unkC;
            m_floats[i][161] = &params.group22->unk10;
            m_floats[i][162] = &params.group23->unkC;
            m_floats[i][163] = &params.group23->unk10;
            m_floats[i][164] = &params.group24->unk8;
            m_floats[i][165] = &params.group24->unkC;
            m_floats[i][166] = &params.group25->unkC;
            m_floats[i][167] = &params.group25->unk10;
            m_floats[i][168] = &params.group25->unk14;
            m_floats[i][169] = &params.group26->unkC;
            m_floats[i][170] = &params.group26->unk10;
            m_floats[i][171] = &params.group27->unk8;
            m_floats[i][172] = &params.group27->unkC;
            m_floats[i][173] = &params.group27->unk10;
            m_floats[i][174] = &params.group27->unk14;
            m_floats[i][175] = &params.group27->unk18;
            m_floats[i][176] = &params.group27->unk1C;
            m_floats[i][177] = &params.group27->unk20;
            m_floats[i][178] = &params.group27->unk24;
            m_floats[i][179] = &params.group27->unk28;
            m_floats[i][180] = &params.group27->unk2C;
            m_floats[i][181] = &params.group27->unk30;
            m_floats[i][182] = &params.group27->unk34;
            m_floats[i][183] = &params.group27->unk38;
            m_floats[i][184] = &params.group27->unk40;
            m_floats[i][185] = &params.group27->unk44;
            m_floats[i][186] = &params.group27->unk48;
            m_floats[i][187] = &params.group27->unk4C;
            m_floats[i][188] = &params.group27->unk50;
            m_floats[i][189] = &params.group27->unk54;
            m_floats[i][190] = &params.group27->unk58;
            m_floats[i][191] = &params.group27->unk5C;
            m_floats[i][192] = &params.group27->unk60;
            m_floats[i][193] = &params.group27->unk64;
            m_floats[i][194] = &params.group27->unk6C;
            m_floats[i][195] = &params.group27->unk70;
            m_floats[i][196] = &params.group27->unk74;
            m_floats[i][197] = &params.group27->unk78;
            m_floats[i][198] = &params.group27->unk7C;
            m_floats[i][199] = &params.group27->unk80;
            m_floats[i][200] = &params.group27->unk84;
            m_floats[i][201] = &params.group27->unk88;
            m_floats[i][202] = &params.group27->unk8C;
            m_floats[i][203] = &params.group27->unk90;
            m_floats[i][204] = &params.group27->unk94;
            m_floats[i][205] = &params.group27->unk98;
            m_floats[i][206] = &params.group27->unk9C;
            m_floats[i][207] = &params.group27->unkA0;
            m_floats[i][208] = &params.group27->unkA4;
            m_floats[i][209] = &params.group28->unk0;
            m_floats[i][210] = &params.group28->unk4;
            m_floats[i][211] = &params.group28->unk8;
            m_floats[i][212] = &params.group28->unkC;
            m_floats[i][213] = &params.group28->unk10;
            m_floats[i][214] = &params.group28->unk14;
            m_floats[i][215] = &params.group28->unk18;
            m_floats[i][216] = &params.group28->unk20;
            m_floats[i][217] = &params.group28->unk24;
            m_floats[i][218] = &params.group29->unk0;
            m_floats[i][219] = &params.group29->unk4;
            m_floats[i][220] = &params.group29->unk8;
            m_floats[i][221] = &params.group29->unkC;
            m_floats[i][222] = &params.group29->unk10;
            m_floats[i][223] = &params.group29->unk14;
            m_floats[i][224] = &params.group29->unk18;
            m_floats[i][225] = &params.group29->unk1C;
            m_floats[i][226] = &params.group29->unk20;
            m_floats[i][227] = &params.group29->unk24;
            m_floats[i][228] = &params.group29->unk28;
            m_floats[i][229] = &params.group29->unk34;
            m_floats[i][230] = &params.group29->unk38;
            m_floats[i][231] = &params.group29->unk3C;
            m_floats[i][232] = &params.group30->unk4;
            m_floats[i][233] = &params.group30->unk8;
            m_floats[i][234] = &params.group30->unkC;
            m_floats[i][235] = &params.group30->unk10;
            m_floats[i][236] = &params.group30->unk14;
            m_floats[i][237] = &params.group30->unk18;
            m_floats[i][238] = &params.group30->unk1C;
            m_floats[i][239] = &params.group30->unk24;
            m_floats[i][240] = &params.group30->unk28;
            m_floats[i][241] = &params.group30->unk2C;
            m_floats[i][242] = &params.group31->unk0;
            m_floats[i][243] = &params.group31->unk4;
            m_floats[i][244] = &params.group32->unk4;
            m_floats[i][245] = &params.group32->unk8;
            m_floats[i][246] = &params.group33->unk0;
            m_floats[i][247] = &params.group33->unk4;
            m_floats[i][248] = &params.group33->unk8;
            m_floats[i][249] = &params.group33->unkC;
            m_floats[i][250] = &params.group33->unk10;
            m_floats[i][251] = &params.group34->unk0;
            m_floats[i][252] = &params.group34->unk4;
            m_floats[i][253] = &params.group34->unk8;
            m_floats[i][254] = &params.group34->unkC;
            m_floats[i][255] = &params.group35->unk0;
            m_floats[i][256] = &params.group35->unk4;
            m_floats[i][257] = &params.group35->unk8;
            m_floats[i][258] = &params.group35->unkC;
            m_floats[i][259] = &params.group36->unk4;
            m_floats[i][260] = &params.group36->unk8;
            m_floats[i][261] = &params.group36->unkC;
            m_floats[i][262] = &params.group36->unk14;
            m_floats[i][263] = &params.group36->unk18;
            m_floats[i][264] = &params.group36->unk1C;
            m_floats[i][265] = &params.group37->unk4;
            m_floats[i][266] = &params.group37->unk8;
            m_floats[i][267] = &params.group37->unkC;
            m_floats[i][268] = &params.group38->unk0;
            m_floats[i][269] = &params.group38->unk4;
            m_floats[i][270] = &params.group38->unk8;
            m_floats[i][271] = &params.group38->unkC;
            m_floats[i][272] = &params.group38->unk10;
            m_floats[i][273] = &params.group38->unk14;
            m_floats[i][274] = &params.group38->unk1C;
            m_floats[i][275] = &params.group38->unk20;
            m_floats[i][276] = &params.group38->unk24;
            m_floats[i][277] = &params.group38->unk28;
            m_floats[i][278] = &params.group38->unk2C;
            m_floats[i][279] = &params.group38->unk30;
            m_floats[i][280] = &params.group38->unk34;
            m_floats[i][281] = &params.group38->unk38;
            m_floats[i][282] = &params.group38->unk44;
            m_floats[i][283] = &params.group38->unk48;
            m_floats[i][284] = &params.group38->unk4C;
            m_floats[i][285] = &params.group39->unk0;
            m_floats[i][286] = &params.group39->unk8;
            m_floats[i][287] = &params.group39->unkC;
            m_floats[i][288] = &params.group40->unk0;
            m_floats[i][289] = &params.group41->unk0;
            m_floats[i][290] = &params.group41->unk4;
            m_ints[i][0] = &params.group1->unk0;
            m_ints[i][1] = &params.group1->unk2C;
            m_ints[i][2] = &params.group2->unk4;
            m_ints[i][3] = &params.group2->unk8;
            m_ints[i][4] = &params.group4->unk0;
            m_ints[i][5] = &params.group4->unk4;
            m_ints[i][6] = &params.group5->unk0;
            m_ints[i][7] = &params.group5->unk4;
            m_ints[i][8] = &params.group5->unk8;
            m_ints[i][9] = &params.group5->unkC;
            m_ints[i][10] = &params.group5->unk10;
            m_ints[i][11] = &params.group5->unk14;
            m_ints[i][12] = &params.group5->unk18;
            m_ints[i][13] = &params.group5->unk20;
            m_ints[i][14] = &params.group5->unk24;
            m_ints[i][15] = &params.group5->unk38;
            m_ints[i][16] = &params.group5->unk3C;
            m_ints[i][17] = &params.group5->unk40;
            m_ints[i][18] = &params.group5->unk44;
            m_ints[i][19] = &params.group5->unk48;
            m_ints[i][20] = &params.group5->unk60;
            m_ints[i][21] = &params.group7->unk10;
            m_ints[i][22] = &params.group8->unk2C;
            m_ints[i][23] = &params.group8->unk40;
            m_ints[i][27] = &params.group9->unkC;
            m_ints[i][28] = &params.group9->unk10;
            m_ints[i][29] = &params.group9->unk2C;
            m_ints[i][30] = &params.group9->unk48;
            m_ints[i][31] = &params.group9->unk54;
            m_ints[i][32] = &params.group9->unk5C;
            m_ints[i][33] = &params.group10->unk18;
            m_ints[i][34] = &params.group11->unk18;
            m_ints[i][35] = &params.group12->unk18;
            m_ints[i][36] = &params.group13->unk18;
            m_ints[i][37] = &params.group13->unk3C;
            m_ints[i][38] = &params.group13->unk40;
            m_ints[i][39] = &params.group14->unk0;
            m_ints[i][40] = &params.group14->unkC;
            m_ints[i][41] = &params.group14->unk10;
            m_ints[i][42] = &params.group15->unk0;
            m_ints[i][43] = &params.group15->unk1C;
            m_ints[i][24] = &params.group16->unk0;
            m_ints[i][25] = &params.group16->unk4;
            m_ints[i][26] = &params.group16->unk24;
            m_ints[i][44] = &params.group17->unk14;
            m_ints[i][45] = &params.group20->unk4;
            m_ints[i][46] = &params.group22->unk0;
            m_ints[i][47] = &params.group22->unk4;
            m_ints[i][48] = &params.group22->unk8;
            m_ints[i][49] = &params.group23->unk0;
            m_ints[i][50] = &params.group23->unk4;
            m_ints[i][51] = &params.group23->unk8;
            m_ints[i][52] = &params.group24->unk0;
            m_ints[i][53] = &params.group24->unk4;
            m_ints[i][54] = &params.group25->unk0;
            m_ints[i][55] = &params.group25->unk4;
            m_ints[i][56] = &params.group25->unk8;
            m_ints[i][57] = &params.group26->unk0;
            m_ints[i][58] = &params.group26->unk4;
            m_ints[i][59] = &params.group26->unk8;
            m_ints[i][60] = &params.group27->unk0;
            m_ints[i][61] = &params.group27->unk4;
            m_ints[i][62] = &params.group27->unk3C;
            m_ints[i][63] = &params.group27->unk68;
            m_ints[i][64] = &params.group28->unk1C;
            m_ints[i][65] = &params.group29->unk2C;
            m_ints[i][66] = &params.group29->unk30;
            m_ints[i][67] = &params.group30->unk0;
            m_ints[i][68] = &params.group30->unk20;
            m_ints[i][69] = &params.group32->unk0;
            m_ints[i][70] = &params.group36->unk0;
            m_ints[i][71] = &params.group36->unk10;
            m_ints[i][72] = &params.group37->unk0;
            m_ints[i][73] = &params.group38->unk18;
            m_ints[i][74] = &params.group38->unk3C;
            m_ints[i][75] = &params.group38->unk40;
            m_ints[i][76] = &params.group39->unk4;
            m_ints[i][77] = &params.group40->unk4;
        }
    }
};

extern ftKirbyExtendParamAccesser g_ftKirbyExtendParamAccesser;
