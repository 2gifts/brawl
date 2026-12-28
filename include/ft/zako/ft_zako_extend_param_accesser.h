#pragma once

#include <ft/ft_common_data_accesser.h>
#include <ft/ft_entry.h>
#include <ft/ft_extend_param_accesser.h>
#include <types.h>

struct ftZakoExtendParamClass1 {
    float unk0;
};

// The Zako fighters' part of ftData: what the extendParam[] slots of their data point to.
struct ftZakoExtendParams {
    const ftZakoExtendParamClass1* group1;
};

// One accesser per Zako fighter; they only differ in the fighter kind. Each unit defines only its own.
#define FT_ZAKO_EXTEND_PARAM_ACCESSER(NAME, KIND)                                                          \
    class ftZako##NAME##ExtendParamAccesser : public ftExtendParamAccesserEx<3999, 1, 23999, 0> {          \
    public:                                                                                                \
        ftZako##NAME##ExtendParamAccesser() : ftExtendParamAccesserEx(KIND) { }                            \
        virtual ~ftZako##NAME##ExtendParamAccesser() { }                                                   \
        virtual void setup(const u8* extData) {                                                            \
            ftExtendParamAccesserEx::setup(extData);                                                       \
            const ftZakoExtendParams& params = *reinterpret_cast<const ftZakoExtendParams*>(               \
                reinterpret_cast<const ftData*>(extData)->extendParam);                                    \
            for (s32 i = 0; i < NumVariations; i++) {                                                      \
                m_floats[i][0] = &params.group1->unk0;                                                     \
            }                                                                                              \
        }                                                                                                  \
    };
