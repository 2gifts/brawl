#pragma once

#include <types.h>

#if defined(FT_KIRBY_ARTICLE_POOLS) || defined(WN_SIMPLE_UNIT)
struct acAnimCmdConv;
// HYPOTHESIS: field names (the two tables go to the motion and the animation command modules).
struct wnSimpleData {
    u32 m_resGroupNo;                    // 0x00: only its low byte is used
    char _0x04[0xC];
    void* m_motionTable;                 // 0x10
    char _0x14[0x8];
    const acAnimCmdConv** m_animCmdTable; // 0x1C
    char _0x20[0x14];
    s32 m_motionNum;                     // 0x34: the entries of both tables
};
static_assert(sizeof(wnSimpleData) == 0x38, "wnSimpleData size");
#else
struct wnSimpleData;
#endif

// HYPOTHESIS: source descriptor spelling. Both constructor consumers read a
// kind/subkind pair through the first pointer and the heap module through the second.
struct wnSimpleKindInfo {
    s32 kind, subKind;
    wnSimpleKindInfo() { }
    wnSimpleKindInfo(s32 subKind) : kind(0), subKind(subKind) { }
};
struct wnSimpleConstructionInfo {
    const wnSimpleKindInfo* kindInfo;
    void* heapModule;
    wnSimpleConstructionInfo(const wnSimpleKindInfo& kind, void* heap) :
        kindInfo(&kind), heapModule(heap) { }
};
static_assert(sizeof(wnSimpleConstructionInfo) == 8, "Simple article construction descriptor");
