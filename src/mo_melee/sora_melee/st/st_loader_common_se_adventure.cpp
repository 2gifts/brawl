#include <st/loader/st_loader_stage_se.h>
#include <types.h>

stLoaderCommonSeAdventure::stLoaderCommonSeAdventure() {
    m_heapLevel = 0x17;
}

stLoaderCommonSeAdventure::~stLoaderCommonSeAdventure() { }

int stLoaderCommonSeAdventure::buildSoundGroup() {
    return 0xD9;
}
