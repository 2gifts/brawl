#define FT_SLOT_UNIT
#define SO_ARRAY_VECTOR_NATIVE // the unit owns its array instances

#include <OS/OSError.h>
#include <ft/ft_kind_conversion.h>
#include <ft/ft_manager.h>
#include <ft/ft_slot.h>
#include <ft/ft_slot_manager.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <so/so_array.h>
#include <types.h>

extern "C" {
void fn_27_11CA3C(ftSlot* slot, gmCharacterKind kind, u8 costumeId, u8 instanceNo, u8 count, ftKind* kinds);
void fn_27_11CDDC(ftSlot* slot);
void fn_27_11D534(ftSlot* slot, u8 instanceNo);
void fn_27_11EF98(ftSlot* slot, const ftSlot* other);
void fn_27_11F4E0(ftSlot* slot, ftSlot* other);
void fn_27_11F698(ftSlot* slot, int slotNo, ftKind kind, int heapNo, int index);
void fn_27_11F8F0(ftSlot* slot, u32 mask, bool cancel);
// HYPOTHESIS: ftSlot::process (unnamed in sora_melee).
void fn_27_120304(ftSlot* slot);
int fn_27_1219B4(ftSlotManager* manager, gmCharacterKind kind, int heapNo);
void fn_27_11FD4C(ftSlot* slot, int type, ftKind kind, u32 colorNo, u32 resId, int slotNo);
bool fn_27_120DCC(ftSlot* slot);
int fn_27_12131C(ftSlotManager* manager, gmCharacterKind kind, u32 costumeId, int no, u32 flags, int slotNo, int start);
void fn_27_1220DC(ftSlotManager* manager, int slotNo, int kirbySlotNo, int type, ftKind kind, u32 colorNo, u32 resId);
}

static inline void clearInstance(ftSlot* slot, u8 no) {
    slot->m_instances[no].m_resIds[0] = 0xFFFF;
    slot->m_instances[no].m_resIds[1] = 0xFFFF;
    slot->m_instances[no].m_resIds[2] = 0xFFFF;
    for (u8 i = 0; i < 12; i++) {
        slot->m_instances[no].m_motionResIds[i] = 0xFFFF;
    }
    slot->m_instances[no].unk44 = 0xFFFF;
    slot->m_instances[no].unk48 = 0xFFFF;
    slot->m_instances[no].unk4C = 0xFFFF;
    slot->m_instances[no].unk50 = 0;
}

static inline void clearKirbyResource(ftSlot* slot, u8 no) {
    slot->m_kirbyResources[no].m_kind = (ftKind)-1;
    slot->m_kirbyResources[no].m_isCopySetup = false;
    slot->m_kirbyResources[no].m_flags = 0;
    slot->m_kirbyResources[no].m_state = -1;
    for (int i = 0; i < 4U; i++) {
        slot->m_kirbyResources[no].m_res[i].m_resId = 0xFFFF;
        slot->m_kirbyResources[no].m_res[i].unk4 = -1;
    }
}

static inline void clearKirbyHeaps(ftSlot* slot) {
    for (int i = 0; i < 3; i++) {
        slot->m_kirbyHeaps[i].m_pool = NULL;
        slot->m_kirbyHeaps[i].m_characterKind = Character_SelectNone;
        slot->m_kirbyHeaps[i].m_slotNo = -1;
        slot->m_kirbyHeaps[i].m_heapNo = -1;
    }
}

ftSlot::ftSlot() : unk4(0), unk158(0), unk159(0), unk15A(0), m_costumeId(0xFF), unk15C(0), unk15D(1), unk15E(1), unk15F(0), unk170(-1), m_slotNo(0), unk4D0(NULL) {
    for (u8 i = 0; i < 4; i++) {
        m_instances[i].m_flags = 0;
        clearInstance(this, i);
    }
    for (u8 i = 0; i < 8; i++) {
        clearKirbyResource(this, i);
    }
    clearKirbyHeaps(this);
    m_resources.clear();
    m_kirbyOrders.clear();
}

// An element, through the array's base class.
template <class T>
static inline T& getElement(soArray<T>& array, s32 index) {
    return array.at(index);
}

template <class T>
static inline const T& getElement(const soArray<T>& array, s32 index) {
    return array.at(index);
}

// HYPOTHESIS: never called and dropped by the compiler; erase comes out with the other used array functions because of it.
static void removeOrder(ftSlot* slot, int index) {
    slot->m_resources.erase(index);
}

// The Alloys (every one of them shares the slots from the fifth on).
static inline const bool isZako(const gmCharacterKind& kind) {
    bool result = false;
    if (kind >= Character_Zako_Boy && kind <= Character_Zako_Ball) {
        result = true;
    }
    return result;
}

void fn_27_11CA3C(ftSlot* slot, gmCharacterKind kind, u8 costumeId, u8 instanceNo, u8 count, ftKind* kinds) {
    slot->unk15D = 0;
    slot->unk15E = 1;
    slot->unk159 = 0;
    slot->unk4 = 0;
    slot->unk158 = count;
    slot->m_characterKind = kind;
    slot->m_costumeId = costumeId;
    slot->unk15A = instanceNo;
    slot->unk15F = 0;
    slot->unk15C = 0;
    slot->m_resources.clear();
    slot->m_kirbyOrders.clear();
    for (u8 i = 0; i < count; i++) {
        slot->m_instances[i].m_kind = kinds[i];
        clearInstance(slot, i);
        if (isZako(kind)) {
            slot->m_instances[i].unk50 |= 0x11;
        } else if (kinds[i] == Fighter_WarioMan) {
            slot->m_instances[i].unk50 |= 0x31;
        } else if (kinds[i] == Fighter_Wario) {
            slot->m_instances[i].unk50 |= 4;
        } else if (kinds[i] == Fighter_GKoopa) {
            slot->m_instances[i].unk50 |= 0x19;
        } else if (kinds[i] == Fighter_Koopa) {
            slot->m_instances[i].unk50 |= 0x88;
        } else if (kinds[i] == Fighter_PokeTrainer) {
            slot->m_instances[i].unk50 |= 0x10;
        } else if (kind == Character_PokeLizardon_Solo || kind == Character_PokeZenigame_Solo || kind == Character_PokeFushigisou_Solo) {
            slot->m_instances[i].unk50 |= 0x40;
        }
    }
    for (u8 i = 0; i < 8; i++) {
        clearKirbyResource(slot, i);
    }
    clearKirbyHeaps(slot);
    slot->unk4D0 = NULL;
    if (kind == Character_Kirby) {
        for (u8 i = 0; i < 3; i++) {
            slot->m_kirbyHeaps[i].m_pool = gfMemoryPool::create(gfHeapManager::getHeap(slot->m_resourceHeapType), 0x99000);
            slot->m_kirbyHeaps[i].m_pool->createMEMAllocator(slot->m_resourceHeapType, 0);
            gfHeapManager::registHeap(slot->m_kirbyHeaps[i].m_heapId, slot->m_kirbyHeaps[i].m_pool);
        }
    } else if (kind == Character_PokeLizardon_Trainer || kind == Character_PokeZenigame_Trainer || kind == Character_PokeFushigisou_Trainer) {
        slot->unk4D0 = gfMemoryPool::create(gfHeapManager::getHeap(slot->m_resourceHeapType), 0x19000);
        slot->unk4D0->createMEMAllocator(slot->m_resourceHeapType, 0);
        gfHeapManager::registHeap(slot->m_pokeTrainerInstanceHeap, slot->unk4D0);
    }
    slot->unk170 = fn_27_1219B4(g_ftSlotManager, kind, -1);
    slot->unk16C = slot->m_resourceHeapType;
    OSReport("#ftSlot init [%d Color:%d Kind:%d] \n", slot->m_slotNo, slot->m_costumeId, slot->m_characterKind);
}

static inline void releaseFlexHeap(ftSlotManager* manager, int heapNo) {
    int count = manager->m_flexHeaps.size();
    for (int i = 0; i < count; i++) {
        ftSlotManager::FlexHeapInfo& info = getElement(manager->m_flexHeaps, i);
        if (info.m_heapNo == heapNo) {
            info.m_refCount--;
            if (info.m_refCount == 0) {
                manager->m_flexHeaps.erase(i);
            }
            return;
        }
    }
}

void fn_27_11CDDC(ftSlot* slot) {
    fn_27_11F8F0(slot, 0xE00, false);
    slot->remove(0xFF, 0xFFFFFFFF, false);
    slot->unk158 = 0;
    slot->unk15D = 1;
    slot->unk4 = 0;
    slot->m_costumeId = 0xFF;
    slot->unk159 = 0;
    releaseFlexHeap(g_ftSlotManager, slot->unk170);
    slot->unk170 = -1;
    for (u8 i = 0; i < 3; i++) {
        if (slot->m_kirbyHeaps[i].m_pool) {
            gfMemoryPool::destory(slot->m_kirbyHeaps[i].m_pool);
            gfHeapManager::removeHeap(slot->m_kirbyHeaps[i].m_heapId);
            slot->m_kirbyHeaps[i].m_pool = NULL;
        }
    }
    if (slot->unk4D0) {
        gfMemoryPool::destory(slot->unk4D0);
        gfHeapManager::removeHeap(slot->m_pokeTrainerInstanceHeap);
        slot->unk4D0 = NULL;
    }
    OSReport("#ftSlot exit [%d] \n", slot->m_slotNo);
}

void ftSlot::removeAll() {
    fn_27_11F8F0(this, 0xE00, true);
    m_kirbyOrders.clear();
    remove(0xFF, 0xFFFFFFFE, true);
    m_resources.clear();
    unk15F = 1;
}

static inline HeapType getFlexHeap0(ftSlotManager* manager, int heapNo) {
    int count = manager->m_flexHeaps.size();
    for (int i = 0; i < count; i++) {
        ftSlotManager::FlexHeapInfo& info = getElement(manager->m_flexHeaps, i);
        if (info.m_heapNo == heapNo) {
            return info.unk0;
        }
    }
    return Heaps::Invalid;
}

static inline HeapType getFlexHeap4(ftSlotManager* manager, int heapNo) {
    int count = manager->m_flexHeaps.size();
    for (int i = 0; i < count; i++) {
        ftSlotManager::FlexHeapInfo& info = getElement(manager->m_flexHeaps, i);
        if (info.m_heapNo == heapNo) {
            return info.unk4;
        }
    }
    return Heaps::Invalid;
}

static inline u32 getInstanceFlags(const ftSlot::Instance* instance) {
    return instance->m_flags;
}

void ftSlot::load(int no, u32 flags, bool p3) {
    if (unk15F != 1) {
        u32 loaded = getInstanceFlags(&m_instances[no]);
        flags &= ~loaded;
        if (flags != 0) {
            if ((int)flags & 1) {
                loaded |= g_ftDataProvider->reqMask(m_instances[no].m_kind, m_slotNo, m_slotNo, flags & 1, m_costumeId, getFlexHeap4(g_ftSlotManager, unk170), unk16C, p3);
            }
            if ((int)flags & 0x12) {
                loaded |= g_ftDataProvider->reqMask(m_instances[no].m_kind, m_slotNo, m_slotNo, flags & 0x12, m_costumeId, getFlexHeap0(g_ftSlotManager, unk170), m_resourceHeapType, p3);
            }
            loaded |= g_ftDataProvider->reqMask(m_instances[no].m_kind, m_slotNo, m_slotNo, flags & ~0x13, m_costumeId, m_resourceHeapType, m_resourceHeapType, isZako(m_characterKind) == true ? false : true);
            unk4 = 1;
        }
        m_instances[no].m_flags = loaded;
    }
}

// Queues a resource group of one instance unless it is queued already.
static inline void pushOrder(ftSlot* slot, u32 no, u32 flags) {
    int count = slot->m_resources.size();
    for (int i = 0; i < count; i++) {
        if (no == getElement(slot->m_resources, i).m_instanceNo && flags == getElement(slot->m_resources, i).m_flags) {
            return;
        }
    }
    ftSlot::LoadOrder order = { (u8)no, flags };
    slot->m_resources.push(order);
}

void fn_27_11D534(ftSlot* slot, u8 no) {
    switch (slot->m_characterKind) {
    case Character_PokeLizardon_Trainer:
    case Character_PokeZenigame_Trainer:
    case Character_PokeFushigisou_Trainer:
        slot->load(3, 9, false);
        for (u8 i = 0; i < 3; i++) {
            if (i == no) {
                slot->load(i, 9, false);
            } else {
                slot->load(i, 1, false);
            }
        }
        pushOrder(slot, 3, 0x1F2);
        for (u8 i = 0; i < 3; i++) {
            pushOrder(slot, i, 0x12);
        }
        break;
    case Character_IceClimber:
        slot->load(no, 9, false);
        pushOrder(slot, no, 0x12);
        break;
    default:
        for (u8 i = 0; i < slot->unk158; i++) {
            if (slot->m_instances[i].unk50 & 0x40) {
                if (no == i) {
                    slot->load(i, 0xD, false);
                } else {
                    slot->load(i, 1, false);
                }
            } else {
                slot->load(i, 9, false);
            }
            pushOrder(slot, i, 0x12);
            if (slot->m_instances[i].unk50 & 8) {
                pushOrder(slot, i, 0x100);
            }
            if (slot->m_instances[i].unk50 & 4) {
                pushOrder(slot, i, 0xC0);
            }
            if (slot->m_instances[i].unk50 & 0x80) {
                pushOrder(slot, i, 0x20);
            }
        }
        break;
    }
}

// The slot of an Alloy kind whose instance has all of the flags loaded, or -1.
static inline int searchZakoSlot(ftSlotManager* manager, gmCharacterKind kind, int no, u32 flags) {
    for (int i = 4; i < (int)manager->m_slotCount; i++) {
        if (manager->m_slots[i].unk15D == 0 && kind == manager->m_slots[i].m_characterKind && (manager->m_slots[i].m_instances[no].m_flags & flags) == flags) {
            return i;
        }
    }
    return -1;
}

void ftSlot::loadBootResource2ndary(int no) {
    gmCharacterKind kind = m_characterKind;
    if (isZako(kind) == true) {
        if (searchZakoSlot(g_ftSlotManager, m_characterKind, no, 0x140) != -1) {
            return;
        }
    }
    switch (kind) {
    case Character_IceClimber:
    case Character_PokeLizardon_Trainer:
    case Character_PokeZenigame_Trainer:
    case Character_PokeFushigisou_Trainer:
        load(no, 0xE0, false);
        pushOrder(this, no, 0x100);
        break;
    default:
        if (!(m_instances[no].unk50 & 0x20)) {
            if (!(m_instances[no].unk50 & 1)) {
                load(no, 0xA0, false);
            }
            load(no, 0x40, false);
        }
        if (!(m_instances[no].unk50 & 2)) {
            pushOrder(this, no, 0x100);
        }
        if (!(m_instances[no].unk50 & 1)) {
            pushOrder(this, no, 0xA0);
        }
        break;
    }
}

void ftSlot::pushItem(int index) {
    g_ftDataProvider->reqItem(m_instances[index].m_kind);
    unk4 = 1;
}

// The flexible heap belongs to another heap user already.
static inline void pushKirbyOrder(ftSlot* slot, int slotNo, ftKind kind, int heapNo, int index) {
    int count = slot->m_kirbyOrders.size();
    for (int i = 0; i < count; i++) {
        if (slotNo == getElement(slot->m_kirbyOrders, i).m_slotNo && kind == getElement(slot->m_kirbyOrders, i).m_kind && index == getElement(slot->m_kirbyOrders, i).m_index) {
            return;
        }
    }
    ftSlot::LoadOrderKirby order = { slotNo, kind, heapNo, index };
    slot->m_kirbyOrders.push(order);
}

static inline void setKirbyHeap(ftSlot* slot, int index, int slotNo, gmCharacterKind kind) {
    slot->m_kirbyHeaps[index].m_slotNo = slotNo;
    slot->m_kirbyHeaps[index].m_characterKind = kind;
}

void fn_27_11EF98(ftSlot* slot, const ftSlot* other) {
    int index = -1;
    for (int i = 0; i < 3; i++) {
        int slotNo = slot->m_kirbyHeaps[i].m_slotNo;
        if (slotNo == other->m_slotNo) {
            return;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (slot->m_kirbyHeaps[i].m_slotNo == -1) {
            index = i;
            break;
        }
    }
    setKirbyHeap(slot, index, other->m_slotNo, other->m_characterKind);
    u8 count = other->unk158;
    for (u8 i = 0; i < count; i++) {
        if (!(other->m_instances[i].unk50 & 0x10)) {
            int heapNo = other->unk170;
            if (slot->unk170 < other->unk170) {
                heapNo = other->unk170 - 1;
            }
            bool used = false;
            for (int j = 0; j < 3; j++) {
                if (heapNo == slot->m_kirbyHeaps[j].m_heapNo && slot->m_kirbyHeaps[j].m_slotNo != -1) {
                    int slotHeapNo = g_ftSlotManager->m_slots[slot->m_kirbyHeaps[j].m_slotNo].unk170;
                    if (slotHeapNo != other->unk170) {
                        used = true;
                        break;
                    }
                }
            }
            if (used == true) {
                for (int j = 0; j < 3; j++) {
                    if (j == heapNo) {
                        continue;
                    }
                    u32 k;
                    for (k = 0; k < 3; k++) {
                        if (j == slot->m_kirbyHeaps[k].m_heapNo) {
                            break;
                        }
                    }
                    if (k == 3) {
                        heapNo = j;
                        break;
                    }
                }
            }
            slot->m_kirbyHeaps[index].m_heapNo = heapNo;
            ftKind kind = other->m_instances[i].m_kind;
            int slotNo = other->m_slotNo;
            pushKirbyOrder(slot, slotNo, kind, heapNo, index);
        }
    }
}

static inline void removeInstanceMask(ftSlot* slot, int no, u32 mask, bool cancel) {
    g_ftDataProvider->removeMask(slot->m_instances[no].m_kind, slot->m_slotNo, slot->m_slotNo, mask & ~0xE00, slot->m_costumeId, cancel);
    slot->m_instances[no].m_flags &= ~mask;
}

void ftSlot::remove(int no, u32 flags, bool cancel) {
    if ((u32)no == 0xFF) {
        for (u8 i = 0; i < unk158; i++) {
            remove(i, flags, cancel);
        }
    } else {
        u32 mask = flags & getInstanceFlags(&m_instances[no]);
        if (mask != 0) {
            u32 const& kirbyMask = mask & 0xE00;
            if (kirbyMask != 0) {
                fn_27_11F8F0(this, kirbyMask, cancel);
            }
            removeInstanceMask(this, no, mask, cancel);
        }
    }
}

static inline void removeKirbyResource(ftSlot* slot, int slotNo, ftKind kind) {
    for (u8 j = 0; j < 8; j++) {
        if (slotNo == slot->m_kirbyResources[j].m_state && kind == slot->m_kirbyResources[j].m_kind) {
            g_ftDataProvider->removeMask(slot->m_kirbyResources[j].m_kind, slot->m_slotNo, slotNo, slot->m_kirbyResources[j].m_flags, slot->m_costumeId, false);
            clearKirbyResource(slot, j);
        }
    }
}

void fn_27_11F4E0(ftSlot* slot, ftSlot* other) {
    const u8 count = other->unk158;
    for (u8 i = 0; i < count; i++) {
        if (!(other->m_instances[i].unk50 & 0x10)) {
            removeKirbyResource(slot, other->m_slotNo, other->m_instances[i].m_kind);
        }
    }
    for (int i = slot->m_kirbyOrders.size() - 1; i >= 0; i--) {
        int slotNo = getElement(slot->m_kirbyOrders, i).m_slotNo;
        if (slotNo == other->m_slotNo) {
            slot->m_kirbyOrders.erase(i);
        }
    }
    for (int i = 0; i < 3; i++) {
        int slotNo = slot->m_kirbyHeaps[i].m_slotNo;
        if (slotNo == other->m_slotNo) {
            slot->m_kirbyHeaps[i].m_slotNo = -1;
            slot->m_kirbyHeaps[i].m_characterKind = Character_SelectNone;
            slot->m_kirbyHeaps[i].m_heapNo = -1;
            return;
        }
    }
}

static inline bool isUnused(const ftSlot::KirbyResource& resource) {
    return resource.m_state == -1;
}

// Requests the resource groups a Kirby copy record does not have yet; the groups requested, 0 if there is nothing to do.
static inline u32 requestKirbyResource(ftSlot* slot, u8 no, int slotNo, ftKind kind, int heapNo, int index) {
    u32 requested;
    if (slot->unk15F != 1) {
        requested = 0;
        u32 mask = ~slot->m_kirbyResources[no].m_flags & 0xE00;
        if (mask != 0) {
            u32 flexMask = mask & 0x600;
            if (flexMask != 0) {
                requested = g_ftDataProvider->reqMask(kind, slot->m_slotNo, slot->m_slotNo, flexMask, slot->m_costumeId, (HeapType)(heapNo + Heaps::FighterKirbyResource1), slot->m_resourceHeapType, false);
            }
            if (mask & 0x800) {
                requested |= g_ftDataProvider->reqMask(kind, slot->m_slotNo, slotNo, 0x800, slot->m_costumeId, (HeapType)slot->m_kirbyHeaps[index].m_heapId, slot->m_resourceHeapType, true);
            }
            ftSlot::KirbyResource& resource = slot->m_kirbyResources[no];
            resource.m_flags |= requested;
        }
    } else {
        requested = 0;
    }
    return requested;
}

void fn_27_11F698(ftSlot* slot, int slotNo, ftKind kind, int heapNo, int index) {
    for (u8 i = 0; i < 8; i++) {
        if (kind == slot->m_kirbyResources[i].m_kind && slotNo == slot->m_kirbyResources[i].m_state) {
            if (requestKirbyResource(slot, i, slotNo, kind, heapNo, index) != 0) {
                slot->unk4 = 1;
            } else if (isUnused(slot->m_kirbyResources[i])) {
                slot->m_kirbyResources[i].m_state = slotNo;
            }
            return;
        }
    }
    for (u8 i = 0; i < 8; i++) {
        if (slot->m_kirbyResources[i].m_state == -1) {
            if (requestKirbyResource(slot, i, slotNo, kind, heapNo, index) != 0) {
                slot->m_kirbyResources[i].m_kind = kind;
                slot->m_kirbyResources[i].m_state = slotNo;
                slot->unk4 = 1;
            }
            return;
        }
    }
}

void fn_27_11F8F0(ftSlot* slot, u32 mask, bool cancel) {
    for (u8 i = 0; i < 8; i++) {
        if (slot->m_kirbyResources[i].m_state != -1) {
            g_ftDataProvider->removeMask(slot->m_kirbyResources[i].m_kind, slot->m_slotNo, slot->m_kirbyResources[i].m_state, mask & slot->m_kirbyResources[i].m_flags, slot->m_costumeId, cancel);
            slot->m_kirbyResources[i].m_flags &= ~mask;
            if (slot->m_kirbyResources[i].m_flags == 0) {
                clearKirbyResource(slot, i);
            }
        }
    }
}

// The first loaded resource id of a Kirby copy record (0xFFFF if none).
static inline u32 getKirbyResId(ftSlot* slot, u8 index) {
    for (int i = 0; i < 4; i++) {
        if (slot->m_kirbyResources[index].m_res[i].m_resId != 0xFFFF) {
            return slot->m_kirbyResources[index].m_res[i].m_resId;
        }
    }
    return 0xFFFF;
}

// The first loaded resource id of a Kirby copy record (0xFFFF if none).
static inline u32 getKirbyResId(const ftSlot::KirbyResource& resource) {
    for (int i = 0; i < 4; i++) {
        if (resource.m_res[i].m_resId != 0xFFFF) {
            return resource.m_res[i].m_resId;
        }
    }
    return 0xFFFF;
}

static inline u32 getKirbyResId(const ftSlot::KirbyResource& resource, int copyKind) {
    for (int i = 0; i < 4; i++) {
        if (resource.m_res[i].m_resId != 0xFFFF && (copyKind == -1 || copyKind == resource.m_res[i].unk4)) {
            return resource.m_res[i].m_resId;
        }
    }
    return 0xFFFF;
}

int ftSlot::getKirbyResourceCount() {
    int count = 0;
    for (u32 i = 0; i < 8; i++) {
        if (m_kirbyResources[(u8)i].m_state != -1 && getKirbyResId(this, i) != 0xFFFF) {
            count++;
        }
    }
    return count;
}

int ftSlot::getKirbyResourceKind(int index) {
    int count = 0;
    for (u32 i = 0; i < 8; i++) {
        if (m_kirbyResources[(u8)i].m_state != -1 && getKirbyResId(this, i) != 0xFFFF) {
            if (index == count) {
                return m_kirbyResources[(u8)i].m_kind;
            }
            count++;
        }
    }
    return -1;
}

void ftSlot::notifyKirbyCopySetup(int kind) {
    for (u32 i = 0; i < 8; i++) {
        if (m_kirbyResources[(u8)i].m_state != -1 && kind == m_kirbyResources[(u8)i].m_kind) {
            m_kirbyResources[(u8)i].m_isCopySetup = true;
        }
    }
}

void ftSlot::notifyKirbyCopyCancel(int kind) {
    for (u32 i = 0; i < 8; i++) {
        if (m_kirbyResources[(u8)i].m_state != -1 && kind == m_kirbyResources[(u8)i].m_kind) {
            m_kirbyResources[(u8)i].m_isCopySetup = false;
        }
    }
}

// Every loaded record of the kind (and of the state, unless -1) has its resources in place.
static inline bool isReadyKirbyResource(ftSlot* slot, int kind, int slotNo) {
    for (u8 i = 0; i < 8; i++) {
        if (slot->m_kirbyResources[i].m_state != -1 && kind == slot->m_kirbyResources[i].m_kind && (slotNo == -1 || slotNo == slot->m_kirbyResources[i].m_state)) {
            u8 checkSound = slot->unk15E; // HYPOTHESIS: ignored once the game runs
            if (g_ftManager->isGameStarted() == true && !g_ftManager->unk6e_04) {
                checkSound = 0;
            }
            // BYTES: the cast through int keeps the kind that was compared above.
            if (!g_ftDataProvider->isFinishMask((ftKind)(int)slot->m_kirbyResources[i].m_kind, slot->m_slotNo, slot->m_kirbyResources[i].m_state, slot->m_kirbyResources[i].m_flags, slot->m_costumeId, checkSound)) {
                return false;
            }
        }
    }
    return true;
}

bool ftSlot::isReadyKirbyCopyResource(int kind, int slotNo) {
    return isReadyKirbyResource(this, kind, slotNo);
}

static inline u8 findInstance(const ftSlot* slot, ftKind kind) {
    for (u8 i = 0; i < slot->unk158; ++i) {
        if (kind == slot->m_instances[i].m_kind) {
            return i;
        }
    }
    return 0xFF;
}

static inline void removeKirbyResId(ftSlot::KirbyResource& resource, u32 resId, int slotNo) {
    for (u32 i = 0; i < 4; i++) {
        if (slotNo == resource.m_res[i].unk4) {
            resource.m_res[i].m_resId = resId;
            resource.m_res[i].unk4 = -1;
            return;
        }
    }
}

static inline void addKirbyResId(ftSlot::KirbyResource& resource, u32 resId, int slotNo) {
    for (int i = 0; i < 4; i++) {
        if (resource.m_res[i].m_resId == 0xFFFF) {
            resource.m_res[i].m_resId = resId;
            resource.m_res[i].unk4 = slotNo;
            return;
        }
    }
}

// HYPOTHESIS: ftSlot::onLoaded: stores the id of a loaded file (0xFFFF: removed) in the slot.
void fn_27_11FD4C(ftSlot* slot, int type, ftKind kind, u32 colorNo, u32 resId, int slotNo) {
    switch (type) {
    case ftDataProvider::Resource_Model: {
        ftSlot::Instance* instance = &slot->m_instances[findInstance(slot, kind)];
        if (colorNo == 0xC) {
            instance->unk48 = resId;
        } else if (colorNo == 0xD) {
            instance->unk44 = resId;
        } else if (colorNo & 0x80) {
            instance->unk4C = resId;
        } else {
            instance->m_motionResIds[(u8)colorNo] = resId;
        }
        break;
    }
    case ftDataProvider::Resource_Motion:
        slot->m_instances[findInstance(slot, kind)].m_resIds[0] = resId;
        break;
    case ftDataProvider::Resource_Etc:
        slot->m_instances[findInstance(slot, kind)].m_resIds[1] = resId;
        break;
    case ftDataProvider::Resource_MotionEtc:
        slot->m_instances[findInstance(slot, kind)].m_resIds[2] = resId;
        break;
    case ftDataProvider::Resource_KirbyModel: {
        bool found = false;
        for (u32 i = 0; i < 8; i++) {
            if (kind == slot->m_kirbyResources[i].m_kind) {
                if (slotNo == slot->m_kirbyResources[i].m_state) {
                    if (resId == 0xFFFF) {
                        removeKirbyResId(slot->m_kirbyResources[i], resId, slotNo);
                    } else {
                        addKirbyResId(slot->m_kirbyResources[i], resId, slotNo);
                    }
                    if (getKirbyResId(slot->m_kirbyResources[i]) == 0xFFFF) {
                        continue;
                    }
                    g_ftManager->onKirbyResourceLoaded(slot->m_slotNo, kind);
                }
                found = true;
            }
        }
        if (!found) {
            g_ftManager->onKirbyResourceUnLoaded(slot->m_slotNo, kind);
        }
        break;
    }
    }
}

// HYPOTHESIS: 5 to 8 are the etc, motion, motion etc and model files (the getters of ftCommonDataAccesser pass them).
int ftSlot::getResId(int type, ftKind kind, u32 colorNo) const {
    switch (type) {
    case 8: {
        const Instance* instance = &m_instances[findInstance(this, kind)];
        if (colorNo == 0xC) return instance->unk48;
        if (colorNo == 0xD) return instance->unk44;
        if (colorNo & 0x80) return instance->unk4C;
        return instance->m_motionResIds[(u8)colorNo];
    }
    case 6:
        return m_instances[findInstance(this, kind)].m_resIds[0];
    case 5:
        return m_instances[findInstance(this, kind)].m_resIds[1];
    case 7:
        return m_instances[findInstance(this, kind)].m_resIds[2];
    default:
        return 0xFFFF;
    }
}

u32 ftSlot::getKirbyModelResId(ftKind kind, int copyKind) const {
    for (int i = 0; i < 8; i++) {
        if (kind == m_kirbyResources[i].m_kind && copyKind == m_kirbyResources[i].m_state) {
            u32 resId = getKirbyResId(m_kirbyResources[i], copyKind);
            if (resId != 0xFFFF) {
                return resId;
            }
        }
    }
    return 0xFFFF;
}

void fn_27_120304(ftSlot* slot) {
    switch (slot->unk4) {
    case 1:
        for (u8 i = 0; i < slot->unk158; i++) {
            if (!g_ftDataProvider->isFinishMask(slot->m_instances[i].m_kind, slot->m_slotNo, slot->m_slotNo, slot->m_instances[i].m_flags & ~0xE00, slot->m_costumeId, slot->unk15E)) {
                return;
            }
        }
        slot->unk4 = 2;
        break;
    case 2: {
        int count = slot->m_resources.size();
        for (int i = 0; i < count; i++) {
            slot->load(getElement(slot->m_resources, i).m_instanceNo, getElement(slot->m_resources, i).m_flags, false);
        }
        slot->m_resources.clear();
        if (slot->unk4 == 2) {
            slot->unk4 = 3;
        }
        break;
    }
    case 3: {
        g_ftSlotManager->syncKirbyResource(slot->m_slotNo);
        int count = slot->m_kirbyOrders.size();
        for (int i = 0; i < count; i++) {
            fn_27_11F698(slot, getElement(slot->m_kirbyOrders, i).m_slotNo, getElement(slot->m_kirbyOrders, i).m_kind, getElement(slot->m_kirbyOrders, i).m_heapNo, getElement(slot->m_kirbyOrders, i).m_index);
        }
        slot->m_kirbyOrders.clear();
        if (slot->unk4 == 3) {
            slot->unk4 = 0;
        }
        break;
    }
    case 0:
        if (slot->m_resources.size() > 0 || slot->m_kirbyOrders.size() > 0) {
            slot->unk4 = 2;
        }
        break;
    }
    if (slot->unk15C != 0) {
        slot->unk15C--;
    }
}

bool ftSlot::isLoaded(u32 flags) const {
    for (int i = 0; (u8)i < unk158; i++) {
        if (flags & m_instances[(u8)i].m_flags) {
            return true;
        }
    }
    for (int i = 0; i < m_resources.size(); i++) {
        if (flags & getElement(m_resources, i).m_flags) {
            return true;
        }
    }
    return false;
}

// Every Kirby slot but the given one has its copy resources of the kind in place.
static inline int getSlotNo(const ftSlot* slot) {
    return slot->m_slotNo;
}

static inline bool isReadyKirbyCopyResourceAll(ftSlot* self, ftKind kind) {
    int slotNo = getSlotNo(self);
    ftSlotManager* manager = ftSlotManager::getInstance();
    for (int i = 0; i < (int)manager->m_slotCount; i++) {
        if (i != slotNo) {
            if (manager->m_slots[i].unk15D == 0 && manager->m_slots[i].m_characterKind == Character_Kirby) {
                if (!isReadyKirbyResource(&manager->m_slots[i], kind, slotNo)) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool ftSlot::isReadyRemove() {
    if (unk4 != 0) {
        return false;
    }
    if (m_resources.size() > 0 || m_kirbyOrders.size() > 0) {
        return false;
    }
    if (m_characterKind != Character_Kirby) {
        for (u8 i = 0; i < unk158; i++) {
            if (!isReadyKirbyCopyResourceAll(this, m_instances[i].m_kind)) {
                return false;
            }
        }
    }
    if (!g_ftDataProvider->isReady()) {
        return false;
    }
    return true;
}

static inline bool isReadyAll(ftSlot* slot) {
    if (slot->unk4 != 0) {
        return false;
    }
    if (slot->m_resources.size() > 0 || slot->m_kirbyOrders.size() > 0) {
        return false;
    }
    if (slot->m_characterKind != Character_Kirby) {
        for (u8 i = 0; i < slot->unk158; i++) {
            if (!isReadyKirbyCopyResourceAll(slot, slot->m_instances[i].m_kind)) {
                return false;
            }
        }
    }
    return g_ftDataProvider->isReady() != 0;
}

bool ftSlot::isReady() {
    if (!isReadyAll(this)) {
        return false;
    }
    for (u8 i = 0; i < unk158; i++) {
        if ((m_instances[i].m_flags & 2) && g_ftDataProvider->isExistEffect(g_ftSlotManager->m_resId[m_instances[i].m_kind], 1) == true) {
            return false;
        }
        if ((m_instances[i].m_flags & 0x10) && g_ftDataProvider->isExistEffect(g_ftSlotManager->unk53C, 1) == true) {
            return false;
        }
        if ((m_instances[i].m_flags & 0x1000) && g_ftDataProvider->isExistEffect(g_ftSlotManager->m_finalResId[m_instances[i].m_kind], 1) == true) {
            return false;
        }
        if (!(m_instances[i].unk50 & 0x10) && g_ftDataProvider->isExistEffect(g_ftSlotManager->unk460[m_instances[i].m_kind], 1) == true) {
            return false;
        }
    }
    if (m_characterKind == Character_Kirby) {
        for (u8 i = 0; i < 8; i++) {
            if (m_kirbyResources[i].m_state != -1) {
                if (!g_ftDataProvider->isFinishMask(m_kirbyResources[i].m_kind, m_slotNo, m_kirbyResources[i].m_state, m_kirbyResources[i].m_flags, m_costumeId, unk15E)) {
                    return false;
                }
            }
            if ((m_kirbyResources[i].m_flags & 0x400) && g_ftDataProvider->isExistEffect(g_ftSlotManager->unk460[m_kirbyResources[i].m_kind], 1) == true) {
                return false;
            }
        }
    }
    return true;
}

// HYPOTHESIS: an effect of the Final Smash of the slot's fighter is still there.
bool fn_27_120DCC(ftSlot* slot) {
    u8 count = slot->unk158;
    for (u8 i = 0; i < count; i++) {
        if (slot->m_instances[i].m_flags & 0x1000) {
            return g_ftDataProvider->isExistEffect(g_ftSlotManager->m_finalResId[slot->m_instances[i].m_kind], 0);
        }
    }
    return false;
}

static inline void clearResIds(ftSlotManager::ResIds& ids) {
    for (int i = 0; i < 12; i++) {
        ids.unkDC[i] = 0xFFFF;
    }
    ids.unk10C = 0xFFFF;
    ids.unk110 = 0xFFFF;
    ids.unk114 = 0xFFFF;
}

ftSlotManager::ftSlotManager(int slotCapacity) : m_slots(NULL), m_slotCount(slotCapacity) {
    g_ftSlotManager = this;
    unk74 = 0xFFFF;
    for (int i = 0; i < 0x37; i++) {
        m_resId[i] = 0xFFFF;
        m_finalResId[i] = 0xFFFF;
        unk230.m_resIds[i] = 0xFFFF;
        unk348.m_resIds[i] = 0xFFFF;
        unk460[i] = 0xFFFF;
    }
    clearResIds(unk230);
    clearResIds(unk348);
    unk53C = 0xFFFF;
    m_slots = new (Heaps::System) ftSlot[slotCapacity];
    HeapType instanceHeaps[4] = { Heaps::Fighter1Instance, Heaps::Fighter2Instance, Heaps::Fighter3Instance, Heaps::Fighter4Instance };
    HeapType resourceHeaps[4] = { Heaps::Fighter1Resource, Heaps::Fighter2Resource, Heaps::Fighter3Resource, Heaps::Fighter4Resource };
    int kirbyHeaps[4] = { 0x3C, 0x3F, 0x42, 0x45 };
    for (int i = 0; i < slotCapacity; i++) {
        m_slots[i].m_slotNo = i;
        if (i < 4) {
            m_slots[i].m_instanceHeapType = instanceHeaps[i];
            m_slots[i].m_resourceHeapType = resourceHeaps[i];
            for (int j = 0; j < 3; j++) {
                ftSlot* slot = &m_slots[i];
                slot->m_kirbyHeaps[j].m_heapId = kirbyHeaps[i] + j;
                slot->m_kirbyHeaps[j].m_slotNo = -1;
                slot->m_kirbyHeaps[j].m_characterKind = Character_SelectNone;
            }
            m_slots[i].m_pokeTrainerInstanceHeap = kirbyHeaps[i];
        } else {
            m_slots[i].m_instanceHeapType = Heaps::Fighter4Resource;
            m_slots[i].m_resourceHeapType = Heaps::Fighter4Resource;
            for (int j = 0; j < 3; j++) {
                ftSlot* slot = &m_slots[i];
                slot->m_kirbyHeaps[j].m_heapId = 0xFF;
                slot->m_kirbyHeaps[j].m_slotNo = -1;
                slot->m_kirbyHeaps[j].m_characterKind = Character_SelectNone;
            }
            m_slots[i].m_pokeTrainerInstanceHeap = 0xFF;
        }
    }
    m_flexHeaps.clear();
}

ftSlot::~ftSlot() { }

ftSlotManager::~ftSlotManager() {
    delete[] m_slots;
    m_slots = NULL;
    m_slotCount = 0;
    g_ftSlotManager = NULL;
}

// HYPOTHESIS: ftSlotManager::searchSlot: a slot of the character and costume without an entry, first with all of the flags loaded.
int fn_27_12131C(ftSlotManager* manager, gmCharacterKind kind, u32 costumeId, int no, u32 flags, int slotNo, int start) {
    if (slotNo != -1 && !isZako(kind)) {
        ftSlot* slot = &manager->m_slots[slotNo];
        if (slot->unk159 == 0 && kind == slot->m_characterKind && costumeId == slot->m_costumeId) {
            if (flags == 0 || flags == (flags & slot->m_instances[no].m_flags)) {
                return slotNo;
            }
        }
    }
    int count = manager->m_slotCount;
    int index = start;
    for (int i = 0; i < count; i++) {
        if (manager->m_slots[index].unk159 == 0 && kind == manager->m_slots[index].m_characterKind && costumeId == manager->m_slots[index].m_costumeId) {
            if (flags == 0 || flags == (flags & manager->m_slots[index].m_instances[no].m_flags)) {
                return index;
            }
        }
        index++;
        if (index >= count) {
            index = 0;
        }
    }
    index = start;
    if (isZako(kind)) {
        for (int i = 0; i < count; i++) {
            if (manager->m_slots[index].unk15D == 0 && kind == manager->m_slots[index].m_characterKind && costumeId == manager->m_slots[index].m_costumeId) {
                return index;
            }
            index++;
            if (index >= count) {
                index = 0;
            }
        }
    } else {
        for (int i = 0; i < count; i++) {
            if (manager->m_slots[index].unk159 == 0 && kind == manager->m_slots[index].m_characterKind && costumeId == manager->m_slots[index].m_costumeId) {
                return index;
            }
            index++;
            if (index >= count) {
                index = 0;
            }
        }
    }
    return -1;
}

// HYPOTHESIS: the Kirby copy resources of a slot are synchronised with every other loaded slot; the Kirby slot
// takes those of every non-Kirby character, and a non-Kirby slot hands its own to every Kirby slot.
static inline bool isKirbyCopyExcluded(gmCharacterKind kind) {
    bool excluded = false;
    if (kind >= 0x2E && kind <= 0x31) {
        excluded = true;
    }
    return excluded;
}

void ftSlotManager::syncKirbyResource(int slotIndex) {
    if (m_slots[slotIndex].m_characterKind == Character_Kirby) {
        for (int i = 0; i < (int)m_slotCount; i++) {
            if (m_slots[i].unk15D == 0) {
                if (m_slots[i].m_characterKind != Character_Kirby && !isKirbyCopyExcluded(m_slots[i].m_characterKind)) {
                    ftSlot* other = &m_slots[i];
                    fn_27_11EF98(&m_slots[slotIndex], other);
                }
            }
        }
    } else {
        for (int i = 0; i < (int)m_slotCount; i++) {
            if (m_slots[i].unk15D == 0) {
                if (m_slots[i].m_characterKind == Character_Kirby && !isKirbyCopyExcluded(m_slots[slotIndex].m_characterKind)) {
                    ftSlot* other = &m_slots[slotIndex];
                    fn_27_11EF98(&m_slots[i], other);
                }
            }
        }
    }
}

// A free slot, the wanted one if it is free, else the first from the start number on (around the end).
static inline int searchFreeSlot(ftSlotManager* manager, int slotNo, int start) {
    if (slotNo != -1 && slotNo < (int)manager->m_slotCount && manager->m_slots[slotNo].unk15D == 1) {
        return slotNo;
    }
    int count = manager->m_slotCount;
    int index = start;
    for (int i = 0; i < count; i++) {
        if (manager->m_slots[index].unk15D == 1) {
            return index;
        }
        index++;
        if (index >= count) {
            index = 0;
        }
    }
    return -1;
}

int ftSlotManager::addSlot(gmCharacterKind kind, u8 colorFileNo, u8 instanceNo, int slotNo) {
    int index;
    if (isZako(kind)) {
        for (int i = 4; i < (int)m_slotCount; i++) {
            if (m_slots[i].unk15D == 0 && kind == m_slots[i].m_characterKind) {
                return i;
            }
        }
        index = searchFreeSlot(this, 4, 4);
    } else {
        index = searchFreeSlot(this, slotNo, 0);
    }
    ftKind kinds[4];
    u8 count = ftKindConversion::convertKind(kind, kinds);
    fn_27_11CA3C(&m_slots[index], kind, colorFileNo, instanceNo, count, kinds);
    fn_27_11D534(&m_slots[index], instanceNo);
    return index;
}

static inline ftSlot* getSlot(ftSlotManager* manager, int i) {
    return &manager->m_slots[i];
}

void ftSlotManager::removeSlot(int slotIndex) {
    ftSlotManager* manager = this;
    ftSlot* slot = getSlot(manager, slotIndex);
    gmCharacterKind kind = slot->m_characterKind;
    if (isZako(kind) == true) {
        gmCharacterKind otherKind;
        int count = 0;
        for (int i = 0; i < (int)m_slotCount; i++) {
            if (i != slotIndex && manager->m_slots[i].unk15D == 0) {
                otherKind = manager->m_slots[i].m_characterKind;
                if (isZako(otherKind) == true && manager->m_slots[i].unk159 != 0) {
                    count++;
                }
            }
        }
        if (count == 0) {
            for (int i = 0; i < (int)m_slotCount; i++) {
                if (manager->m_slots[i].unk15D == 0 && isZako(manager->m_slots[i].m_characterKind) == true) {
                    fn_27_11CDDC(&manager->m_slots[i]);
                }
            }
        }
    } else {
        if (kind != Character_Kirby) {
            for (int i = 0; i < (int)m_slotCount; i++) {
                if (i != slotIndex && manager->m_slots[i].unk15D == 0 && manager->m_slots[i].m_characterKind == Character_Kirby) {
                    fn_27_11F4E0(&manager->m_slots[i], slot);
                }
            }
        }
        fn_27_11CDDC(slot);
    }
}

int fn_27_1219B4(ftSlotManager* manager, gmCharacterKind kind, int heapNo) {
    int count = manager->m_flexHeaps.size();
    for (int i = 0; i < count; i++) {
        ftSlotManager::FlexHeapInfo& info = getElement(manager->m_flexHeaps, i);
        for (u8 j = 0; j < info.m_kindCount; j++) {
            ftKind kinds[4];
            u8 kindCount = ftKindConversion::convertKind(kind, kinds);
            for (u8 k = 0; k < kindCount; k++) {
                if (info.m_kinds[j] == kinds[k]) {
                    info.m_refCount++;
                    return info.m_heapNo;
                }
            }
        }
    }
    HeapType resourceHeaps[4] = { Heaps::Fighter1Resource2, Heaps::Fighter2Resource2, Heaps::Fighter3Resource2, Heaps::Fighter4Resource2 };
    HeapType overlayHeaps[4] = { Heaps::OverlayFighter1, Heaps::OverlayFighter2, Heaps::OverlayFighter3, Heaps::OverlayFighter4 };
    int found = -1;
    for (u32 i = 0; i < 4; i++) {
        int flexHeapCount = manager->m_flexHeaps.size();
        int flexHeapIndex;
        for (flexHeapIndex = 0; flexHeapIndex < flexHeapCount; flexHeapIndex++) {
            if (resourceHeaps[i] == getElement(manager->m_flexHeaps, flexHeapIndex).unk0) {
                break;
            }
        }
        if (flexHeapIndex == flexHeapCount) {
            found = i;
            break;
        }
    }
    if (heapNo != -1 && heapNo >= found) {
        return -1;
    }
    if (found != -1) {
        ftSlotManager::FlexHeapInfo info;
        info.unk0 = resourceHeaps[found];
        info.unk4 = overlayHeaps[found];
        info.m_refCount = 1;
        info.m_heapNo = found;
        info.m_kindCount = 0;
        if (isZako(kind)) {
            info.m_kinds[0] = Fighter_Zako_Boy;
            info.m_kinds[1] = 0x33;
            info.m_kinds[2] = 0x34;
            info.m_kinds[3] = 0x35;
            info.m_kindCount = 4;
        } else if (kind == Character_PokeLizardon_Solo || kind == Character_PokeZenigame_Solo || kind == Character_PokeFushigisou_Solo) {
            info.m_kinds[0] = Fighter_PokeLizardon;
            info.m_kinds[1] = Fighter_PokeFushigisou;
            info.m_kinds[2] = Fighter_PokeZenigame;
            info.m_kindCount = 3;
        } else {
            ftKind kinds[4];
            u8 count = ftKindConversion::convertKind(kind, kinds);
            info.m_kindCount = count;
            for (u8 i = 0; i < count; i++) {
                info.m_kinds[i] = kinds[i];
            }
        }
        manager->m_flexHeaps.push(info);
        return info.m_heapNo;
    }
    return -1;
}

void ftSlotManager::set2PGamesFlexHeapLayout() {
    int slots[2];
    int count = 0;
    for (int i = 0; i < 2; i++) {
        if (m_slots[i].unk15D == 0 && m_slots[i].unk170 >= 2) {
            m_slots[i].remove(0xFF, 0xFFFFFFFF, false);
            fn_27_11F8F0(&m_slots[i], 0xE00, false);
            releaseFlexHeap(this, m_slots[i].unk170);
            slots[count] = i;
            count++;
        }
    }
    for (int i = 0; i < count; i++) {
        int slotIndex = slots[i];
        m_slots[slotIndex].unk170 = fn_27_1219B4(this, m_slots[slotIndex].m_characterKind, -1);
        fn_27_11D534(&m_slots[slotIndex], m_slots[slotIndex].unk15A);
    }
}

void ftSlotManager::process() {
    for (int i = 0; i < (int)m_slotCount; i++) {
        fn_27_120304(&m_slots[i]);
    }
}

static inline void setResId(ftSlotManager::ResIds& ids, ftKind kind, u32 colorNo, u32 resId) {
    if (kind == Fighter_Peach) {
        if (colorNo == 0xC) {
            ids.unk110 = resId;
        } else if (colorNo == 0xD) {
            ids.unk10C = resId;
        } else if (colorNo & 0x80) {
            ids.unk114 = resId;
        } else {
            ids.unkDC[(u8)colorNo] = resId;
        }
    } else {
        ids.m_resIds[kind] = resId;
    }
}

// ftSlotManager::onLoaded (the map name): stores the id of a loaded file (0xFFFF: removed).
void fn_27_1220DC(ftSlotManager* manager, int slotNo, int kirbySlotNo, int type, ftKind kind, u32 colorNo, u32 resId) {
    switch (type) {
    case ftDataProvider::Resource_Common:
        manager->unk74 = resId;
        break;
    case 1:
        manager->m_resId[kind] = resId;
        break;
    case 4:
        manager->unk53C = resId;
        break;
    case ftDataProvider::Resource_Entry:
        setResId(manager->unk230, kind, colorNo, resId);
        break;
    case ftDataProvider::Resource_Result:
        setResId(manager->unk348, kind, colorNo, resId);
        break;
    case ftDataProvider::Resource_Final:
        manager->m_finalResId[kind] = resId;
        break;
    case ftDataProvider::Resource_Kirby:
        manager->unk460[kind] = resId;
        break;
    default:
        fn_27_11FD4C(&manager->m_slots[slotNo], type, kind, colorNo, resId, kirbySlotNo);
        break;
    }
}

u32 ftSlotManager::getEntryResId(ftKind kind, u32 colorNo) const {
    if (kind == Fighter_Peach) {
        if (colorNo == 0xC) {
            return unk230.unk110;
        }
        if (colorNo == 0xD) {
            return unk230.unk10C;
        }
        if (colorNo & 0x80) {
            return unk230.unk114;
        }
        return unk230.unkDC[(u8)colorNo];
    }
    return unk230.m_resIds[kind];
}

u32 ftSlotManager::getResultResId(ftKind kind, u32 colorNo) const {
    if (kind == Fighter_Peach) {
        if (colorNo == 0xC) {
            return unk348.unk110;
        }
        if (colorNo == 0xD) {
            return unk348.unk10C;
        }
        if (colorNo & 0x80) {
            return unk348.unk114;
        }
        return unk348.unkDC[(u8)colorNo];
    }
    return unk348.m_resIds[kind];
}

u32 ftSlotManager::getKirbyBinId(ftKind kind) const {
    return unk460[kind];
}
