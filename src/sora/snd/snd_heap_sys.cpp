#include <snd/snd_system.h>
#include <gf/gf_heap_manager.h>
#include <types.h>

// Heap 11 is only created on demand, so it is the one destroyed under a check.
sndHeapSys::~sndHeapSys() {
    m_heapArr[0].Destroy();
    gfHeapManager::free(m_heapAddresses[0]);
    m_heapArr[1].Destroy();
    gfHeapManager::free(m_heapAddresses[1]);
    m_heapArr[2].Destroy();
    gfHeapManager::free(m_heapAddresses[2]);
    if (m_heapAddresses[11] != NULL) {
        m_heapArr[11].Destroy();
        gfHeapManager::free(m_heapAddresses[11]);
    }
    m_heapArr[7].Destroy();
    gfHeapManager::free(m_heapAddresses[7]);
    for (u32 i = 0; i < 4; i++) {
        m_heapArr[i + 3].Destroy();
        gfHeapManager::free(m_heapAddresses[i + 3]);
    }
    for (u32 i = 8; i <= 10; i++) {
        m_heapArr[i].Destroy();
        gfHeapManager::free(m_heapAddresses[i]);
    }
}

nw4r::snd::SoundMemoryAllocatable* sndHeapSys::getHeapP(s32 slot) {
    return &m_heapArr[slot];
}

void sndHeapSys::saveState(SndGroupID groupId, s32 slot) {
    m_heapArr[slot].SaveState();
}

s32 sndHeapSys::isLoaded(SndGroupID groupId) {
    for (u32 i = 0; i < 30; i++) {
        sndHeapGroup* group = (i < 30) ? &m_groups[i] : NULL;
        if (group != NULL && group->m_isLoaded != 0 && group->m_groupId == groupId) {
            return 1;
        }
    }
    return 0;
}

// The first of the levels 3 to 6 that no loaded group uses; 0x1C when all are taken.
int sndHeapSys::findFreeLevel() {
    int result;
    for (int level = 3; (u32)level <= 6; level++) {
        result = level;
        for (u32 i = 0; i < 30; i++) {
            bool used = false;
            sndHeapGroup* group = &m_groups[i];
            if (group->m_isLoaded != 0 && group->m_level == level) {
                used = true;
            }
            if (used) {
                result = 0x1C;
                break;
            }
        }
        if (result != 0x1C) {
            break;
        }
    }
    return result;
}
