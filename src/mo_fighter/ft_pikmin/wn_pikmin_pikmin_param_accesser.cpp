#define WN_EXTEND_PARAM_ACCESSER_NOINLINE
#define SO_ARRAY_CONTRACTIBLE_DTORS_NOINLINE
#define SO_NULLABLE_INLINE_CTOR
#include <wn/pikmin/wn_pikmin_pikmin.h>
#include <so/so_module_accesser.h>
#include <so/so_value_accesser.h>
#include <wn/pikmin/wn_pikmin_pikmin_work.h>

// The parameter accesser of the Pikmin article: its own unit after the article's kinetic transactor (the float pool
// restarts at getParamFloat).

wnPikminPikminParamAccesser::wnPikminPikminParamAccesser(const wnPikminPikminParam* param,
                                                         const wnPikminPikminParamParticular* particular) :
    wnExtendParamAccesser<3999, 65, 23999, 11, 0, 0>(0x43), m_particular(particular, 5) {
    m_floats[0] = &param->unk0;
    m_floats[1] = &param->unk4;
    m_floats[2] = &param->unk8;
    m_floats[3] = &param->unkC;
    m_floats[4] = &param->unk10;
    m_floats[5] = &param->unk14;
    m_floats[6] = &param->bloomFrame1;
    m_floats[7] = &param->bloomFrame2;
    m_floats[8] = &param->unk28;
    m_floats[9] = &param->unk2C;
    m_floats[10] = &param->unk30;
    m_floats[11] = &param->unk34;
    m_floats[12] = &param->unk38;
    m_floats[13] = &param->unk40;
    m_floats[14] = &param->unk44;
    m_floats[15] = &param->unk48;
    m_floats[16] = &param->unk4C;
    m_floats[17] = &param->unk50;
    m_floats[18] = &param->unk54;
    m_floats[19] = &param->unk58;
    m_floats[20] = &param->unk5C;
    m_floats[21] = &param->unk60;
    m_floats[22] = &param->unk64;
    m_floats[23] = &param->unk68;
    m_floats[24] = &param->unk6C;
    m_floats[25] = &param->unk7C;
    m_floats[26] = &param->unk80;
    m_floats[27] = &param->unk88;
    m_floats[28] = &param->unk90;
    m_floats[29] = &param->unk94;
    m_floats[30] = &param->unk98;
    m_floats[31] = &param->unk9C;
    m_floats[32] = &param->unkA0;
    m_floats[33] = &param->unkA4;
    m_floats[34] = &param->unkA8;
    m_floats[35] = &param->unkAC;
    m_floats[36] = &param->unkB0;
    m_ints[0] = &param->unk18;
    m_ints[1] = &param->unk1C;
    m_ints[2] = &param->unk3C;
    m_ints[3] = &param->unk70;
    m_ints[4] = &param->unk74;
    m_ints[5] = &param->unk78;
    m_ints[6] = &param->unk84;
    m_ints[7] = &param->unk8C;
}

float wnPikminPikminParamAccesser::getParamFloat(soModuleAccesser* acc, s32 id, s32 index) {
    float result;
    if (id < 0xFC5) {
        result = wnExtendParamAccesser<3999, 65, 23999, 11, 0, 0>::getParamFloat(acc, id, index);
    } else {
        u32 variation = acc->getWorkManageModule().getInt(Work_Int_Variation);
        switch (id) {
        case 0xFC6:
            result = m_particular.at(variation).unk4;
            break;
        case 0xFC7:
            result = m_particular.at(variation).unk8;
            break;
        case 0xFC8:
            result = m_particular.at(variation).unkC;
            break;
        case 0xFC9:
            result = m_particular.at(variation).unk10;
            break;
        case 0xFCA:
            result = m_particular.at(variation).unk14;
            break;
        case 0xFCB:
            result = m_particular.at(variation).unk18;
            break;
        case 0xFCC:
            result = m_particular.at(variation).unk1C;
            break;
        case 0xFCD:
            result = m_particular.at(variation).unk20;
            break;
        case 0xFCE:
            result = m_particular.at(variation).unk24;
            break;
        case 0xFCF:
            result = m_particular.at(variation).unk28;
            break;
        case 0xFD0:
            result = m_particular.at(variation).unk2C;
            break;
        case 0xFD1:
            result = m_particular.at(variation).unk30;
            break;
        case 0xFD2:
            result = m_particular.at(variation).unk34;
            break;
        case 0xFD3:
            result = m_particular.at(variation).unk38;
            break;
        case 0xFD4:
            result = m_particular.at(variation).unk3C;
            break;
        case 0xFD5:
            result = m_particular.at(variation).unk40;
            break;
        case 0xFD6:
            result = m_particular.at(variation).unk44;
            break;
        case 0xFD7:
            result = m_particular.at(variation).unk48;
            break;
        case 0xFD8:
            result = m_particular.at(variation).unk50;
            break;
        case 0xFD9:
            result = m_particular.at(variation).unk54;
            break;
        case 0xFDA:
            result = m_particular.at(variation).unk58;
            break;
        case 0xFDB:
            result = m_particular.at(variation).unk5C;
            break;
        case 0xFDC:
            result = m_particular.at(variation).unk60;
            break;
        case 0xFDD:
            result = m_particular.at(variation).unk64;
            break;
        case 0xFDE:
            result = m_particular.at(variation).unk68;
            break;
        case 0xFDF:
            result = m_particular.at(variation).unk6C;
            break;
        case 0xFE0:
            result = m_particular.at(variation).unk70;
            break;
        default:
            result = 0.0f;
            break;
        }
    }
    return result;
}

s32 wnPikminPikminParamAccesser::getParamInt(soModuleAccesser* acc, s32 id, s32 index) {
    s32 result;
    if (id < 0x5DC8) {
        result = wnExtendParamAccesser<3999, 65, 23999, 11, 0, 0>::getParamInt(acc, id, index);
    } else {
        u32 variation = acc->getWorkManageModule().getInt(Work_Int_Variation);
        switch (id) {
        case 0x5DC9:
            result = m_particular.at(variation).unk0;
            break;
        case 0x5DCA:
            result = m_particular.at(variation).unk4C;
            break;
        default:
            result = 0;
            break;
        }
    }
    return result;
}
