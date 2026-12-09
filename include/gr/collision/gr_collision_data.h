#pragma once

// Local BrawlHeaders shadow: names the fields of grCollData::JointData that the joint constructor reads.

#include <StaticAssert.h>
#include <mt/mt_coll2d.h>
#include <mt/mt_vector.h>
#include <types.h>

class grCollData {
public:
    struct VtxData {
#ifdef GR_COLL_DATA_BUILD_FIELDS
        // HYPOTHESIS: a plain point where stGW builds the vertices (its array new runs no element constructors).
        Vec2fPlainBase m_pos;
#else
        Vec2f m_pos;
#endif
    };

    // Layout read by the grCollisionJoint constructor (same record as grCollConvJointData).
    struct JointData {
        u16 m_lineStart; // +0x00
        u16 m_lineLen; // +0x02
        u16 m_unk4;
        u16 m_unk6;
        u16 m_unk8;
        u16 m_unkA;
        u16 m_unkC;
        u16 m_unkE;
        u16 m_flags; // +0x10, HYPOTHESIS: bit 0 clear enables the joint; bits 1 and 2 are copied into the joint flags
        char _spacer12[2];
        clAABBox2D m_aabBox; // +0x14
        u16 m_vtxStart; // +0x24
        u16 m_vtxLen; // +0x26
        u16 m_unk28;
        u16 m_nodeIndex; // +0x2A
#ifdef GR_COLL_DATA_BUILD_FIELDS
        char m_mdlName[0x20]; // +0x2C HYPOTHESIS: the name of the model of the joint (stGW copies it there)
        char m_nodeName[0x20]; // +0x4C the name of the node (the same bytes as m_name)
#else
        char _spacer2C[0x20];
        const char m_name[0x20]; // +0x4C
#endif
    };
    static_assert(sizeof(JointData) == 0x6C, "Class is wrong size!");

    struct LineData {
        short m_pointX;
        short m_pointY;
#if defined(GR_COLL_DATA_BUILD_FIELDS)
        // HYPOTHESIS: the names, from how stGW builds the lines of its steps.
        s16 m_prevLine; // +0x04 (-1: none)
        s16 m_nextLine; // +0x06 (-1: none)
        s16 m_unk8; // +0x08
        s16 m_unkA; // +0x0A
        u16 m_flags; // +0x0C
        u16 m_kind; // +0x0E
#elif defined(SO_GROUND_MODULE_IMPL_DEFAULT_FLAGS)
        char _spacer[8];
        u16 m_flags; // HYPOTHESIS: default runtime line flags, copied by setGrCollisionFlagDefaultAll.
        char unkE[2];
#else
        char _spacer[12];
#endif
    };

    u16 m_vtxLen;
    u16 m_lineLen;
    u16 m_jointLen;
    u16 m_unk1;
    VtxData* m_vtxDatas;
    LineData* m_lineDatas;
    JointData* m_jointDatas;
    u8 unk14[0x14];

    const char* getJointNodeName(u32 nodeIndex);
};
static_assert(sizeof(grCollData) == 0x28, "Class is wrong size!");
