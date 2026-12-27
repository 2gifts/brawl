#include <gm/gm_global.h>
#include <st/loader/st_loader_stage_se.h>
#include <types.h>

// A stage id (or the upper bytes of one) and the sound group of the stages with that id.
struct stLoaderSeGroupEntry {
    u32 m_stageId;
    int m_groupId; // -1: none
};

// The Subspace Emissary stages. An id with a zero lower half stands for the whole area.
static const stLoaderSeGroupEntry sAdventureGroups[] = {
    {0x01000000, 0xDA}, {0x03000000, 0xDB}, {0x03010000, 0xDC}, {0x04000000, 0xDD},
    {0x04010000, 0xDE}, {0x04020000, 0xDF}, {0x05000000, 0xE0}, {0x05010000, 0xE1},
    {0x06000000, 0xE2}, {0x06010000, -1}, {0x07000000, 0xE3}, {0x08000000, -1},
    {0x08010000, 0xE4}, {0x08020000, 0xE5}, {0x09000000, 0xE6}, {0x09010000, -1},
    {0x09020000, 0xE7}, {0x0A000000, 0xE8}, {0x0A010000, 0xE9}, {0x0A020000, 0xEA},
    {0x0C000000, 0xEB}, {0x0C010000, -1}, {0x0E000000, 0xEC}, {0x0E010000, 0xED},
    {0x10000100, -1}, {0x10000200, -1}, {0x10010000, -1}, {0x10020000, 0xEE},
    {0x10030000, 0xEF}, {0x10040000, -1}, {0x12000000, 0xF0}, {0x12010000, -1},
    {0x14000000, 0xF1}, {0x16000000, 0xF2}, {0x16010000, -1}, {0x18000000, 0xF3},
    {0x18010000, -1}, {0x19000000, -1}, {0x1A000000, 0xF4}, {0x1B000000, 0xF5},
    {0x1B010000, 0xF6}, {0x1B020000, 0xF7}, {0x1C000000, 0xF8}, {0x1C010000, -1},
    {0x1C020000, 0xF9}, {0x1C030000, -1}, {0x1D000000, -1}, {0x1E000000, 0xFA},
    {0x1F000000, 0xFB}, {0x1F010000, 0xFC}, {0x20000000, 0xFD}, {0x20010000, 0xFD},
    {0x21000000, 0xFE}, {0x21010000, 0xFF}, {0x21020000, -1}, {0x22000000, 0x100},
    {0x23000000, 0x101}, {0x24000000, 0x102}, {0x25000000, 0x103}, {0x25010000, -1},
    {0x25020000, 0x104}, {0x25030000, 0x105}, {0x27000000, -1}, {0x28000000, 0x106},
    {0x28010000, -1}, {0x29000000, 0x107}, {0x2A010000, -1}, {0x5A000000, -1},
    {0x5A010000, -1}, {0x5A020000, -1}, {0x5B000000, -1}, {0x5C000000, -1},
    {0x5C010000, -1}, {0x5C020000, -1}, {0x5C030000, -1}, {0x5C040000, -1},
    {0x5C050000, -1}, {0x5C060000, -1}, {0x5C070000, -1}, {0x5C080000, -1},
    {0x5C090000, -1}, {0x5C0A0000, -1}, {0x5C0B0000, -1}, {0xFFFFFFFF, -1},
};

// The parts of area 0x2A00 (HYPOTHESIS: the Great Maze), compared without the lowest byte.
static const stLoaderSeGroupEntry sGreatMazeGroups[] = {
    {0x2A000000, -1}, {0x2A000100, 0xFC}, {0x2A000200, 0xFC}, {0x2A000300, -1},
    {0x2A000500, 0x108}, {0x2A000700, -1}, {0x2A000900, 0x109}, {0x2A000B00, 0x10A},
    {0x2A000D00, 0x10B}, {0x2A000F00, -1}, {0x2A001100, 0x10C}, {0x2A001300, 0x10D},
    {0x2A001500, 0x10E}, {0x2A001700, 0x10F}, {0x2A001900, 0x110}, {0x2A001B00, 0x111},
    {0x2A001D00, 0x112}, {0x2A001F00, 0x113}, {0x2A002100, 0x114}, {0x2A002300, 0xFC},
    {0x2A002500, 0x115}, {0x2A002900, 0xDC}, {0x2A002A00, -1}, {0x2A002B00, 0x101},
    {0x2A002C00, -1}, {0x2A002D00, 0x105}, {0x2A002E00, -1}, {0x2A002F00, -1},
    {0xFFFFFFFF, -1},
};

stLoaderStageSeAdventure::stLoaderStageSeAdventure() {
    m_heapLevel = 0x18;
}

stLoaderStageSeAdventure::~stLoaderStageSeAdventure() { }

int stLoaderStageSeAdventure::buildSoundGroup() {
    u32 stageId = g_GameGlobal->m_advData->unk624;
    u32 area = stageId & 0xFFFF0000;
    if (area == 0x2A000000) {
        u32 key = stageId & 0xFFFFFF00;
        for (int i = 0; sGreatMazeGroups[i].m_stageId != 0xFFFFFFFF; i++) {
            if (key == (sGreatMazeGroups[i].m_stageId & 0xFFFFFF00)) {
                return sGreatMazeGroups[i].m_groupId;
            }
        }
        return -1;
    }
    for (int i = 0; sAdventureGroups[i].m_stageId != 0xFFFFFFFF; i++) {
        if (area == (sAdventureGroups[i].m_stageId & 0xFFFF0000)) {
            if ((sAdventureGroups[i].m_stageId & 0xFFFF) == 0) {
                return sAdventureGroups[i].m_groupId;
            }
            if (stageId == sAdventureGroups[i].m_stageId) {
                return sAdventureGroups[i].m_groupId;
            }
        }
    }
    return -1;
}
