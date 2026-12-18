#pragma once
#include <types.h>

// HYPOTHESIS: the common prefix of the static article data of R.O.B.'s articles.
struct wnRobotArticleData {
    s32 m_resGroupNo; // 0x00, read as a u8
    u8 unk4[0x30];
    const void* m_param; // 0x34
};
