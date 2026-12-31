#include <types.h>
#include <ft/robot/ft_robot_article_info.h>
#include <ft/ft_slot_manager.h>
#include <so/so_archive_db.h>

#include <ft/ft_common_data_accesser.h>
#include <ft/builder/ft_builder_kinetic.h>
#include <ft/ft_extend_param_accesser.h>
#include <revolution/OS/OSError.h>
#include <so/so_value_accesser.h>

ftCommonDataAccesser g_ftCommonDataAccesser;

// One entry per fighter kind.
static ftKindData s_kindData[Fighter_Count];
ftCommonData g_ftCommonData;

// HYPOTHESIS: the part of a fighter's copy data for Kirby that this unit reads: the data of its articles.
struct ftKirbyBinData {
    u8 unk0[0x10];
    void* weaponData[2];
};

ftData* ftCommonDataAccesser::getData(ftKind kind) const
{
    return s_kindData[kind].data;
}

ftParam* ftCommonDataAccesser::getParamCommon() const
{
    // HYPOTHESIS: the common attribute block is returned through the ftParam view its callers cast from.
    return reinterpret_cast<ftParam*>(g_ftCommonData.commonParams[soValueAccesser::getValueVariation()]);
}

extern int g_soValueVariation;

// BYTES: the getters call it out of line.
#pragma dont_inline on
int soValueAccesser::getValueVariation()
{
    return g_soValueVariation;
}

#pragma dont_inline reset

ftParam* ftCommonDataAccesser::getParam(ftKind kind) const
{
    s32 index = soValueAccesser::getValueVariation();
    return s_kindData[kind].params[index];
}

ftParam* ftCommonDataAccesser::getParam(ftKind kind, int variation) const
{
    return s_kindData[kind].params[variation];
}

ftParamEtc* ftCommonDataAccesser::getParamEtc(ftKind kind) const
{
    return s_kindData[kind].ParamEtc;
}

// HYPOTHESIS: ftData + 0x1C is the common status-flag table, eight bytes per status. Nana shares Popo's.
struct ftDataStatusFlags {
    u8 unk0[0x1C];
    const ftStatusFlagData* statusFlags;
};

const ftStatusFlagData* ftCommonDataAccesser::getFtStatusData(ftKind kind, int status) const
{
    if (kind == Fighter_Nana) {
        kind = Fighter_Popo;
    }
    return reinterpret_cast<ftDataStatusFlags*>(s_kindData[kind].data)->statusFlags + status;
}

float ftCommonDataAccesser::getParamCommonFloat(u32 variation, u32 id) const
{
    return g_ftCommonData.commonFloatParams[variation].m_0[id - 3117];
}

s32 ftCommonDataAccesser::getParamCommonInt(u32 variation, u32 id) const
{
    return g_ftCommonData.commonIntParams[variation].m_0[id - 23030];
}

s32* ftCommonDataAccesser::getParamCommonIndefinite(u32 variation, u32 id) const
{
    return static_cast<s32*>(g_ftCommonData.commonIndefiniteParams[variation].m_0[id - 43026]);
}

void ftCommonDataAccesser::setupCommon(ftDataCommon* dataCommon)
{
    g_ftCommonData.dataCommon = dataCommon;
    g_ftCommonData.commonParams = dataCommon->ftCommonParams;
    g_ftCommonData.setup();
}

void ftCommonDataAccesser::setupDat(ftKind kind, const ftData* data)
{
    // BYTES: a pointer to const (its reads come ahead of the stores).
    s_kindData[kind].data = const_cast<ftData*>(data);
    s_kindData[kind].params = const_cast<ftParam**>(data->params);
    s_kindData[kind].ParamEtc = data->paramEtc;
    if (ftExtendParamAccesser::isExistAccesser(kind)) {
        ftExtendParamAccesser::getAccesser(kind)->setup(reinterpret_cast<const u8*>(data));
    } else {
        OSReport("isExistAccesser false.  kind = %4d \n", kind);
    }
}

bool ftCommonDataAccesser::isValidDat(ftKind kind)
{
    return s_kindData[kind].data != NULL;
}

u32 ftCommonDataAccesser::getResId(ftKind kind) const
{
    return g_ftSlotManager->m_resId[kind];
}

u32 ftCommonDataAccesser::getFinalResId(ftKind kind) const
{
    return g_ftSlotManager->m_finalResId[kind];
}

u32 ftCommonDataAccesser::getMotionResId(int slotNo, ftKind kind) const
{
    if (kind == Fighter_WarioMan) {
        return g_ftSlotManager->m_slots[slotNo].getResId(6, Fighter_Wario, false);
    }
    return g_ftSlotManager->m_slots[slotNo].getResId(6, kind, false);
}

u32 ftCommonDataAccesser::getModelResId(int slotNo, ftKind kind, u8 colorNo) const
{
    return g_ftSlotManager->m_slots[slotNo].getResId(8, kind, colorNo);
}

u32 ftCommonDataAccesser::getEtcResId(int slotNo, ftKind kind) const
{
    if (kind == Fighter_WarioMan) {
        return g_ftSlotManager->m_slots[slotNo].getResId(5, Fighter_Wario, false);
    }
    if (kind == Fighter_GKoopa) {
        return g_ftSlotManager->m_slots[slotNo].getResId(5, Fighter_Koopa, false);
    }
    return g_ftSlotManager->m_slots[slotNo].getResId(5, kind, false);
}

u32 ftCommonDataAccesser::getMotionEtcResId(int slotNo, ftKind kind) const
{
    if (kind == Fighter_WarioMan) {
        return g_ftSlotManager->m_slots[slotNo].getResId(7, Fighter_Wario, false);
    }
    if (kind == Fighter_GKoopa) {
        return g_ftSlotManager->m_slots[slotNo].getResId(7, Fighter_Koopa, false);
    }
    return g_ftSlotManager->m_slots[slotNo].getResId(7, kind, false);
}

u32 ftCommonDataAccesser::getEntryResId(ftKind kind, u8 colorNo) const
{
    return g_ftSlotManager->getEntryResId(kind, colorNo);
}

u32 ftCommonDataAccesser::getResultResId(ftKind kind, u8 colorNo) const
{
    return g_ftSlotManager->getResultResId(kind, colorNo);
}

u32 ftCommonDataAccesser::getKirbyResId(int slotNo, ftKind kind, int copyKind) const
{
    if (kind == Fighter_WarioMan) {
        return g_ftSlotManager->m_slots[slotNo].getKirbyModelResId(Fighter_Wario, copyKind);
    }
    if (kind == Fighter_GKoopa) {
        return g_ftSlotManager->m_slots[slotNo].getKirbyModelResId(Fighter_Koopa, copyKind);
    }
    return g_ftSlotManager->m_slots[slotNo].getKirbyModelResId(kind, copyKind);
}

void* ftCommonDataAccesser::getKirbyBinData(ftKind kind) const
{
    u32 slot = g_ftSlotManager->getKirbyBinId(kind);
    return soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
}

void ftCommonDataAccesser::reset(ftKind kind)
{
    s_kindData[kind].data = NULL;
    s_kindData[kind].params = NULL;
    s_kindData[kind].ParamEtc = NULL;
}

void ftCommonDataAccesser::reset()
{
    g_ftCommonData.dataCommon = NULL;
    g_ftCommonData.commonParams = NULL;
    for (int i = 0; i < Fighter_Count; i++) {
        reset(static_cast<ftKind>(i));
    }
}

void ftCommonData::setup()
{
    for (int i = 0; i < 2; i++) {
        commonFloatParams[i].m_0[0] = commonParams[i]->m_4;
        commonFloatParams[i].m_0[1] = commonParams[i]->m_8;
        commonFloatParams[i].m_0[2] = commonParams[i]->m_c;
        commonFloatParams[i].m_0[3] = commonParams[i]->m_10;
        commonFloatParams[i].m_0[4] = commonParams[i]->m_14;
        commonFloatParams[i].m_0[5] = commonParams[i]->m_18;
        commonFloatParams[i].m_0[6] = commonParams[i]->m_20;
        commonFloatParams[i].m_0[7] = commonParams[i]->m_24;
        commonFloatParams[i].m_0[8] = commonParams[i]->m_30;
        commonFloatParams[i].m_0[9] = commonParams[i]->m_34;
        commonFloatParams[i].m_0[10] = commonParams[i]->m_38;
        commonFloatParams[i].m_0[11] = commonParams[i]->m_3c;
        commonFloatParams[i].m_0[12] = commonParams[i]->m_40;
        commonFloatParams[i].m_0[13] = commonParams[i]->m_48;
        commonFloatParams[i].m_0[14] = commonParams[i]->m_4c;
        commonFloatParams[i].m_0[15] = commonParams[i]->m_50;
        commonFloatParams[i].m_0[16] = commonParams[i]->m_54;
        commonFloatParams[i].m_0[17] = commonParams[i]->m_58;
        commonFloatParams[i].m_0[18] = commonParams[i]->m_5c;
        commonFloatParams[i].m_0[19] = commonParams[i]->m_60;
        commonFloatParams[i].m_0[20] = commonParams[i]->m_64;
        commonFloatParams[i].m_0[21] = commonParams[i]->m_68;
        commonFloatParams[i].m_0[22] = commonParams[i]->m_70;
        commonFloatParams[i].m_0[23] = commonParams[i]->m_74;
        commonFloatParams[i].m_0[24] = commonParams[i]->m_78;
        commonFloatParams[i].m_0[25] = commonParams[i]->m_7c;
        commonFloatParams[i].m_0[26] = commonParams[i]->m_80;
        commonFloatParams[i].m_0[27] = commonParams[i]->m_84;
        commonFloatParams[i].m_0[28] = commonParams[i]->m_8c;
        commonFloatParams[i].m_0[29] = commonParams[i]->m_90;
        commonFloatParams[i].m_0[30] = commonParams[i]->m_94;
        commonFloatParams[i].m_0[31] = commonParams[i]->m_98;
        commonFloatParams[i].m_0[32] = commonParams[i]->m_a0;
        commonFloatParams[i].m_0[33] = commonParams[i]->m_a8;
        commonFloatParams[i].m_0[34] = commonParams[i]->m_ac;
        commonFloatParams[i].m_0[35] = commonParams[i]->m_b0;
        commonFloatParams[i].m_0[36] = commonParams[i]->m_b4;
        commonFloatParams[i].m_0[37] = commonParams[i]->m_b8;
        commonFloatParams[i].m_0[38] = commonParams[i]->m_bc;
        commonFloatParams[i].m_0[39] = commonParams[i]->m_c0;
        commonFloatParams[i].m_0[40] = commonParams[i]->m_c4;
        commonFloatParams[i].m_0[41] = commonParams[i]->m_c8;
        commonFloatParams[i].m_0[42] = commonParams[i]->m_cc;
        commonFloatParams[i].m_0[43] = commonParams[i]->m_d0;
        commonFloatParams[i].m_0[44] = commonParams[i]->m_d4;
        commonFloatParams[i].m_0[45] = commonParams[i]->m_d8;
        commonFloatParams[i].m_0[46] = commonParams[i]->m_dc;
        commonFloatParams[i].m_0[47] = commonParams[i]->m_e0;
        commonFloatParams[i].m_0[48] = commonParams[i]->m_e4;
        commonFloatParams[i].m_0[49] = commonParams[i]->m_e8;
        commonFloatParams[i].m_0[50] = commonParams[i]->m_ec;
        commonFloatParams[i].m_0[51] = commonParams[i]->m_f4;
        commonFloatParams[i].m_0[52] = commonParams[i]->m_fc;
        commonFloatParams[i].m_0[53] = commonParams[i]->m_100;
        commonFloatParams[i].m_0[54] = commonParams[i]->m_104;
        commonFloatParams[i].m_0[55] = commonParams[i]->m_108;
        commonFloatParams[i].m_0[56] = commonParams[i]->m_10c;
        commonFloatParams[i].m_0[57] = commonParams[i]->m_114;
        commonFloatParams[i].m_0[58] = commonParams[i]->m_118;
        commonFloatParams[i].m_0[59] = commonParams[i]->m_11c;
        commonFloatParams[i].m_0[60] = commonParams[i]->m_120;
        commonFloatParams[i].m_0[61] = commonParams[i]->m_124;
        commonFloatParams[i].m_0[62] = commonParams[i]->m_12c;
        commonFloatParams[i].m_0[63] = commonParams[i]->m_130;
        commonFloatParams[i].m_0[64] = commonParams[i]->m_134;
        commonFloatParams[i].m_0[65] = commonParams[i]->m_138;
        commonFloatParams[i].m_0[66] = commonParams[i]->m_13c;
        commonFloatParams[i].m_0[67] = commonParams[i]->m_144;
        commonFloatParams[i].m_0[68] = commonParams[i]->m_148;
        commonFloatParams[i].m_0[69] = commonParams[i]->m_14c;
        commonFloatParams[i].m_0[70] = commonParams[i]->m_158;
        commonFloatParams[i].m_0[71] = commonParams[i]->m_160;
        commonFloatParams[i].m_0[72] = commonParams[i]->m_164;
        commonFloatParams[i].m_0[73] = commonParams[i]->m_168;
        commonFloatParams[i].m_0[74] = commonParams[i]->m_16c;
        commonFloatParams[i].m_0[75] = commonParams[i]->m_170;
        commonFloatParams[i].m_0[76] = commonParams[i]->m_178;
        commonFloatParams[i].m_0[77] = commonParams[i]->m_184;
        commonFloatParams[i].m_0[78] = commonParams[i]->m_188;
        commonFloatParams[i].m_0[79] = commonParams[i]->m_194;
        commonFloatParams[i].m_0[80] = commonParams[i]->m_198;
        commonFloatParams[i].m_0[81] = commonParams[i]->m_1a8;
        commonFloatParams[i].m_0[82] = commonParams[i]->m_1ac;
        commonFloatParams[i].m_0[83] = commonParams[i]->m_1b8;
        commonFloatParams[i].m_0[84] = commonParams[i]->m_1bc;
        commonFloatParams[i].m_0[85] = commonParams[i]->m_1c0;
        commonFloatParams[i].m_0[86] = commonParams[i]->m_1c4;
        commonFloatParams[i].m_0[87] = commonParams[i]->m_1c8;
        commonFloatParams[i].m_0[88] = commonParams[i]->m_1cc;
        commonFloatParams[i].m_0[89] = commonParams[i]->m_1d0;
        commonFloatParams[i].m_0[90] = commonParams[i]->m_1d4;
        commonFloatParams[i].m_0[91] = commonParams[i]->m_1dc;
        commonFloatParams[i].m_0[92] = commonParams[i]->m_1e0;
        commonFloatParams[i].m_0[93] = commonParams[i]->m_1e4;
        commonFloatParams[i].m_0[94] = commonParams[i]->m_1e8;
        commonFloatParams[i].m_0[95] = commonParams[i]->m_1ec;
        commonFloatParams[i].m_0[96] = commonParams[i]->m_1f8;
        commonFloatParams[i].m_0[97] = commonParams[i]->m_200;
        commonFloatParams[i].m_0[98] = commonParams[i]->m_204;
        commonFloatParams[i].m_0[99] = commonParams[i]->cursorForceDispDistance;
        commonFloatParams[i].m_0[100] = commonParams[i]->m_228;
        commonFloatParams[i].m_0[101] = commonParams[i]->m_22c;
        commonFloatParams[i].m_0[102] = commonParams[i]->m_230;
        commonFloatParams[i].m_0[103] = commonParams[i]->m_238;
        commonFloatParams[i].m_0[104] = commonParams[i]->m_23c;
        commonFloatParams[i].m_0[105] = commonParams[i]->m_240;
        commonFloatParams[i].m_0[106] = commonParams[i]->m_248;
        commonFloatParams[i].m_0[107] = commonParams[i]->m_254;
        commonFloatParams[i].m_0[108] = commonParams[i]->m_25c;
        commonFloatParams[i].m_0[109] = commonParams[i]->m_260;
        commonFloatParams[i].m_0[110] = commonParams[i]->m_264;
        commonFloatParams[i].m_0[111] = commonParams[i]->m_26c;
        commonFloatParams[i].m_0[112] = commonParams[i]->m_270;
        commonFloatParams[i].m_0[113] = commonParams[i]->m_278;
        commonFloatParams[i].m_0[114] = commonParams[i]->m_27c;
        commonFloatParams[i].m_0[115] = commonParams[i]->m_284;
        commonFloatParams[i].m_0[116] = commonParams[i]->m_288;
        commonFloatParams[i].m_0[117] = commonParams[i]->m_28c;
        commonFloatParams[i].m_0[118] = commonParams[i]->m_294;
        commonFloatParams[i].m_0[119] = commonParams[i]->m_298;
        commonFloatParams[i].m_0[120] = commonParams[i]->m_2a0;
        commonFloatParams[i].m_0[121] = commonParams[i]->m_2a4;
        commonFloatParams[i].m_0[122] = commonParams[i]->m_2a8;
        commonFloatParams[i].m_0[123] = commonParams[i]->m_2ac;
        commonFloatParams[i].m_0[124] = commonParams[i]->m_2b0;
        commonFloatParams[i].m_0[125] = commonParams[i]->m_2b4;
        commonFloatParams[i].m_0[126] = commonParams[i]->m_2b8;
        commonFloatParams[i].m_0[127] = commonParams[i]->m_2bc;
        commonFloatParams[i].m_0[128] = commonParams[i]->m_2c0;
        commonFloatParams[i].m_0[129] = commonParams[i]->m_2c4;
        commonFloatParams[i].m_0[130] = commonParams[i]->m_2c8;
        commonFloatParams[i].m_0[131] = commonParams[i]->m_2cc;
        commonFloatParams[i].m_0[132] = commonParams[i]->m_2d0;
        commonFloatParams[i].m_0[133] = commonParams[i]->m_2d4;
        commonFloatParams[i].m_0[134] = commonParams[i]->m_2e0;
        commonFloatParams[i].m_0[135] = commonParams[i]->m_2e4;
        commonFloatParams[i].m_0[136] = commonParams[i]->m_2e8;
        commonFloatParams[i].m_0[137] = commonParams[i]->m_2ec;
        commonFloatParams[i].m_0[138] = commonParams[i]->m_2f0;
        commonFloatParams[i].m_0[139] = commonParams[i]->m_2f4;
        commonFloatParams[i].m_0[140] = commonParams[i]->m_2f8;
        commonFloatParams[i].m_0[141] = commonParams[i]->m_304;
        commonFloatParams[i].m_0[142] = commonParams[i]->m_30c;
        commonFloatParams[i].m_0[143] = commonParams[i]->m_310;
        commonFloatParams[i].m_0[144] = commonParams[i]->m_314;
        commonFloatParams[i].m_0[145] = commonParams[i]->m_318;
        commonFloatParams[i].m_0[146] = commonParams[i]->m_31c;
        commonFloatParams[i].m_0[147] = commonParams[i]->m_328;
        commonFloatParams[i].m_0[148] = commonParams[i]->m_32c;
        commonFloatParams[i].m_0[149] = commonParams[i]->m_334;
        commonFloatParams[i].m_0[150] = commonParams[i]->m_338;
        commonFloatParams[i].m_0[151] = commonParams[i]->m_33c;
        commonFloatParams[i].m_0[152] = commonParams[i]->m_340;
        commonFloatParams[i].m_0[153] = commonParams[i]->m_344;
        commonFloatParams[i].m_0[154] = commonParams[i]->m_348;
        commonFloatParams[i].m_0[155] = commonParams[i]->m_350;
        commonFloatParams[i].m_0[156] = commonParams[i]->m_354;
        commonFloatParams[i].m_0[157] = commonParams[i]->m_358;
        commonFloatParams[i].m_0[158] = commonParams[i]->m_368;
        commonFloatParams[i].m_0[159] = commonParams[i]->m_36c;
        commonFloatParams[i].m_0[160] = commonParams[i]->m_370;
        commonFloatParams[i].m_0[161] = commonParams[i]->m_374;
        commonFloatParams[i].m_0[162] = commonParams[i]->m_378;
        commonFloatParams[i].m_0[163] = commonParams[i]->m_37c;
        commonFloatParams[i].m_0[164] = commonParams[i]->m_388;
        commonFloatParams[i].m_0[165] = commonParams[i]->m_38c;
        commonFloatParams[i].m_0[166] = commonParams[i]->m_390;
        commonFloatParams[i].m_0[167] = commonParams[i]->m_394;
        commonFloatParams[i].m_0[168] = commonParams[i]->m_39c;
        commonFloatParams[i].m_0[169] = commonParams[i]->m_3a0;
        commonFloatParams[i].m_0[170] = commonParams[i]->m_3a8;
        commonFloatParams[i].m_0[171] = commonParams[i]->m_3ac;
        commonFloatParams[i].m_0[172] = commonParams[i]->m_3b0;
        commonFloatParams[i].m_0[173] = commonParams[i]->m_3b4;
        commonFloatParams[i].m_0[174] = commonParams[i]->m_3bc;
        commonFloatParams[i].m_0[175] = commonParams[i]->m_3c0;
        commonFloatParams[i].m_0[176] = commonParams[i]->m_3c4;
        commonFloatParams[i].m_0[177] = commonParams[i]->m_3c8;
        commonFloatParams[i].m_0[178] = commonParams[i]->m_3cc;
        commonFloatParams[i].m_0[179] = commonParams[i]->m_3d0;
        commonFloatParams[i].m_0[180] = commonParams[i]->m_3d4;
        commonFloatParams[i].m_0[181] = commonParams[i]->m_3d8;
        commonFloatParams[i].m_0[182] = commonParams[i]->m_3dc;
        commonFloatParams[i].m_0[183] = commonParams[i]->m_3f0;
        commonFloatParams[i].m_0[184] = commonParams[i]->m_3f4;
        commonFloatParams[i].m_0[185] = commonParams[i]->m_3f8;
        commonFloatParams[i].m_0[186] = commonParams[i]->m_468;
        commonFloatParams[i].m_0[187] = commonParams[i]->m_46c;
        commonFloatParams[i].m_0[188] = commonParams[i]->m_470;
        commonFloatParams[i].m_0[189] = commonParams[i]->m_474;
        commonFloatParams[i].m_0[190] = commonParams[i]->m_478;
        commonFloatParams[i].m_0[191] = commonParams[i]->m_47c;
        commonFloatParams[i].m_0[192] = commonParams[i]->m_480;
        commonFloatParams[i].m_0[193] = commonParams[i]->m_484;
        commonFloatParams[i].m_0[194] = commonParams[i]->m_488;
        commonFloatParams[i].m_0[195] = commonParams[i]->m_48c;
        commonFloatParams[i].m_0[196] = commonParams[i]->m_490;
        commonFloatParams[i].m_0[197] = commonParams[i]->m_494;
        commonFloatParams[i].m_0[198] = commonParams[i]->m_498;
        commonFloatParams[i].m_0[199] = commonParams[i]->m_49c;
        commonFloatParams[i].m_0[200] = commonParams[i]->m_4a0;
        commonFloatParams[i].m_0[201] = commonParams[i]->m_4a4;
        commonFloatParams[i].m_0[202] = commonParams[i]->m_4a8;
        commonFloatParams[i].m_0[203] = commonParams[i]->m_4ac;
        commonFloatParams[i].m_0[204] = commonParams[i]->m_4b0;
        commonFloatParams[i].m_0[205] = commonParams[i]->m_4b4;
        commonFloatParams[i].m_0[206] = commonParams[i]->m_4b8;
        commonFloatParams[i].m_0[207] = commonParams[i]->m_4bc;
        commonFloatParams[i].m_0[208] = commonParams[i]->m_4c0;
        commonFloatParams[i].m_0[209] = commonParams[i]->m_4c4;
        commonFloatParams[i].m_0[210] = commonParams[i]->m_4cc;
        commonFloatParams[i].m_0[211] = commonParams[i]->m_4d0;
        commonFloatParams[i].m_0[212] = commonParams[i]->m_4d4;
        commonFloatParams[i].m_0[213] = commonParams[i]->m_4d8;
        commonFloatParams[i].m_0[214] = commonParams[i]->m_4dc;
        commonFloatParams[i].m_0[215] = commonParams[i]->m_4e0;
        commonFloatParams[i].m_0[216] = commonParams[i]->m_4e4;
        commonFloatParams[i].m_0[217] = commonParams[i]->m_4e8;
        commonFloatParams[i].m_0[218] = commonParams[i]->m_4ec;
        commonFloatParams[i].m_0[219] = commonParams[i]->m_4f4;
        commonFloatParams[i].m_0[220] = commonParams[i]->m_4f8;
        commonFloatParams[i].m_0[221] = commonParams[i]->m_4fc;
        commonFloatParams[i].m_0[222] = commonParams[i]->m_500;
        commonFloatParams[i].m_0[223] = commonParams[i]->m_504;
        commonFloatParams[i].m_0[224] = commonParams[i]->m_508;
        commonFloatParams[i].m_0[225] = commonParams[i]->m_50c;
        commonFloatParams[i].m_0[226] = commonParams[i]->m_510;
        commonFloatParams[i].m_0[227] = commonParams[i]->m_514;
        commonFloatParams[i].m_0[228] = commonParams[i]->m_518;
        commonFloatParams[i].m_0[229] = commonParams[i]->m_51c;
        commonFloatParams[i].m_0[230] = commonParams[i]->m_520;
        commonFloatParams[i].m_0[231] = commonParams[i]->m_524;
        commonFloatParams[i].m_0[232] = commonParams[i]->m_528;
        commonFloatParams[i].m_0[233] = commonParams[i]->m_534;
        commonFloatParams[i].m_0[234] = commonParams[i]->m_538;
        commonFloatParams[i].m_0[235] = commonParams[i]->m_53c;
        commonFloatParams[i].m_0[236] = commonParams[i]->m_544;
        commonFloatParams[i].m_0[237] = commonParams[i]->m_548;
        commonFloatParams[i].m_0[238] = commonParams[i]->m_54c;
        commonFloatParams[i].m_0[239] = commonParams[i]->m_554;
        commonFloatParams[i].m_0[240] = commonParams[i]->m_558;
        commonFloatParams[i].m_0[241] = commonParams[i]->m_568;
        commonFloatParams[i].m_0[242] = commonParams[i]->m_56c;
        commonFloatParams[i].m_0[243] = commonParams[i]->m_578;
        commonFloatParams[i].m_0[244] = commonParams[i]->m_580;
        commonFloatParams[i].m_0[245] = commonParams[i]->m_594;
        commonFloatParams[i].m_0[246] = commonParams[i]->m_598;
        commonFloatParams[i].m_0[247] = commonParams[i]->m_59c;
        commonFloatParams[i].m_0[248] = commonParams[i]->m_5a4;
        commonFloatParams[i].m_0[249] = commonParams[i]->m_5a8;
        commonFloatParams[i].m_0[250] = commonParams[i]->m_5ac;
        commonFloatParams[i].m_0[251] = commonParams[i]->m_5b0;
        commonFloatParams[i].m_0[252] = commonParams[i]->m_5b4;
        commonFloatParams[i].m_0[253] = commonParams[i]->m_5b8;
        commonFloatParams[i].m_0[254] = commonParams[i]->m_5bc;
        commonFloatParams[i].m_0[255] = commonParams[i]->m_5c0;
        commonFloatParams[i].m_0[256] = commonParams[i]->m_5c8;
        commonFloatParams[i].m_0[257] = commonParams[i]->m_5cc;
        commonFloatParams[i].m_0[258] = commonParams[i]->m_5d0;
        commonFloatParams[i].m_0[259] = commonParams[i]->m_5d4;
        commonFloatParams[i].m_0[260] = commonParams[i]->m_5d8;
        commonFloatParams[i].m_0[261] = commonParams[i]->m_5dc;
        commonFloatParams[i].m_0[262] = commonParams[i]->m_5e0;
        commonFloatParams[i].m_0[263] = commonParams[i]->m_5e4;
        commonFloatParams[i].m_0[264] = commonParams[i]->m_5ec;
        commonFloatParams[i].m_0[265] = commonParams[i]->m_5f0;
        commonFloatParams[i].m_0[266] = commonParams[i]->m_5f4;
        commonFloatParams[i].m_0[267] = commonParams[i]->m_5f8;
        commonFloatParams[i].m_0[268] = commonParams[i]->m_5fc;
        commonFloatParams[i].m_0[269] = commonParams[i]->m_600;
        commonFloatParams[i].m_0[270] = commonParams[i]->m_604;
        commonFloatParams[i].m_0[271] = commonParams[i]->m_608;
        commonFloatParams[i].m_0[272] = commonParams[i]->m_60c;
        commonFloatParams[i].m_0[273] = commonParams[i]->m_610;
        commonFloatParams[i].m_0[274] = commonParams[i]->m_614;
        commonFloatParams[i].m_0[275] = commonParams[i]->m_618;
        commonFloatParams[i].m_0[276] = commonParams[i]->m_61c;
        commonFloatParams[i].m_0[277] = commonParams[i]->m_620;
        commonFloatParams[i].m_0[278] = commonParams[i]->m_624;
        commonFloatParams[i].m_0[279] = commonParams[i]->m_628;
        commonFloatParams[i].m_0[280] = commonParams[i]->m_62c;
        commonFloatParams[i].m_0[281] = commonParams[i]->m_630;
        commonFloatParams[i].m_0[282] = commonParams[i]->m_634;
        commonFloatParams[i].m_0[283] = commonParams[i]->m_638;
        commonFloatParams[i].m_0[284] = commonParams[i]->m_63c;
        commonFloatParams[i].m_0[285] = commonParams[i]->m_640;
        commonFloatParams[i].m_0[286] = commonParams[i]->m_644;
        commonFloatParams[i].m_0[287] = commonParams[i]->m_648;
        commonFloatParams[i].m_0[288] = commonParams[i]->m_64c;
        commonFloatParams[i].m_0[289] = commonParams[i]->m_650;
        commonFloatParams[i].m_0[290] = commonParams[i]->m_654;
        commonFloatParams[i].m_0[291] = commonParams[i]->m_658;
        commonFloatParams[i].m_0[292] = commonParams[i]->m_65c;
        commonFloatParams[i].m_0[293] = commonParams[i]->m_660;
        commonFloatParams[i].m_0[294] = commonParams[i]->m_664;
        commonFloatParams[i].m_0[295] = commonParams[i]->m_668;
        commonFloatParams[i].m_0[296] = commonParams[i]->m_66c;
        commonFloatParams[i].m_0[297] = commonParams[i]->m_670;
        commonFloatParams[i].m_0[298] = commonParams[i]->m_674;
        commonFloatParams[i].m_0[299] = commonParams[i]->m_678;
        commonFloatParams[i].m_0[300] = commonParams[i]->m_67c;
        commonFloatParams[i].m_0[301] = commonParams[i]->m_680;
        commonFloatParams[i].m_0[302] = commonParams[i]->m_684;
        commonFloatParams[i].m_0[303] = commonParams[i]->m_688;
        commonFloatParams[i].m_0[304] = commonParams[i]->m_68c;
        commonFloatParams[i].m_0[305] = commonParams[i]->m_690;
        commonFloatParams[i].m_0[306] = commonParams[i]->m_694;
        commonFloatParams[i].m_0[307] = commonParams[i]->m_698;
        commonFloatParams[i].m_0[308] = commonParams[i]->m_69c;
        commonFloatParams[i].m_0[309] = commonParams[i]->m_6a0;
        commonFloatParams[i].m_0[310] = commonParams[i]->m_6a4;
        commonFloatParams[i].m_0[311] = commonParams[i]->m_6a8;
        commonFloatParams[i].m_0[312] = commonParams[i]->m_6ac;
        commonFloatParams[i].m_0[313] = commonParams[i]->m_6b0;
        commonFloatParams[i].m_0[314] = commonParams[i]->m_6b4;
        commonFloatParams[i].m_0[315] = commonParams[i]->m_6b8;
        commonFloatParams[i].m_0[316] = commonParams[i]->m_6bc;
        commonFloatParams[i].m_0[317] = commonParams[i]->m_6c0;
        commonFloatParams[i].m_0[318] = commonParams[i]->m_6c4;
        commonFloatParams[i].m_0[319] = commonParams[i]->m_6c8;
        commonFloatParams[i].m_0[320] = commonParams[i]->m_6cc;
        commonFloatParams[i].m_0[321] = commonParams[i]->m_6d0;
        commonFloatParams[i].m_0[322] = commonParams[i]->m_6d8;
        commonFloatParams[i].m_0[323] = commonParams[i]->m_6dc;
        commonFloatParams[i].m_0[324] = commonParams[i]->m_6e0;
        commonFloatParams[i].m_0[325] = commonParams[i]->m_6e4;
        commonFloatParams[i].m_0[326] = commonParams[i]->m_70c;
        commonFloatParams[i].m_0[327] = commonParams[i]->m_710;
        commonFloatParams[i].m_0[328] = commonParams[i]->m_718;
        commonFloatParams[i].m_0[329] = commonParams[i]->m_720;
        commonFloatParams[i].m_0[330] = commonParams[i]->m_724;
        commonFloatParams[i].m_0[331] = commonParams[i]->m_728;
        commonFloatParams[i].m_0[332] = commonParams[i]->m_74c;
        commonFloatParams[i].m_0[333] = commonParams[i]->m_750;
        commonFloatParams[i].m_0[334] = commonParams[i]->m_754;
        commonFloatParams[i].m_0[335] = commonParams[i]->m_758;
        commonFloatParams[i].m_0[336] = commonParams[i]->m_75c;
        commonFloatParams[i].m_0[337] = commonParams[i]->m_760;
        commonFloatParams[i].m_0[338] = commonParams[i]->m_770;
        commonFloatParams[i].m_0[339] = commonParams[i]->m_77c;
        commonFloatParams[i].m_0[340] = commonParams[i]->m_780;
        commonFloatParams[i].m_0[341] = commonParams[i]->m_794;
        commonFloatParams[i].m_0[342] = commonParams[i]->m_798;
        commonFloatParams[i].m_0[343] = commonParams[i]->m_79c;
        commonFloatParams[i].m_0[344] = commonParams[i]->m_7a0;
        commonFloatParams[i].m_0[345] = commonParams[i]->m_7a4;
        commonFloatParams[i].m_0[346] = commonParams[i]->m_7a8;
        commonFloatParams[i].m_0[347] = commonParams[i]->m_7ac;
        commonFloatParams[i].m_0[348] = commonParams[i]->m_7b0;
        commonFloatParams[i].m_0[349] = commonParams[i]->m_7b8;
        commonFloatParams[i].m_0[350] = commonParams[i]->m_7c0;
        commonFloatParams[i].m_0[351] = commonParams[i]->m_7c4;
        commonFloatParams[i].m_0[352] = commonParams[i]->m_7c8;
        commonFloatParams[i].m_0[353] = commonParams[i]->m_7cc;
        commonFloatParams[i].m_0[354] = commonParams[i]->m_804;
        commonFloatParams[i].m_0[355] = commonParams[i]->m_808;
        commonFloatParams[i].m_0[356] = commonParams[i]->m_80c;
        commonFloatParams[i].m_0[357] = commonParams[i]->m_810;
        commonFloatParams[i].m_0[358] = commonParams[i]->m_814;
        commonFloatParams[i].m_0[359] = commonParams[i]->m_818;
        commonFloatParams[i].m_0[360] = commonParams[i]->m_81c;
        commonFloatParams[i].m_0[361] = commonParams[i]->m_824;
        commonFloatParams[i].m_0[362] = commonParams[i]->m_82c;
        commonFloatParams[i].m_0[363] = commonParams[i]->m_830;
        commonFloatParams[i].m_0[364] = commonParams[i]->m_834;
        commonFloatParams[i].m_0[365] = commonParams[i]->m_838;
        commonFloatParams[i].m_0[366] = commonParams[i]->m_83c;
        commonFloatParams[i].m_0[367] = commonParams[i]->m_840;
        commonFloatParams[i].m_0[368] = commonParams[i]->m_850;
        commonFloatParams[i].m_0[369] = commonParams[i]->m_854;
        commonFloatParams[i].m_0[370] = commonParams[i]->m_858;
        commonFloatParams[i].m_0[371] = commonParams[i]->m_85c;
        commonFloatParams[i].m_0[372] = commonParams[i]->m_860;
        commonFloatParams[i].m_0[373] = commonParams[i]->m_874;
        commonFloatParams[i].m_0[374] = commonParams[i]->m_878;
        commonFloatParams[i].m_0[375] = commonParams[i]->m_87c;
        commonFloatParams[i].m_0[376] = commonParams[i]->m_880;
        commonFloatParams[i].m_0[377] = commonParams[i]->m_884;
        commonFloatParams[i].m_0[378] = commonParams[i]->m_888;
        commonFloatParams[i].m_0[379] = commonParams[i]->m_88c;
        commonFloatParams[i].m_0[380] = commonParams[i]->m_890;
        commonFloatParams[i].m_0[381] = commonParams[i]->m_898;
        commonIntParams[i].m_0[0] = commonParams[i]->m_0;
        commonIntParams[i].m_0[1] = commonParams[i]->m_1c;
        commonIntParams[i].m_0[2] = commonParams[i]->m_28;
        commonIntParams[i].m_0[3] = commonParams[i]->m_2c;
        commonIntParams[i].m_0[4] = commonParams[i]->m_44;
        commonIntParams[i].m_0[5] = commonParams[i]->m_6c;
        commonIntParams[i].m_0[6] = commonParams[i]->m_88;
        commonIntParams[i].m_0[7] = commonParams[i]->m_9c;
        commonIntParams[i].m_0[8] = commonParams[i]->m_a4;
        commonIntParams[i].m_0[9] = commonParams[i]->m_f0;
        commonIntParams[i].m_0[10] = commonParams[i]->m_f8;
        commonIntParams[i].m_0[11] = commonParams[i]->m_110;
        commonIntParams[i].m_0[12] = commonParams[i]->m_128;
        commonIntParams[i].m_0[13] = commonParams[i]->m_140;
        commonIntParams[i].m_0[14] = commonParams[i]->m_150;
        commonIntParams[i].m_0[15] = commonParams[i]->m_154;
        commonIntParams[i].m_0[16] = commonParams[i]->m_15c;
        commonIntParams[i].m_0[17] = commonParams[i]->m_174;
        commonIntParams[i].m_0[18] = commonParams[i]->m_17c;
        commonIntParams[i].m_0[19] = commonParams[i]->m_180;
        commonIntParams[i].m_0[20] = commonParams[i]->m_18c;
        commonIntParams[i].m_0[21] = commonParams[i]->m_190;
        commonIntParams[i].m_0[22] = commonParams[i]->m_19c;
        commonIntParams[i].m_0[23] = commonParams[i]->m_1a0;
        commonIntParams[i].m_0[24] = commonParams[i]->m_1a4;
        commonIntParams[i].m_0[25] = commonParams[i]->m_1b0;
        commonIntParams[i].m_0[26] = commonParams[i]->m_1b4;
        commonIntParams[i].m_0[27] = commonParams[i]->m_1d8;
        commonIntParams[i].m_0[28] = commonParams[i]->m_1f0;
        commonIntParams[i].m_0[29] = commonParams[i]->m_1f4;
        commonIntParams[i].m_0[30] = commonParams[i]->m_1fc;
        commonIntParams[i].m_0[31] = commonParams[i]->m_208;
        commonIntParams[i].m_0[32] = commonParams[i]->m_20c;
        commonIntParams[i].m_0[33] = commonParams[i]->m_214;
        commonIntParams[i].m_0[34] = commonParams[i]->m_218;
        commonIntParams[i].m_0[35] = commonParams[i]->m_21c;
        commonIntParams[i].m_0[36] = commonParams[i]->m_220;
        commonIntParams[i].m_0[37] = commonParams[i]->m_224;
        commonIntParams[i].m_0[38] = commonParams[i]->noDiscretionFinalCount;
        commonIntParams[i].m_0[39] = commonParams[i]->m_244;
        commonIntParams[i].m_0[40] = commonParams[i]->m_24c;
        commonIntParams[i].m_0[41] = commonParams[i]->m_250;
        commonIntParams[i].m_0[42] = commonParams[i]->m_258;
        commonIntParams[i].m_0[43] = commonParams[i]->m_268;
        commonIntParams[i].m_0[44] = commonParams[i]->m_274;
        commonIntParams[i].m_0[45] = commonParams[i]->m_280;
        commonIntParams[i].m_0[46] = commonParams[i]->m_290;
        commonIntParams[i].m_0[47] = commonParams[i]->m_29c;
        commonIntParams[i].m_0[48] = commonParams[i]->m_2d8;
        commonIntParams[i].m_0[49] = commonParams[i]->m_2dc;
        commonIntParams[i].m_0[50] = commonParams[i]->m_2fc;
        commonIntParams[i].m_0[51] = commonParams[i]->m_300;
        commonIntParams[i].m_0[52] = commonParams[i]->m_308;
        commonIntParams[i].m_0[53] = commonParams[i]->m_320;
        commonIntParams[i].m_0[54] = commonParams[i]->m_324;
        commonIntParams[i].m_0[55] = commonParams[i]->m_330;
        commonIntParams[i].m_0[56] = commonParams[i]->m_34c;
        commonIntParams[i].m_0[57] = commonParams[i]->m_35c;
        commonIntParams[i].m_0[58] = commonParams[i]->m_360;
        commonIntParams[i].m_0[59] = commonParams[i]->m_364;
        commonIntParams[i].m_0[60] = commonParams[i]->m_380;
        commonIntParams[i].m_0[61] = commonParams[i]->m_384;
        commonIntParams[i].m_0[62] = commonParams[i]->m_398;
        commonIntParams[i].m_0[63] = commonParams[i]->m_3a4;
        commonIntParams[i].m_0[64] = commonParams[i]->m_3b8;
        commonIntParams[i].m_0[65] = commonParams[i]->m_3e0;
        commonIntParams[i].m_0[66] = commonParams[i]->m_3e4;
        commonIntParams[i].m_0[67] = commonParams[i]->m_3e8;
        commonIntParams[i].m_0[68] = commonParams[i]->m_3ec;
        commonIntParams[i].m_0[69] = commonParams[i]->m_414;
        commonIntParams[i].m_0[70] = commonParams[i]->m_458;
        commonIntParams[i].m_0[71] = commonParams[i]->m_45c;
        commonIntParams[i].m_0[72] = commonParams[i]->m_460;
        commonIntParams[i].m_0[73] = commonParams[i]->m_464;
        commonIntParams[i].m_0[74] = commonParams[i]->m_4c8;
        commonIntParams[i].m_0[75] = commonParams[i]->m_4f0;
        commonIntParams[i].m_0[76] = commonParams[i]->m_52c;
        commonIntParams[i].m_0[77] = commonParams[i]->m_530;
        commonIntParams[i].m_0[78] = commonParams[i]->m_540;
        commonIntParams[i].m_0[79] = commonParams[i]->m_550;
        commonIntParams[i].m_0[80] = commonParams[i]->m_55c;
        commonIntParams[i].m_0[81] = commonParams[i]->m_560;
        commonIntParams[i].m_0[82] = commonParams[i]->m_564;
        commonIntParams[i].m_0[83] = commonParams[i]->m_570;
        commonIntParams[i].m_0[84] = commonParams[i]->m_574;
        commonIntParams[i].m_0[85] = commonParams[i]->m_57c;
        commonIntParams[i].m_0[86] = commonParams[i]->m_584;
        commonIntParams[i].m_0[87] = commonParams[i]->m_588;
        commonIntParams[i].m_0[88] = commonParams[i]->m_58c;
        commonIntParams[i].m_0[89] = commonParams[i]->m_590;
        commonIntParams[i].m_0[90] = commonParams[i]->m_5a0;
        commonIntParams[i].m_0[91] = commonParams[i]->m_5c4;
        commonIntParams[i].m_0[92] = commonParams[i]->m_5e8;
        commonIntParams[i].m_0[93] = commonParams[i]->m_6d4;
        commonIntParams[i].m_0[94] = commonParams[i]->m_6e8;
        commonIntParams[i].m_0[95] = commonParams[i]->m_6ec;
        commonIntParams[i].m_0[96] = commonParams[i]->m_6f0;
        commonIntParams[i].m_0[97] = commonParams[i]->m_6f4;
        commonIntParams[i].m_0[98] = commonParams[i]->m_6f8;
        commonIntParams[i].m_0[99] = commonParams[i]->m_6fc;
        commonIntParams[i].m_0[100] = commonParams[i]->m_700;
        commonIntParams[i].m_0[101] = commonParams[i]->m_704;
        commonIntParams[i].m_0[102] = commonParams[i]->m_708;
        commonIntParams[i].m_0[103] = commonParams[i]->m_714;
        commonIntParams[i].m_0[104] = commonParams[i]->m_71c;
        commonIntParams[i].m_0[105] = commonParams[i]->m_734;
        commonIntParams[i].m_0[106] = commonParams[i]->m_738;
        commonIntParams[i].m_0[107] = commonParams[i]->m_73c;
        commonIntParams[i].m_0[108] = commonParams[i]->m_740;
        commonIntParams[i].m_0[109] = commonParams[i]->m_744;
        commonIntParams[i].m_0[110] = commonParams[i]->m_748;
        commonIntParams[i].m_0[111] = commonParams[i]->m_764;
        commonIntParams[i].m_0[112] = commonParams[i]->m_774;
        commonIntParams[i].m_0[113] = commonParams[i]->m_778;
        commonIntParams[i].m_0[114] = commonParams[i]->m_784;
        commonIntParams[i].m_0[115] = commonParams[i]->m_788;
        commonIntParams[i].m_0[116] = commonParams[i]->m_78c;
        commonIntParams[i].m_0[117] = commonParams[i]->m_790;
        commonIntParams[i].m_0[118] = commonParams[i]->m_7b4;
        commonIntParams[i].m_0[119] = commonParams[i]->m_7bc;
        commonIntParams[i].m_0[120] = commonParams[i]->m_7d0;
        commonIntParams[i].m_0[121] = commonParams[i]->m_7d4;
        commonIntParams[i].m_0[122] = commonParams[i]->m_7d8;
        commonIntParams[i].m_0[123] = commonParams[i]->m_7e4;
        commonIntParams[i].m_0[124] = commonParams[i]->m_7e8;
        commonIntParams[i].m_0[125] = commonParams[i]->m_7ec;
        commonIntParams[i].m_0[126] = commonParams[i]->m_7f0;
        commonIntParams[i].m_0[127] = commonParams[i]->m_7f4;
        commonIntParams[i].m_0[128] = commonParams[i]->m_7f8;
        commonIntParams[i].m_0[129] = commonParams[i]->m_7fc;
        commonIntParams[i].m_0[130] = commonParams[i]->m_800;
        commonIntParams[i].m_0[131] = commonParams[i]->m_820;
        commonIntParams[i].m_0[132] = commonParams[i]->m_828;
        commonIntParams[i].m_0[133] = commonParams[i]->m_844;
        commonIntParams[i].m_0[134] = commonParams[i]->m_848;
        commonIntParams[i].m_0[135] = commonParams[i]->m_84c;
        commonIntParams[i].m_0[136] = commonParams[i]->m_864;
        commonIntParams[i].m_0[137] = commonParams[i]->m_868;
        commonIntParams[i].m_0[138] = commonParams[i]->m_86c;
        commonIntParams[i].m_0[139] = commonParams[i]->m_870;
        commonIntParams[i].m_0[140] = commonParams[i]->m_894;
        commonIndefiniteParams[i].m_0[0] = &commonParams[i]->m_3fc;
        commonIndefiniteParams[i].m_0[1] = &commonParams[i]->m_418;
        commonIndefiniteParams[i].m_0[2] = &commonParams[i]->m_72c;
        commonIndefiniteParams[i].m_0[3] = &commonParams[i]->m_768;
        commonIndefiniteParams[i].m_0[4] = &commonParams[i]->m_7dc;
        commonFloatParams[i].m_0[16] *= -1.0f;
        commonFloatParams[i].m_0[75] *= -1.0f;
        commonFloatParams[i].m_0[50] *= -1.0f;
    }
}

void* ftCommonDataAccesser::getWeaponData0(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Kirby].data->extendParam[42];
}

void* ftCommonDataAccesser::getWeaponData1(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Kirby].data->extendParam[43];
}

void* ftCommonDataAccesser::getWeaponData2(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Kirby].data->extendParam[45];
}

void* ftCommonDataAccesser::getKirbyStoneData() const
{
    return s_kindData[Fighter_Kirby].data->extendParam[46];
}

void* ftCommonDataAccesser::getWeaponData3(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Kirby].data->extendParam[46];
}

void* ftCommonDataAccesser::getWeaponData4(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Kirby].data->extendParam[47];
}

void* ftCommonDataAccesser::getWeaponData5(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Kirby].data->extendParam[48];
}

template <>
const wnKirbyPikminData* ftCommonDataAccesser::getWeaponData<wnKirbyPikminData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnKirbyPikminData*>(s_kindData[Fighter_Kirby].data->extendParam[61]);
}

// Owner's extendParam slot, or Kirby's copy from that fighter's public "data" archive.
#define FT_OWNER_OR_KIRBY(owner, index, copyIndex)                                                     \
    switch (kind) {                                                                                    \
    case owner:                                                                                        \
        return s_kindData[owner].data->extendParam[index];                                        \
    case Fighter_Kirby: {                                                                              \
        u32 slot = g_ftSlotManager->getKirbyBinId(owner);                                               \
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U); \
        return static_cast<ftKirbyBinData*>(address)->weaponData[copyIndex];                                   \
    }                                                                                                  \
    default:                                                                                           \
        return NULL;                                                                                   \
    }

#define FT_KIND_OR_KIRBY(owner, index, copyIndex)                                                      \
    switch (kind) {                                                                                    \
    case owner:                                                                                        \
        return s_kindData[kind].data->extendParam[index];                                         \
    case Fighter_Kirby: {                                                                              \
        u32 slot = g_ftSlotManager->getKirbyBinId(owner);                                               \
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U); \
        return static_cast<ftKirbyBinData*>(address)->weaponData[copyIndex];                                   \
    }                                                                                                  \
    default:                                                                                           \
        return NULL;                                                                                   \
    }

void* ftCommonDataAccesser::getWeaponData7(ftKind kind, bool* resourceGroup) const
{
    FT_KIND_OR_KIRBY(Fighter_Mario, 6, 0)
}

void* ftCommonDataAccesser::getWeaponData8(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[5];
}

void* ftCommonDataAccesser::getWeaponData9(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[7];
}

template <>
const wnMarioPumpWaterData* ftCommonDataAccesser::getWeaponData<wnMarioPumpWaterData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnMarioPumpWaterData*>(s_kindData[kind].data->extendParam[8]);
}

void* ftCommonDataAccesser::getWeaponData11(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[9];
}

float* ftCommonDataAccesser::getLinkBowParam(int kind) const
{
    switch (kind) {
    case Fighter_Link:
        return static_cast<float*>(s_kindData[Fighter_Link].data->extendParam[0]);
    case Fighter_Kirby:
        return static_cast<float*>(s_kindData[Fighter_Kirby].data->extendParam[33]);
    default:
        return NULL;
    }
}

template <>
const wnLinkBowData* ftCommonDataAccesser::getWeaponData<wnLinkBowData>(int kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Link);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<const wnLinkBowData*>(static_cast<ftKirbyBinData*>(address)->weaponData[0]);
    }
    switch (kind) {
    case Fighter_Link:
    return static_cast<const wnLinkBowData*>(s_kindData[Fighter_Link].data->extendParam[13]);
    default:
        return NULL;
    }
}

template <>
const wnLinkBowArrowData* ftCommonDataAccesser::getWeaponData<wnLinkBowArrowData>(int kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Link);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<const wnLinkBowArrowData*>(static_cast<ftKirbyBinData*>(address)->weaponData[1]);
    }
    switch (kind) {
    case Fighter_Link:
    return static_cast<const wnLinkBowArrowData*>(s_kindData[Fighter_Link].data->extendParam[15]);
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData14(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Link].data->extendParam[11];
}

void* ftCommonDataAccesser::getWeaponData15(ftKind kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Link:
        return s_kindData[Fighter_Link].data->extendParam[16];
    default:
        return NULL;
    }
}

template <>
const wnSnakeMineData* ftCommonDataAccesser::getWeaponData<wnSnakeMineData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeMineData*>(s_kindData[Fighter_Snake].data->extendParam[5]);
}

template <>
const wnSnakeTrenchMortarData* ftCommonDataAccesser::getWeaponData<wnSnakeTrenchMortarData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeTrenchMortarData*>(s_kindData[Fighter_Snake].data->extendParam[6]);
}

void* ftCommonDataAccesser::getWeaponData18(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Snake].data->extendParam[7];
}

template <>
const wnSnakeRpg7Data* ftCommonDataAccesser::getWeaponData<wnSnakeRpg7Data>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeRpg7Data*>(s_kindData[Fighter_Snake].data->extendParam[8]);
}

template <>
const wnSnakeCypherData* ftCommonDataAccesser::getWeaponData<wnSnakeCypherData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeCypherData*>(s_kindData[Fighter_Snake].data->extendParam[9]);
}

template <>
const wnSnakeC4Data* ftCommonDataAccesser::getWeaponData<wnSnakeC4Data>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeC4Data*>(s_kindData[Fighter_Snake].data->extendParam[10]);
}

template <>
const wnSnakeC4SwitchData* ftCommonDataAccesser::getWeaponData<wnSnakeC4SwitchData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeC4SwitchData*>(s_kindData[Fighter_Snake].data->extendParam[11]);
}

template <>
const wnSnakeNikitaData* ftCommonDataAccesser::getWeaponData<wnSnakeNikitaData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeNikitaData*>(s_kindData[Fighter_Snake].data->extendParam[12]);
}

void* ftCommonDataAccesser::getWeaponData24(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Snake].data->extendParam[13];
}

template <>
const wnSnakeLadderData* ftCommonDataAccesser::getWeaponData<wnSnakeLadderData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeLadderData*>(s_kindData[Fighter_Snake].data->extendParam[14]);
}

template <>
const wnSnakeRgb6Data* ftCommonDataAccesser::getWeaponData<wnSnakeRgb6Data>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeRgb6Data*>(s_kindData[Fighter_Snake].data->extendParam[15]);
}

template <>
const wnSnakeRgb6SightData* ftCommonDataAccesser::getWeaponData<wnSnakeRgb6SightData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeRgb6SightData*>(s_kindData[Fighter_Snake].data->extendParam[16]);
}

template <>
const wnSnakeRgb6ClipData* ftCommonDataAccesser::getWeaponData<wnSnakeRgb6ClipData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeRgb6ClipData*>(s_kindData[Fighter_Snake].data->extendParam[17]);
}

template <>
const wnSnakeRgb6BulletData* ftCommonDataAccesser::getWeaponData<wnSnakeRgb6BulletData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSnakeRgb6BulletData*>(s_kindData[Fighter_Snake].data->extendParam[18]);
}

void* ftCommonDataAccesser::getWeaponData30(ftKind kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Pikachu);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[0];
    }
    return s_kindData[Fighter_Pikachu].data->extendParam[5];
}

void* ftCommonDataAccesser::getWeaponData31(ftKind kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Pikachu);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[1];
    }
    return s_kindData[Fighter_Pikachu].data->extendParam[6];
}

void* ftCommonDataAccesser::getPikachuThunderData() const
{
    return s_kindData[Fighter_Pikachu].data->extendParam[7];
}

void* ftCommonDataAccesser::getWeaponData32(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Pikachu].data->extendParam[7];
}

template <>
const wnPikachuCloudData* ftCommonDataAccesser::getWeaponData<wnPikachuCloudData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnPikachuCloudData*>(s_kindData[Fighter_Pikachu].data->extendParam[8]);
}

template <>
const wnPikachuVortexData* ftCommonDataAccesser::getWeaponData<wnPikachuVortexData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnPikachuVortexData*>(s_kindData[Fighter_Pikachu].data->extendParam[9]);
}

struct wnPokeLizardonBreathData;
template <>
const wnPokeLizardonBreathData* ftCommonDataAccesser::getWeaponData<wnPokeLizardonBreathData>(int kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_PokeLizardon:
        return static_cast<const wnPokeLizardonBreathData*>(s_kindData[Fighter_PokeLizardon].data->extendParam[5]);
    case Fighter_Kirby:
        return static_cast<const wnPokeLizardonBreathData*>(s_kindData[Fighter_Kirby].data->extendParam[53]);
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getPokeLizardonBreathParam(ftKind kind) const
{
    switch (kind) {
    case Fighter_PokeLizardon:
        return s_kindData[Fighter_PokeLizardon].data->extendParam[1];
    case Fighter_Kirby:
        return s_kindData[Fighter_Kirby].data->extendParam[12];
    default:
        return NULL;
    }
}

template <>
const wnPokeLizardonRockData* ftCommonDataAccesser::getWeaponData<wnPokeLizardonRockData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnPokeLizardonRockData*>(s_kindData[Fighter_PokeLizardon].data->extendParam[6]);
}

template <>
const wnPokeLizardonRockStoneData* ftCommonDataAccesser::getWeaponData<wnPokeLizardonRockStoneData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnPokeLizardonRockStoneData*>(s_kindData[Fighter_PokeLizardon].data->extendParam[7]);
}

void* ftCommonDataAccesser::getWeaponData38(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_PokeFushigisou].data->extendParam[4];
}

template <>
const wnPokeFushigisouSeedData* ftCommonDataAccesser::getWeaponData<wnPokeFushigisouSeedData>(int kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_PokeFushigisou:
        return static_cast<const wnPokeFushigisouSeedData*>(s_kindData[Fighter_PokeFushigisou].data->extendParam[5]);
    case Fighter_Kirby:
        return static_cast<const wnPokeFushigisouSeedData*>(s_kindData[Fighter_Kirby].data->extendParam[54]);
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData40(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_PokeFushigisou].data->extendParam[6];
}

template <>
const wnPokeZenigameWaterData* ftCommonDataAccesser::getWeaponData<wnPokeZenigameWaterData>(int kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_PokeZenigame:
        return static_cast<const wnPokeZenigameWaterData*>(s_kindData[Fighter_PokeZenigame].data->extendParam[5]);
    case Fighter_Kirby:
        return static_cast<const wnPokeZenigameWaterData*>(s_kindData[Fighter_Kirby].data->extendParam[55]);
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData42(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_PokeTrainer].data->extendParam[4];
}

void* ftCommonDataAccesser::getWeaponData43(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_PokeTrainer].data->extendParam[5];
}

template <>
const wnZeldaDeinData* ftCommonDataAccesser::getWeaponData<wnZeldaDeinData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnZeldaDeinData*>(s_kindData[Fighter_Zelda].data->extendParam[6]);
}

template <>
const wnZeldaDeinSData* ftCommonDataAccesser::getWeaponData<wnZeldaDeinSData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnZeldaDeinSData*>(s_kindData[Fighter_Zelda].data->extendParam[7]);
}

template <>
const wnZeldaLightingBowData* ftCommonDataAccesser::getWeaponData<wnZeldaLightingBowData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnZeldaLightingBowData*>(s_kindData[Fighter_Zelda].data->extendParam[8]);
}

template <>
const wnZeldaLightingBowArrowData* ftCommonDataAccesser::getWeaponData<wnZeldaLightingBowArrowData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnZeldaLightingBowArrowData*>(s_kindData[Fighter_Zelda].data->extendParam[9]);
}

void* ftCommonDataAccesser::getWeaponData48(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Fox, 8, 0)
}

void* ftCommonDataAccesser::getWeaponData49(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Fox, 9, 1)
}

template <>
const wnFoxIllusionData* ftCommonDataAccesser::getWeaponData<wnFoxIllusionData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnFoxIllusionData*>(s_kindData[Fighter_Fox].data->extendParam[10]);
}

void* ftCommonDataAccesser::getWeaponData51(ftKind kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Fox:
        return s_kindData[Fighter_Fox].data->extendParam[11];
    case Fighter_Falco:
        return s_kindData[Fighter_Falco].data->extendParam[9];
    case Fighter_Wolf:
        return s_kindData[Fighter_Wolf].data->extendParam[11];
    default:
        return NULL;
    }
}

template <>
const wnFoxLandMasterShellData* ftCommonDataAccesser::getWeaponData<wnFoxLandMasterShellData>(int kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Fox:
        return static_cast<const wnFoxLandMasterShellData*>(s_kindData[Fighter_Fox].data->extendParam[12]);
    case Fighter_Falco:
        return static_cast<const wnFoxLandMasterShellData*>(s_kindData[Fighter_Falco].data->extendParam[10]);
    case Fighter_Wolf:
        return static_cast<const wnFoxLandMasterShellData*>(s_kindData[Fighter_Wolf].data->extendParam[12]);
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData53(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Falco, 6, 0)
}

void* ftCommonDataAccesser::getWeaponData54(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Falco, 7, 1)
}

template <>
const wnFalcoIllusionData* ftCommonDataAccesser::getWeaponData<wnFalcoIllusionData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnFalcoIllusionData*>(s_kindData[Fighter_Falco].data->extendParam[8]);
}

void* ftCommonDataAccesser::getWeaponData56(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Wolf, 8, 0)
}

void* ftCommonDataAccesser::getWeaponData57(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Wolf, 9, 1)
}

template <>
const wnWolfIllusionData* ftCommonDataAccesser::getWeaponData<wnWolfIllusionData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnWolfIllusionData*>(s_kindData[Fighter_Wolf].data->extendParam[10]);
}

void* ftRobotArticleDataAccesser::getGyroData(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Robot].data->extendParam[6];
}

void* ftRobotArticleDataAccesser::getBeamData(ftKind kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Robot:
        return s_kindData[Fighter_Robot].data->extendParam[8];
    case Fighter_Kirby: {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Robot);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[0];
    }
    default:
        return NULL;
    }
}

void* ftRobotArticleDataAccesser::getGyroHolderData(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Robot].data->extendParam[10];
}

void* ftRobotArticleDataAccesser::getFinalBeamData(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Robot].data->extendParam[12];
}

template <>
const wnDededeStarData* ftCommonDataAccesser::getWeaponData<wnDededeStarData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDededeStarData*>(s_kindData[Fighter_Dedede].data->extendParam[8]);
}

template <>
const wnDededeJethammerData* ftCommonDataAccesser::getWeaponData<wnDededeJethammerData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDededeJethammerData*>(s_kindData[Fighter_Dedede].data->extendParam[10]);
}

template <>
const wnDededeWaddledooBeamData* ftCommonDataAccesser::getWeaponData<wnDededeWaddledooBeamData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDededeWaddledooBeamData*>(s_kindData[Fighter_Dedede].data->extendParam[6]);
}

void* ftCommonDataAccesser::getWeaponData66(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Dedede, 12, 0)
}

template <>
const wnDededeFollowerData* ftCommonDataAccesser::getWeaponData<wnDededeFollowerData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDededeFollowerData*>(s_kindData[Fighter_Dedede].data->extendParam[14]);
}

void* ftCommonDataAccesser::getWeaponData68(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Diddy, 6, 0)
}

template <>
const wnDiddyBarrelData* ftCommonDataAccesser::getWeaponData<wnDiddyBarrelData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDiddyBarrelData*>(s_kindData[Fighter_Diddy].data->extendParam[8]);
}

template <>
const wnDiddyPeanutsData* ftCommonDataAccesser::getWeaponData<wnDiddyPeanutsData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDiddyPeanutsData*>(s_kindData[Fighter_Diddy].data->extendParam[10]);
}

template <>
const wnDiddyExplosionData* ftCommonDataAccesser::getWeaponData<wnDiddyExplosionData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDiddyExplosionData*>(s_kindData[Fighter_Diddy].data->extendParam[12]);
}

template <>
const wnIkeSwordData* ftCommonDataAccesser::getWeaponData<wnIkeSwordData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnIkeSwordData*>(s_kindData[Fighter_Ike].data->extendParam[7]);
}

void* ftCommonDataAccesser::getWeaponData73(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Yoshi].data->extendParam[5];
}

template <>
const wnYoshiTamagoData* ftCommonDataAccesser::getWeaponData<wnYoshiTamagoData>(int kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Yoshi:
        return static_cast<const wnYoshiTamagoData*>(s_kindData[Fighter_Yoshi].data->extendParam[6]);
    case Fighter_Kirby: {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Yoshi);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<const wnYoshiTamagoData*>(static_cast<ftKirbyBinData*>(address)->weaponData[0]);
    }
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData75(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Yoshi].data->extendParam[7];
}

void* ftCommonDataAccesser::getWeaponData76(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Yoshi].data->extendParam[8];
}

void* ftCommonDataAccesser::getWeaponData77(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Yoshi].data->extendParam[9];
}

template <>
const wnPikminPikminData* ftCommonDataAccesser::getWeaponData<wnPikminPikminData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnPikminPikminData*>(s_kindData[Fighter_Pikmin].data->extendParam[10]);
}

template <>
const wnPikminDolfinData* ftCommonDataAccesser::getWeaponData<wnPikminDolfinData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnPikminDolfinData*>(s_kindData[Fighter_Pikmin].data->extendParam[11]);
}

template <>
const wnPikminChainData* ftCommonDataAccesser::getWeaponData<wnPikminChainData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnPikminChainData*>(s_kindData[Fighter_Pikmin].data->extendParam[12]);
}

template <>
const wnSZerosuitParalyzerData* ftCommonDataAccesser::getWeaponData<wnSZerosuitParalyzerData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSZerosuitParalyzerData*>(s_kindData[Fighter_SZeroSuit].data->extendParam[4]);
}

void* ftCommonDataAccesser::getWeaponData82(ftKind kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_SZeroSuit:
        return s_kindData[Fighter_SZeroSuit].data->extendParam[5];
    case Fighter_Kirby:
        return s_kindData[Fighter_Kirby].data->extendParam[59];
    default:
        return NULL;
    }
}

template <>
const wnSZerosuitWhipData* ftCommonDataAccesser::getWeaponData<wnSZerosuitWhipData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSZerosuitWhipData*>(s_kindData[Fighter_SZeroSuit].data->extendParam[6]);
}

void* ftCommonDataAccesser::getSZerosuitArmorData() const
{
    return s_kindData[Fighter_SZeroSuit].data->extendParam[7];
}

template <>
const wnSZerosuitArmorData* ftCommonDataAccesser::getWeaponData<wnSZerosuitArmorData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSZerosuitArmorData*>(s_kindData[Fighter_SZeroSuit].data->extendParam[7]);
}

template <>
const wnSheikNeedleData* ftCommonDataAccesser::getWeaponData<wnSheikNeedleData>(int kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Sheik:
        return static_cast<const wnSheikNeedleData*>(s_kindData[Fighter_Sheik].data->extendParam[5]);
    case Fighter_Kirby: {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Sheik);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<const wnSheikNeedleData*>(static_cast<ftKirbyBinData*>(address)->weaponData[0]);
    }
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData86(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_Sheik, 6, 1)
}

void* ftCommonDataAccesser::getWeaponData87(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Sheik].data->extendParam[7];
}

void* ftCommonDataAccesser::getWeaponData88(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Sheik].data->extendParam[8];
}

void* ftCommonDataAccesser::getWeaponData89(ftKind kind, bool* resourceGroup) const
{
    FT_KIND_OR_KIRBY(Fighter_Luigi, 6, 0)
}

void* ftCommonDataAccesser::getWeaponData90(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[7];
}

void* ftCommonDataAccesser::getWeaponData91(ftKind kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Lucas:
        return s_kindData[Fighter_Lucas].data->extendParam[7];
    case Fighter_Kirby: {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Lucas);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[0];
    }
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData92(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Lucas].data->extendParam[8];
}

void* ftCommonDataAccesser::getWeaponData93(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Lucas].data->extendParam[9];
}

void* ftCommonDataAccesser::getWeaponData94(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Lucas].data->extendParam[10];
}

void* ftCommonDataAccesser::getWeaponData95(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Lucas].data->extendParam[11];
}

void* ftCommonDataAccesser::getWeaponData96(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Lucas].data->extendParam[12];
}

void* ftCommonDataAccesser::getWeaponData97(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[11];
}

void* ftCommonDataAccesser::getWeaponData98(ftKind kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Peach);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[0];
    }
    return s_kindData[kind].data->extendParam[12];
}

void* ftCommonDataAccesser::getWeaponData99(ftKind kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Peach);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[1];
    }
    return s_kindData[kind].data->extendParam[13];
}

void* ftCommonDataAccesser::getWeaponData100(ftKind kind, bool* resourceGroup) const
{
    FT_KIND_OR_KIRBY(Fighter_Pit, 9, 0)
}

void* ftCommonDataAccesser::getWeaponData101(ftKind kind, bool* resourceGroup) const
{
    FT_KIND_OR_KIRBY(Fighter_Pit, 10, 1)
}

void* ftCommonDataAccesser::getWeaponData102(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[11];
}

void* ftCommonDataAccesser::getWeaponData103(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[12];
}

void* ftCommonDataAccesser::getWeaponData104(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[12];
}

void* ftCommonDataAccesser::getWeaponData105(ftKind kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Popo);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[0];
    }
    return s_kindData[kind].data->extendParam[13];
}

void* ftCommonDataAccesser::getWeaponData106(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[14];
}

void* ftCommonDataAccesser::getWeaponData107(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[15];
}

void* ftCommonDataAccesser::getWeaponData108(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[16];
}

void* ftCommonDataAccesser::getParamSamusChargeShot(ftKind kind) const
{
    switch (kind) {
    case Fighter_Samus:
        return s_kindData[Fighter_Samus].data->extendParam[0];
    case Fighter_Kirby:
        return s_kindData[Fighter_Kirby].data->extendParam[36];
    default:
    case Fighter_Yoshi:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData109(ftKind kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Samus);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[0];
    }
    return s_kindData[Fighter_Samus].data->extendParam[8];
}

void* ftCommonDataAccesser::getParamSamusSpecialLw(ftKind kind) const
{
    switch (kind) {
    case Fighter_Samus:
        return s_kindData[Fighter_Samus].data->extendParam[2];
    default:
        return NULL;
    }
}

template <>
const wnSamusBombData* ftCommonDataAccesser::getWeaponData<wnSamusBombData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSamusBombData*>(s_kindData[Fighter_Samus].data->extendParam[10]);
}

void* ftCommonDataAccesser::getParamSamusSpecialS(ftKind kind) const
{
    switch (kind) {
    case Fighter_Samus:
        return s_kindData[Fighter_Samus].data->extendParam[3];
    default:
        return NULL;
    }
}

template <>
const wnSamusMissileData* ftCommonDataAccesser::getWeaponData<wnSamusMissileData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSamusMissileData*>(s_kindData[Fighter_Samus].data->extendParam[12]);
}

template <>
const wnSamusSuperMissileData* ftCommonDataAccesser::getWeaponData<wnSamusSuperMissileData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSamusSuperMissileData*>(s_kindData[Fighter_Samus].data->extendParam[20]);
}

void* ftCommonDataAccesser::getParamSamusFinal(ftKind kind) const
{
    switch (kind) {
    case Fighter_Samus:
        return s_kindData[Fighter_Samus].data->extendParam[4];
    default:
        return NULL;
    }
}

template <>
const wnSamusLaserData* ftCommonDataAccesser::getWeaponData<wnSamusLaserData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSamusLaserData*>(s_kindData[Fighter_Samus].data->extendParam[14]);
}

template <>
const wnSamusLaser2Data* ftCommonDataAccesser::getWeaponData<wnSamusLaser2Data>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSamusLaser2Data*>(s_kindData[Fighter_Samus].data->extendParam[16]);
}

template <>
const wnSamusGunData* ftCommonDataAccesser::getWeaponData<wnSamusGunData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnSamusGunData*>(s_kindData[Fighter_Samus].data->extendParam[18]);
}

void* ftCommonDataAccesser::getWeaponData116(ftKind kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Samus:
        return s_kindData[Fighter_Samus].data->extendParam[21];
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData117(ftKind kind, bool* resourceGroup) const
{
    if (kind == Fighter_Wario) {
        return s_kindData[Fighter_Wario].data->extendParam[4];
    }
    return s_kindData[Fighter_WarioMan].data->extendParam[5];
}

void* ftCommonDataAccesser::getWeaponData118(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Wario].data->extendParam[5];
}

// The aura ball data: Kirby's copy reads it from Lucario's loaded archive, Lucario from his own data record.
template <>
const wnLucarioAuraBallData* ftCommonDataAccesser::getWeaponData<wnLucarioAuraBallData>(int kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Lucario);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<const wnLucarioAuraBallData*>(static_cast<ftKirbyBinData*>(address)->weaponData[0]);
    }
    return static_cast<const wnLucarioAuraBallData*>(s_kindData[Fighter_Lucario].data->extendParam[9]);
}

const ftLucarioAuraBallParam* ftCommonDataAccesser::getLucarioAuraBallParam(int kind) const
{
    switch (kind) {
    case Fighter_Lucario:
    default:
        return static_cast<const ftLucarioAuraBallParam*>(s_kindData[Fighter_Lucario].data->extendParam[0]);
    case Fighter_Kirby:
        return static_cast<const ftLucarioAuraBallParam*>(s_kindData[Fighter_Kirby].data->extendParam[35]);
    }
}

template <>
const wnLucarioQigongData* ftCommonDataAccesser::getWeaponData<wnLucarioQigongData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnLucarioQigongData*>(s_kindData[Fighter_Lucario].data->extendParam[10]);
}

void* ftCommonDataAccesser::getWeaponData121(ftKind kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_Ness:
        return s_kindData[Fighter_Ness].data->extendParam[7];
    case Fighter_Kirby: {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Ness);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<ftKirbyBinData*>(address)->weaponData[0];
    }
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData122(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Ness].data->extendParam[8];
}

void* ftCommonDataAccesser::getWeaponData123(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Ness].data->extendParam[9];
}

void* ftCommonDataAccesser::getWeaponData124(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Ness].data->extendParam[10];
}

void* ftCommonDataAccesser::getWeaponData125(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Ness].data->extendParam[11];
}

void* ftCommonDataAccesser::getWeaponData126(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Ness].data->extendParam[12];
}

void* ftCommonDataAccesser::getWeaponData127(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[Fighter_Ness].data->extendParam[13];
}

void* ftCommonDataAccesser::getWeaponData128(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[4];
}

void* ftCommonDataAccesser::getWeaponData129(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[6];
}

void* ftCommonDataAccesser::getWeaponData130(ftKind kind, bool* resourceGroup) const
{
    return s_kindData[kind].data->extendParam[7];
}

template <>
const wnKoopaBreathData* ftCommonDataAccesser::getWeaponData<wnKoopaBreathData>(int kind, bool*) const
{
    switch (kind) {
    case Fighter_Koopa:
        return static_cast<const wnKoopaBreathData*>(s_kindData[Fighter_Koopa].data->extendParam[4]);
    case Fighter_Kirby: {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_Koopa);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<const wnKoopaBreathData*>(static_cast<ftKirbyBinData*>(address)->weaponData[0]);
    }
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getKoopaBreathParam(ftKind kind) const
{
    switch (kind) {
    case Fighter_Koopa:
        return s_kindData[Fighter_Koopa].data->extendParam[0];
    case Fighter_Kirby:
        return s_kindData[Fighter_Kirby].data->extendParam[37];
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getWeaponData132(ftKind kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_GKoopa:
        return s_kindData[Fighter_GKoopa].data->extendParam[5];
    default:
        return NULL;
    }
}

void* ftCommonDataAccesser::getGKoopaBreathParam(ftKind kind) const
{
    switch (kind) {
    case Fighter_GKoopa:
        return s_kindData[Fighter_GKoopa].data->extendParam[1];
    default:
        return NULL;
    }
}

template <>
const wnDonkeyBarrelCongaData* ftCommonDataAccesser::getWeaponData<wnDonkeyBarrelCongaData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDonkeyBarrelCongaData*>(s_kindData[Fighter_Donkey].data->extendParam[5]);
}

template <>
const wnDonkeySoundEffectData* ftCommonDataAccesser::getWeaponData<wnDonkeySoundEffectData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnDonkeySoundEffectData*>(s_kindData[Fighter_Donkey].data->extendParam[6]);
}

void* ftCommonDataAccesser::getWeaponData135(ftKind kind, bool* resourceGroup) const
{
    FT_OWNER_OR_KIRBY(Fighter_GameWatch, 6, 0)
}

template <>
const wnGameWatchRescueData* ftCommonDataAccesser::getWeaponData<wnGameWatchRescueData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnGameWatchRescueData*>(s_kindData[Fighter_GameWatch].data->extendParam[7]);
}

template <>
const wnGameWatchParachuteData* ftCommonDataAccesser::getWeaponData<wnGameWatchParachuteData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnGameWatchParachuteData*>(s_kindData[Fighter_GameWatch].data->extendParam[8]);
}

template <>
const wnGameWatchPanelData* ftCommonDataAccesser::getWeaponData<wnGameWatchPanelData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnGameWatchPanelData*>(s_kindData[Fighter_GameWatch].data->extendParam[9]);
}

template <>
const wnGameWatchOilData* ftCommonDataAccesser::getWeaponData<wnGameWatchOilData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnGameWatchOilData*>(s_kindData[Fighter_GameWatch].data->extendParam[10]);
}

template <>
const wnGameWatchOctopusData* ftCommonDataAccesser::getWeaponData<wnGameWatchOctopusData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnGameWatchOctopusData*>(s_kindData[Fighter_GameWatch].data->extendParam[11]);
}

const wnGameWatchNormalWeaponData* ftCommonDataAccesser::getGameWatchNormalWeaponData() const
{
    return static_cast<const wnGameWatchNormalWeaponData*>(s_kindData[Fighter_GameWatch].data->extendParam[12]);
}

template <>
const wnGameWatchNormalWeaponData* ftCommonDataAccesser::getWeaponData<wnGameWatchNormalWeaponData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnGameWatchNormalWeaponData*>(s_kindData[Fighter_GameWatch].data->extendParam[12]);
}

void* ftCommonDataAccesser::getGanonBeastData() const
{
    return s_kindData[Fighter_Ganon].data->extendParam[4];
}

template <>
const wnGanonBeastData* ftCommonDataAccesser::getWeaponData<wnGanonBeastData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnGanonBeastData*>(s_kindData[Fighter_Ganon].data->extendParam[4]);
}

float* ftCommonDataAccesser::getToonLinkBowParam(int kind) const
{
    switch (kind) {
    case Fighter_ToonLink:
        return static_cast<float*>(s_kindData[Fighter_ToonLink].data->extendParam[0]);
    case Fighter_Kirby:
        return static_cast<float*>(s_kindData[Fighter_Kirby].data->extendParam[34]);
    default:
        return NULL;
    }
}

template <>
const wnToonLinkBowData* ftCommonDataAccesser::getWeaponData<wnToonLinkBowData>(int kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_ToonLink);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<const wnToonLinkBowData*>(static_cast<ftKirbyBinData*>(address)->weaponData[0]);
    }
    switch (kind) {
    case Fighter_ToonLink:
    return static_cast<const wnToonLinkBowData*>(s_kindData[Fighter_ToonLink].data->extendParam[13]);
    default:
        return NULL;
    }
}

template <>
const wnToonLinkBowArrowData* ftCommonDataAccesser::getWeaponData<wnToonLinkBowArrowData>(int kind, bool* resourceGroup) const
{
    if (kind == Fighter_Kirby) {
        u32 slot = g_ftSlotManager->getKirbyBinId(Fighter_ToonLink);
        void* address = soArchiveDb::getManager(0)->getPublicAddress(slot, "data", 0U, 0U, -1U);
        return static_cast<const wnToonLinkBowArrowData*>(static_cast<ftKirbyBinData*>(address)->weaponData[1]);
    }
    switch (kind) {
    case Fighter_ToonLink:
    return static_cast<const wnToonLinkBowArrowData*>(s_kindData[Fighter_ToonLink].data->extendParam[15]);
    default:
        return NULL;
    }
}

template <>
const wnToonLinkBoomerangData* ftCommonDataAccesser::getWeaponData<wnToonLinkBoomerangData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnToonLinkBoomerangData*>(s_kindData[Fighter_ToonLink].data->extendParam[11]);
}

template <>
const wnToonLinkHookShotData* ftCommonDataAccesser::getWeaponData<wnToonLinkHookShotData>(int kind, bool* resourceGroup) const
{
    switch (kind) {
    case Fighter_ToonLink:
        return static_cast<const wnToonLinkHookShotData*>(s_kindData[Fighter_ToonLink].data->extendParam[16]);
    default:
        return NULL;
    }
}

template <>
const wnCaptainBlueFalconData* ftCommonDataAccesser::getWeaponData<wnCaptainBlueFalconData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnCaptainBlueFalconData*>(s_kindData[Fighter_Captain].data->extendParam[6]);
}

template <>
const wnCaptainFinalBgData* ftCommonDataAccesser::getWeaponData<wnCaptainFinalBgData>(int kind, bool* resourceGroup) const
{
    return static_cast<const wnCaptainFinalBgData*>(s_kindData[Fighter_Captain].data->extendParam[7]);
}

// The same layout as in wn_simple.cpp; the simple articles of the common data have no motions.
struct wnSimpleData {
    u8 unk0[0x38];
};
static wnSimpleData s_simpleData;

wnSimpleData* ftCommonDataAccesser::getSimpleData(ftKind kind, bool* resourceGroup) const
{
    return &s_simpleData;
}

// HYPOTHESIS: the collision data of the dummy fighter (only the layout is known).
struct wnDummyFighterShape {
    bool unk0;
    float unk4;
    float unk8;
    float unkC;
};
struct wnDummyFighterShapeGroup {
    wnDummyFighterShape* m_shapes;
    int unk4;
};
struct wnDummyFighterShapeSet {
    wnDummyFighterShapeGroup* m_groups;
    int m_count;
};

static wnDummyFighterShape s_dummyFighterShape = { true, 4.0f, 0.0f, 2.0f };
static wnDummyFighterShapeGroup s_dummyFighterShapeGroup = { &s_dummyFighterShape, 0 };
static wnDummyFighterShapeSet s_dummyFighterShapeSet = { &s_dummyFighterShapeGroup, 1 };

// The article static data block (see wnArticleStaticData in wn_module_accesser_build_data.cpp).
struct wnDummyFighterData {
    u32 m_resGroupNo;
    int unk4;
    int unk8;
    soStatusData* m_statusData;
    soMotionData* m_motionData;
    void* m_animCmdData[4];
    soVisibilityData* m_visibilityData;
    wnDummyFighterShapeSet* unk28;
    int unk2C;
    int unk30;
};

static const wnDummyFighterData s_dummyFighterData = {
    0xFFFF, -1, -1, NULL, NULL, { NULL, NULL, NULL, NULL }, NULL, &s_dummyFighterShapeSet, 0, 0
};

const wnDummyFighterData* ftCommonDataAccesser::getDummyFighterData() const
{
    return &s_dummyFighterData;
}

template <>
const wnDummyFighterData* ftCommonDataAccesser::getWeaponData<wnDummyFighterData>(int kind, bool* resourceGroup) const
{
    return &s_dummyFighterData;
}

inline ftCommonDataAccesser::~ftCommonDataAccesser() { }

#undef FT_OWNER_OR_KIRBY
#undef FT_KIND_OR_KIRBY
