#define IP_INPUT_BUTTON_RAW
#define MT_VEC3F_IMPLICIT_ASSIGN // BYTES: this unit copies Vec3f as an aggregate (word moves), see mt_vector.h
#define WN_WEAPON_BUILDER
#define WN_ARTICLE_NATIVE_BUILDERS
#define WN_SHARED_ARRAYS_1
#define WN_ARTICLE_ANIMCMD_INT
#define FT_REL_LINK_EXTERN
#define MT_VEC2F_CTOR_NOINLINE
#define IP_NULL_STICK_ZERO_FIELDS
#define SO_ARRAY_CONTRACTIBLE_DTORS_NOINLINE
#define WN_EXTEND_PARAM_ACCESSER_NOINLINE
#define WN_BUILD_DATA_INLINE_DTOR // BYTES: this unit owns the weak copy of the build data destructor
#define WN_PARAM_ACCESSER_INLINE_DTOR
#define SO_PARAM_ACCESSER_DTOR_NEVER_INLINE // this unit owns the weak copy of the empty accesser base destructor
#define SO_NULLABLE_INLINE_CTOR // BYTES: the accesser constructor takes the inline body of soNullable(bool)
#include <wn/wn_module_accesser_builder.h>
#include <wn/dedede/wn_dedede_follower_param_accesser.h>
#include <so/so_module_accesser.h>

wnDededeFollowerParamAccesser::wnDededeFollowerParamAccesser(const wnParamDededeFollower* param,
                                                             const wnParamDededeFollowerCommon* common) :
    wnExtendParamAccesser<3999, 27, 23999, 16, 0, 0>(0x33), m_common(common, 3) {
    m_floats[0] = &param->unkC;
    m_floats[1] = &param->unk10;
    m_floats[2] = &param->unk14;
    m_floats[3] = &param->unk18;
    m_floats[4] = &param->unk24;
    m_floats[5] = &param->unk28;
    m_floats[6] = &param->unk30;
    m_floats[7] = &param->unk34;
    m_ints[0] = &param->unk0;
    m_ints[1] = &param->unk4;
    m_ints[2] = &param->unk8;
    m_ints[3] = &param->unk1C;
    m_ints[4] = &param->unk20;
    m_ints[5] = &param->unk2C;
}


float wnDededeFollowerParamAccesser::getParamFloat(soModuleAccesser* acc, s32 id, s32 index) {
    float result;
    if (id < 0xFA8) {
        result = wnExtendParamAccesser<3999, 27, 23999, 16, 0, 0>::getParamFloat(acc, id, index);
    } else {
        u32 variation = acc->getWorkManageModule().getInt(0x10000005);
        switch (id) {
        case 0xFA9:
            result = m_common.at(variation).unk0;
            break;
        case 0xFAA:
            result = m_common.at(variation).unk4;
            break;
        case 0xFAB:
            result = m_common.at(variation).unkC;
            break;
        case 0xFAC:
            result = m_common.at(variation).unk24;
            break;
        case 0xFAD:
            result = m_common.at(variation).unk28;
            break;
        case 0xFAE:
            result = m_common.at(variation).unk2C;
            break;
        case 0xFAF:
            result = m_common.at(variation).unk30;
            break;
        case 0xFB0:
            result = m_common.at(variation).unk34;
            break;
        case 0xFB1:
            result = m_common.at(variation).unk38;
            break;
        case 0xFB2:
            result = m_common.at(variation).unk3C;
            break;
        case 0xFB3:
            result = m_common.at(variation).unk40;
            break;
        case 0xFB4:
            result = m_common.at(variation).unk44;
            break;
        case 0xFB5:
            result = m_common.at(variation).unk48;
            break;
        case 0xFB6:
            result = m_common.at(variation).unk4C;
            break;
        case 0xFB7:
            result = m_common.at(variation).unk50;
            break;
        case 0xFB8:
            result = m_common.at(variation).unk54;
            break;
        case 0xFB9:
            result = m_common.at(variation).unk5C;
            break;
        case 0xFBA:
            result = m_common.at(variation).unk60;
            break;
        default:
            result = 0.0f;
            break;
        }
    }
    return result;
}

s32 wnDededeFollowerParamAccesser::getParamInt(soModuleAccesser* acc, s32 id, s32 index) {
    s32 result;
    if (id < 0x5DC6) {
        result = wnExtendParamAccesser<3999, 27, 23999, 16, 0, 0>::getParamInt(acc, id, index);
    } else {
        u32 variation = acc->getWorkManageModule().getInt(0x10000005);
        switch (id) {
        case 0x5DC7:
            result = m_common.at(variation).unk8;
            break;
        case 0x5DC8:
            result = m_common.at(variation).unk10;
            break;
        case 0x5DC9:
            result = m_common.at(variation).unk14;
            break;
        case 0x5DCA:
            result = m_common.at(variation).unk18;
            break;
        case 0x5DCB:
            result = m_common.at(variation).unk1C;
            break;
        case 0x5DCC:
            result = m_common.at(variation).unk20;
            break;
        case 0x5DCD:
            result = m_common.at(variation).unk58;
            break;
        case 0x5DCE:
            result = m_common.at(variation).unk64;
            break;
        case 0x5DCF:
            result = m_common.at(variation).unk68;
            break;
        default:
            result = 0;
            break;
        }
    }
    return result;
}
