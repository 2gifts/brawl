#include <so/so_archive_db.h>
#include <string.h>
#include <types.h>

// utArchiveManager members of main.dol that symbols.txt has not named yet (sora.map names in the comments).
extern "C" {
// utArchiveManager::addNoManageArchive
u32 fn_8004570C(utArchiveManager* manager, void* data, int size, Heaps::HeapType heap);
// utArchiveManager::unload
void fn_80045E64(utArchiveManager* manager, u32 resourceId);
}

utArchiveManager* lbl_27_bss_120[3];
static u8 s_managerCount;
static soArchiveDb::Processer* s_processer;

bool soArchiveDb::create(u32 index, u32 size) {
    if (s_managerCount == 0) {
        memset(lbl_27_bss_120, 0, sizeof(lbl_27_bss_120));
    }
    if (lbl_27_bss_120[index] == nullptr) {
        if (s_processer == nullptr) {
            s_processer = new (Heaps::System) Processer("soArchiveProcesser");
        }
        lbl_27_bss_120[index] = new (Heaps::System) utArchiveManager(size);
        s_managerCount++;
    }
    return true;
}

void soArchiveDb::release(u32 index) {
    if (lbl_27_bss_120[index] != nullptr) {
        delete lbl_27_bss_120[index];
        lbl_27_bss_120[index] = nullptr;
        s_managerCount--;
        if (s_managerCount == 0 && s_processer != nullptr) {
            s_processer->exit();
            s_processer = nullptr;
        }
    }
}

utArchiveManager* soArchiveDb::getManager(u32 index) {
    return lbl_27_bss_120[index];
}

soArchiveItem::soArchiveItem(u32 index) {
    m_index = index;
    m_resourceId = 0xFFFF;
}

void soArchiveItem::init() {
    m_resourceId = 0xFFFF;
}

// HYPOTHESIS: an index-taking wrapper around utArchiveManager::reqLoad (no out-of-line copy exists).
static inline u32 reqLoadArchive(u32 index, const char* path, Heaps::HeapType heap, u32 mode, int offset, int size, u32 id, bool async) {
    return lbl_27_bss_120[index]->reqLoad(path, heap, mode, offset, size, id, &lbl_805A00C0, async);
}

// BYTES: keep the forwarded load arguments in their original registers.
#pragma push
#pragma opt_propagation off
void soArchiveItem::reqLoad(const char* path, Heaps::HeapType heap, u32 mode, int offset, int size, u32 id, bool async) {
    m_resourceId = reqLoadArchive(m_index, path, heap, mode, offset, size, id, async);
}
#pragma pop

void soArchiveItem::add(void* data, int size, Heaps::HeapType heap) {
    m_resourceId = fn_8004570C(lbl_27_bss_120[m_index], data, size, heap);
}

void soArchiveItem::resolve(u32 emCommonArcId) {
    lbl_27_bss_120[m_index]->resolveReference(m_resourceId, emCommonArcId, 0, 0, 0, 0);
}

void soArchiveItem::unload(int cancel) {
    if (m_resourceId != 0xFFFF) {
        if (cancel == 0) {
            fn_80045E64(lbl_27_bss_120[m_index], m_resourceId);
        } else {
            lbl_27_bss_120[m_index]->cancel(m_resourceId);
        }
        m_resourceId = 0xFFFF;
    }
}

bool soArchiveItem::isComp() const {
    return lbl_27_bss_120[m_index]->getLoadResult(m_resourceId, NULL) == 1;
}

bool soArchiveItem::isExistEffect() {
    return lbl_27_bss_120[m_index]->isExistEffect(m_resourceId);
}

nw4r::g3d::ResFileData* soArchiveItem::getResFile(ARCNodeType type, u32 p2, u32 p3, u32 p4) const {
    return lbl_27_bss_120[m_index]->getResFileFromId(m_resourceId, type, p2, p3, p4);
}

void* soArchiveItem::getData(ARCNodeType type, int fileIndex, int* size, int groupID, s32 archiveId) const {
    return lbl_27_bss_120[m_index]->getData(m_resourceId, type, fileIndex, size, groupID, archiveId);
}

void* soArchiveItem::getData(const char* nodeName) {
    return lbl_27_bss_120[m_index]->getPublicAddress(m_resourceId, nodeName, 0, 0, -1);
}

soArchiveDb::Processer::~Processer() { }

void soArchiveDb::Processer::processBegin() {
    int index = 0;
    utArchiveManager** manager = lbl_27_bss_120;
    do {
        if (*manager != nullptr) {
            (*manager)->process();
        }
        ++index;
        ++manager;
    } while (index < 3);
}
