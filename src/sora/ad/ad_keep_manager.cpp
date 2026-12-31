#include <ad/ad_keep_manager.h>
#include <ad/ad_static_data.h>
#include <cstring>
#include <gm/gm_global.h>
#include <memory.h>
#include <types.h>
#include <ad/ad_seal_info.h>

extern "C" adSealInfoResult* fn_8015B0E0(void* sealInfo);
extern "C" void fn_8015B230(adSealInfoResult* sealInfo);
extern "C" void fn_80052704(u16 id, u8 num);
extern "C" void fn_80052AC0(u16 id, u8 num);
extern "C" void gmSetBGMIDUseEnable__FUl(u32 id);
extern "C" void fn_80051440(int coins);
extern "C" void fn_8015A7DC(adKeepManager* keepManager, float rate);
extern "C" void fn_8015AAA4(adKeepManager* keepManager);

// HYPOTHESIS: the global instance keeps its placeholder name; no map name is known.
adKeepManager lbl_8049ED30;

static inline gmAdvData* getAdvData() {
    return g_GameGlobal->m_advData;
}

adKeepManager::adKeepManager() {
    m_stageFlags = NULL;
    m_globalFlags = NULL;
    m_sealInfoResult = NULL;
    m_stepFlags = NULL;
    m_stepFlagNum = 0;
    unk24_b31 = true;
}

adKeepManager* adKeepManager::getInstance() {
    return &lbl_8049ED30;
}

adKeepManager::~adKeepManager() {
    if (m_stageFlags) {
        delete[] m_stageFlags;
        m_stageFlags = NULL;
    }
    if (m_globalFlags) {
        delete[] m_globalFlags;
        m_globalFlags = NULL;
    }
    if (m_stepFlags) {
        delete[] m_stepFlags;
        m_stepFlags = NULL;
    }
    m_stepFlagNum = 0;
    if (m_gotRareItems) {
        delete[] m_gotRareItems;
        m_gotRareItems = NULL;
    }
    m_gotRareItemNum = 0;
    if (m_lostRareItems) {
        delete[] m_lostRareItems;
        m_lostRareItems = NULL;
    }
    m_lostRareItemNum = 0;
    if (m_sealInfoResult) {
        delete m_sealInfoResult;
    }
    m_sealInfoResult = NULL;
}

adKeepStepFlag* adKeepManager::getStepFlag(u32 stepId) {
    for (u32 i = 0; i < m_stepFlagNum; i++) {
        if (m_stepFlags[i].m_stepId == stepId) {
            return &m_stepFlags[i];
        }
    }
    if (m_stepFlagNum >= 0x60) {
        return m_stepFlags;
    }
    m_stepFlags[m_stepFlagNum].m_stepId = stepId;
    m_stepFlagNum++;
    return &m_stepFlags[m_stepFlagNum - 1];
}

void adKeepManager::resetGlobalFlag() {
    memcpy(m_globalFlags, getAdvData()->m_globalFlags, 0x80);
}

// HYPOTHESIS: per map point, two ranges of global flags that count towards its completion and the weight of the point
// in the whole adventure.
struct adMapPointFlagRange {
    u16 m_firstNum;
    u16 m_firstStart;
    u16 m_secondNum;
    u16 m_secondStart;
    float m_weight;
};
extern adMapPointFlagRange lbl_804629C8[34];

// Counts the cleared steps and set flags of a map point, stores its percentage and marks it complete when everything is
// done; returns the point's share of the whole adventure.
float adKeepManager::setMapPointClearPercent(u32 index, s32 stepId, s32* clearNum, s32* totalNum) {
    *clearNum = 0;
    *totalNum = 1;
    if (getAdvData()->m_levels[index].m_kind >= 3) {
        (*clearNum)++;
    }
    u32 stepNum = adventureStaticData::getAllStepNum();
    for (u32 i = 0; i < stepNum; i++) {
        if (index == adventureStaticData::s_adventureStaticData[i].unk4) {
            s32 stepBit = 1 << (i & 7);
            u32 stepByte = i >> 3;
            (*totalNum)++;
            if (stepBit & getAdvData()->m_stepClearBits[stepByte]) {
                (*clearNum)++;
            }
        }
    }
    u32 num = lbl_804629C8[index].m_firstNum;
    u32 start = lbl_804629C8[index].m_firstStart;
    *totalNum += num;
    for (u32 i = 0; i < num; i++) {
        if (getAdvData()->m_globalFlags[(start + i) >> 5] & (1 << ((start + i) & 0x1F))) {
            (*clearNum)++;
        }
    }
    num = lbl_804629C8[index].m_secondNum;
    start = lbl_804629C8[index].m_secondStart;
    *totalNum += num;
    for (u32 i = 0; i < num; i++) {
        u32 id = start + i;
        u32 word = id >> 5;
        u32 bit = id & 0x1F;
        // HYPOTHESIS: flag 25 is read from flag 977 instead.
        if (id == 25) {
            word = 30;
            bit = 17;
        }
        if (getAdvData()->m_globalFlags[word] & (1 << bit)) {
            (*clearNum)++;
        }
    }
    // BYTES: the counts convert and compare as unsigned (no sign flip before the int-to-float conversion, cmplw).
    getAdvData()->m_levels[index].m_unk10 = 100.0f * ((float)(u32)*clearNum / (float)(u32)*totalNum);
    if ((u32)*clearNum == (u32)*totalNum) {
        getAdvData()->m_levels[index].m_kind = 4;
    }
    return lbl_804629C8[index].m_weight * ((float)(u32)*clearNum / (float)(u32)*totalNum);
}

void adKeepManager::setStageFlag(u32 id, bool on) {
    u32 word = id >> 5;
    u32 bit = id & 0x1F;
    if (on == true) {
        m_stageFlags[word] |= 1 << bit;
    } else {
        m_stageFlags[word] &= ~(1 << bit);
    }
}

bool adKeepManager::getStageFlag(u32 id) {
    return m_stageFlags[id >> 5] & (1 << (id & 0x1F));
}

void adKeepManager::setGlobalFlag(u32 id, bool on) {
    u32 word = id >> 5;
    u32 bit = id & 0x1F;
    if (on == true) {
        m_globalFlags[word] |= 1 << bit;
    } else {
        m_globalFlags[word] &= ~(1 << bit);
    }
}

bool adKeepManager::getGlobalFlag(u32 id) {
    return m_globalFlags[id >> 5] & (1 << (id & 0x1F));
}

bool adKeepManager::getKeepFlag(u32 id, u32 kind) {
    if (kind == 0) {
        return false;
    }
    if (kind == 1) {
        return getStageFlag(id);
    }
    if (kind == 2) {
        return getGlobalFlag(id);
    }
    return false;
}

void adKeepManager::useInitilizeTiming() {
    if (!m_stageFlags) {
        m_stageFlags = new (Heaps::GlobalMode) u32[0x20];
        memset(m_stageFlags, 0, 0x80);
    }
    if (!m_globalFlags) {
        m_globalFlags = new (Heaps::GlobalMode) u32[0x20];
        resetGlobalFlag();
    }
    if (!m_stepFlags) {
        m_stepFlags = new (Heaps::GlobalMode) adKeepStepFlag[0x60];
        m_stepFlagNum = 0;
        memset(m_stepFlags, 0, sizeof(adKeepStepFlag) * 0x60);
    }
    if (!m_gotRareItems) {
        m_gotRareItems = new (Heaps::GlobalMode) adKeepRareItem[0xFF];
        m_gotRareItemNum = 0;
        memset(m_gotRareItems, 0, sizeof(adKeepRareItem) * 0xFF);
        if (m_lostRareItems) {
            delete[] m_lostRareItems;
            m_lostRareItems = NULL;
        }
        m_lostRareItemNum = 0;
    }
}

void adKeepManager::createSealInfoResult() {
    if (!m_sealInfoResult) {
        void* sealInfo = operator new(0x7D04, Heaps::StageCommonResource);
        if (sealInfo) {
            sealInfo = fn_8015B0E0(sealInfo);
        }
        m_sealInfoResult = static_cast<adSealInfoResult*>(sealInfo);
    }
}

void adKeepManager::releaseSealInfoResult() {
    if (m_sealInfoResult) {
        delete m_sealInfoResult;
    }
    m_sealInfoResult = NULL;
}

void adKeepManager::useStageSelectTiming() {
    memset(m_stageFlags, 0, 0x80);
    resetGlobalFlag();
    m_stepFlagNum = 0;
    memset(m_stepFlags, 0, sizeof(adKeepStepFlag) * 0x60);
}

void adKeepManager::useWorldMapTiming() {
    gmAdvData* advData = getAdvData();
    advData->unk4910 = 0;
    advData->unk4916 = 0;
    advData->m_stageCoin = 0;
    advData->m_isNanaDead[0] = false;
    advData->m_isNanaDead[1] = false;
    advData->unk4918 = 0;
    advData->unk491C = 0;
}

void adKeepManager::useStepInTiming() {}

// HYPOTHESIS: inlined range sync of global flags to gmAdvData.
inline void adKeepManager::resetGlobalFlag(u32 start, u32 end) {
    for (; start < end; start++) {
        u32 word = start >> 5;
        u32 bit = start & 0x1F;
        if (getGlobalFlag(start)) {
            getAdvData()->m_globalFlags[word] |= 1 << bit;
        }
    }
}

void adKeepManager::useStepOutTiming() {
    resetGlobalFlag(0x300, 0x3A7);
}

void adKeepManager::useSealInfoPrepareStart() {
    createSealInfoResult();
    unk24_b31 = true;
    m_sealInfoResult->getSealInfoPrepare();
}

void adKeepManager::useGameOverInTiming() {
    getAdvData()->unk4910++;
    if (getAdvData()->unk4910 > 999999999) {
        getAdvData()->unk4910 = 999999999;
    }
    if (getAdvData()->unk4916 < 0xFF) {
        getAdvData()->unk4916++;
    }
    fn_8015A7DC(this, 0.5f);
    fn_8015AAA4(this);
    calculateCoin(false);
}

void adKeepManager::useGameOverOutTimingContinue() {
    if (m_lostRareItems) {
        delete[] m_lostRareItems;
        m_lostRareItems = NULL;
    }
    m_lostRareItemNum = 0;
}

void adKeepManager::useGameOverOutTiming() {
    setResultOfTotaling(true, true);
    resetGlobalFlag(0, 0x400);
}

void adKeepManager::useStageClearInTiming() {
    getAdvData()->unk60C += getAdvData()->unk4910;
    if (getAdvData()->unk60C > 999999999) {
        getAdvData()->unk60C = 999999999;
    }
    fn_8015AAA4(this);
    calculateCoin(true);
}

void adKeepManager::useStageClearOutTiming() {
    setResultOfTotaling(true, true);
    resetGlobalFlag(0, 0x400);
}

void adKeepManager::useSavePointTiming() {
    fn_8015AAA4(this);
    calculateCoin(false);
    setResultOfTotaling(false, true);
    resetGlobalFlag(0, 0x400);
}

void adKeepManager::useQuitAdventureTiming() {
    fn_8015AAA4(this);
    calculateCoin(false);
    setResultOfTotaling(true, false);
    m_gotRareItemNum = 0;
    memset(m_gotRareItems, 0, sizeof(adKeepRareItem) * 0xFF);
    useGameOverOutTimingContinue();
}

void adKeepManager::useReturnMapTiming() {
    fn_8015AAA4(this);
    calculateCoin(false);
    setResultOfTotaling(false, true);
    resetGlobalFlag(0, 0x400);
}

void adKeepManager::useGameEndingTiming() {}

// HYPOTHESIS: flags 0x100-0x11F describe the boss battle: the even ones from 0x100 mark which boss is fought, 0x117-0x119
// the third of the adventure (index below 3, below 6, else) and 0x11A-0x11C the bosses at index 3, 6 and 9.
void adKeepManager::useBossBattleStart(int index, int flagId) {
    if (index == 0) {
        for (u32 id = 0x100; id < 0x120; id++) {
            setGlobalFlag(id, false);
        }
    }
    for (u32 id = 0x100; id < 0x114; id += 2) {
        if (id == flagId) {
            setGlobalFlag(id, true);
        } else {
            setGlobalFlag(id, false);
        }
    }
    setGlobalFlag(0x117, false);
    setGlobalFlag(0x118, false);
    setGlobalFlag(0x119, false);
    if (index < 3) {
        setGlobalFlag(0x117, true);
    } else if (index < 6) {
        setGlobalFlag(0x118, true);
    } else {
        setGlobalFlag(0x119, true);
    }
    setGlobalFlag(0x11A, false);
    setGlobalFlag(0x11B, false);
    setGlobalFlag(0x11C, false);
    if (index == 3) {
        setGlobalFlag(0x11A, true);
    } else if (index == 6) {
        setGlobalFlag(0x11B, true);
    } else if (index == 9) {
        setGlobalFlag(0x11C, true);
    }
    resetGlobalFlag(0, 0x400);
}

void adKeepManager::useBossBattleEnd() {
    for (u32 id = 0x100; id < 0x120; id++) {
        setGlobalFlag(id, false);
    }
    resetGlobalFlag(0, 0x400);
}

// TODO: clean up, give variables real names
namespace jj_8015A138 {
struct Holder {
    char pad[0x24];
    unsigned int flags;
};

struct Arg0 {
    char pad[4];
    Holder* holder;
};

// TODO: clean up, give variables real names
extern "C" void fn_8015A138(Arg0* arg0, int arg1, int arg2) {
    if (arg1) {
        arg0->holder->flags &= 0xFFFFEFFF;
        arg0->holder->flags &= 0xFFFFDFFF;
        arg0->holder->flags |= 0x4000;
        arg0->holder->flags |= 0x8000;
    } else {
        arg0->holder->flags |= 0x1000;
        arg0->holder->flags |= 0x2000;
        arg0->holder->flags &= 0xFFFFBFFF;
        arg0->holder->flags &= 0xFFFF7FFF;
    }
    arg0->holder->flags &= 0xFFFEFFFF;
    arg0->holder->flags &= 0xFFFDFFFF;
    arg0->holder->flags &= 0xFFFBFFFF;
    arg0->holder->flags &= 0xFFF7FFFF;
    arg0->holder->flags &= 0xFFEFFFFF;
    arg0->holder->flags &= 0xFFDFFFFF;
    arg0->holder->flags &= 0xFFBFFFFF;
    arg0->holder->flags &= 0xFF7FFFFF;
    switch (arg2) {
    case 0:
        arg0->holder->flags |= 0x10000;
        return;
    case 1:
        arg0->holder->flags |= 0x20000;
        return;
    case 2:
        if (arg1) {
            arg0->holder->flags |= 0x80000;
            return;
        }
        arg0->holder->flags |= 0x40000;
        return;
    case 3:
        if (arg1) {
            arg0->holder->flags |= 0x200000;
            return;
        }
        arg0->holder->flags |= 0x100000;
        return;
    case 4:
        if (arg1) {
            arg0->holder->flags |= 0x800000;
            return;
        }
        arg0->holder->flags |= 0x400000;
        return;
    default:
        arg0->holder->flags |= 0x20000;
        return;
    }
}
}

bool adKeepManager::isLoadFinishSeal() {
    if (unk24_b31) {
        return m_sealInfoResult->isLoadFinish();
    }
    return true;
}

void adKeepManager::getSealInfoFromGameGlobal() {
    if (unk24_b31) {
        fn_8015B230(m_sealInfoResult);
        unk24_b31 = false;
    }
}

void adKeepManager::getFighterSealInfo(u32 index, u32* num, u32* info) {
    *num = 0;
    *info = 0;
    if (m_sealInfoResult) {
        *num = m_sealInfoResult->getFighterSealInfoNum(index);
        *info = reinterpret_cast<u32>(m_sealInfoResult->getFighterSealInfo(index));
    }
}

u32 adKeepManager::getAdGotRareItemNum() {
    return m_gotRareItemNum;
}

adKeepRareItem* adKeepManager::getAdGotRareItem(u32 index) {
    return &m_gotRareItems[index];
}

namespace jj_8015A434 {
struct Entry {
    int kind;
    int value;
    u8 count;
    bool keep;
};

struct Table {
    u8 unk00[0x14];
    Entry* entries;
    u32 unk18;
    u32 count;
};

// TODO: clean up, give variables real names
extern "C" void fn_8015A434(void* arg0, Entry* arg1) {
    Table* self = static_cast<Table*>(arg0);
    u32 off;
    Entry* base;
    Entry* cur;
    u32 i;
    i = 0;
    off = 0;
    u32 n = self->count;

    for (; i < n; i++) {
        base = self->entries;
        cur = (Entry*)((u8*)base + off);
        if (arg1->kind == cur->kind && arg1->value == cur->value) {
            Entry* hit = base + i;
            hit->count++;
            return;
        }
        off += 12;
    }

    if (i < 0xFF) {
        self->entries[i] = *arg1;
        self->entries[i].count = 1;
        self->count++;
        return;
    }

    for (u32 k = 0; k < 254; k++) {
        self->entries[k] = self->entries[k + 1];
    }

    self->entries[254] = *arg1;
    self->entries[254].count = 1;
}
}

u32 adKeepManager::getAdLostRareItemNum() {
    return m_lostRareItemNum;
}

adKeepRareItem* adKeepManager::getAdLostRareItem(u32 index) {
    return &m_lostRareItems[index];
}

// TODO: clean up, give variables real names
namespace jj_8015A7DC {
extern "C" {
void* __nwa__FUlQ25Heaps8HeapType(u32, int);
void* memset(void*, int, u32);
}

struct Entry {
    s32 key0;
    s32 key1;
    u8 count;
    u8 flag;
};

struct Obj {
    char pad[0x14];
    Entry* src;
    Entry* dst;
    u32 srcCount;
    u32 dstCount;

    void add(u32 k, Entry* s) {
        for (; k < dstCount; k++) {
            if (s->key0 == dst[k].key0 && s->key1 == dst[k].key1) {
                dst[k].count++;
                return;
            }
        }
        if (k < 0xFF) {
            dst[k] = *s;
            dst[k].count = 1;
            dstCount++;
        }
    }
};

extern "C" void fn_8015A7DC(Obj* self, f32 step) {
    self->dstCount = 0;
    self->dst = (Entry*)__nwa__FUlQ25Heaps8HeapType(0xBF4, 0x10);
    memset(self->dst, 0, 0xBF4);
    f32 f = 0.0f;
    for (u32 i = 0; i < self->srcCount; i++) {
        if (self->src[i].flag == 0) {
            u32 n = self->src[i].count;
            for (u32 j = 0; j < n; j++) {
                f += step;
                if (f >= 1.0f) {
                    f = 0.0f;
                    self->add(0, &self->src[i]);
                    self->src[i].count--;
                }
            }
        }
    }
}
}

void adKeepManager::setResultOfTotaling(bool addCoin, bool applyItems) {
    gmAdvData* advData = getAdvData();
    if (applyItems) {
        for (u32 i = 0; i < m_gotRareItemNum; i++) {
            if (m_gotRareItems[i].unk8 != 0) {
                if (m_gotRareItems[i].unk0 == 0x17) {
                    fn_80052704(m_gotRareItems[i].unk4, m_gotRareItems[i].unk8);
                }
                if (m_gotRareItems[i].unk0 == 0x33) {
                    fn_80052AC0(m_gotRareItems[i].unk4, m_gotRareItems[i].unk8);
                }
                if (m_gotRareItems[i].unk0 == 0xB) {
                    gmSetBGMIDUseEnable__FUl(m_gotRareItems[i].unk4);
                }
            }
        }
        m_gotRareItemNum = 0;
        memset(m_gotRareItems, 0, sizeof(adKeepRareItem) * 0xFF);
        useGameOverOutTimingContinue();
    }
    if (addCoin) {
        fn_80051440(advData->m_stageCoin * 10);
        advData->m_stageCoin = 0;
    }
    advData->m_isNanaDead[0] = false;
    advData->m_isNanaDead[1] = false;
}

#include <algorithm>
// BYTES: as in gf_3d_scene.cpp, the list growth path assumes abort never returns (each inlined error path sets its
// message up again instead of keeping it in a register across the loop).
extern "C" void abort() __attribute__((noreturn));
#include <msl/vector_error.h>
u32 gmLotCD();
extern "C" void gmResetBGMIDUseEnable__FUl(u32 id);

static inline FILE* adStderr() {
    return reinterpret_cast<FILE*>(__files + 0xA0);
}

// HYPOTHESIS: an inlined MSL std::vector<u32> of BGM ids (data, size, capacity), the same shape as gf_3d_scene's
// shadow texture list, growth code included.
static inline const u32& adBgmListMax(const u32& a, const u32& b) {
    return a < b ? b : a;
}

// HYPOTHESIS: the temporary buffer the growth path builds before swapping it into the list.
struct adBgmListBuffer {
    u32* m_data;
    u32 m_count;
    u32 m_capacity;
    u32* m_capacityRef;
    u32 m_offset;
    adBgmListBuffer(u32* capacityRef) : m_data(NULL), m_count(0), m_capacity(0), m_capacityRef(capacityRef), m_offset(0) { }
    ~adBgmListBuffer() {
        if (m_data != NULL) {
            m_count = 0;
            operator delete(m_data);
        }
    }
    // HYPOTHESIS: moves the elements of the list in front of the ones already in the buffer.
    void moveFront(u32* begin, u32* const& end) {
        u32 count = end - begin;
        m_offset -= count;
        memcpy(m_data + m_offset, begin, count * 4);
        memset(begin, 0, count * 4);
        m_count += count;
    }
};

static inline void adBgmListError(const char* message) {
    fprintf(adStderr(), message);
    abort();
}

static inline void adBgmListLengthError() {
    adBgmListError("vector length error");
}

class adBgmIdList {
public:
    adBgmIdList() : m_data(NULL), m_size(0), m_capacity(0) { }
    ~adBgmIdList() {
        if (m_data != NULL) {
            clear();
            operator delete(m_data);
        }
    }
    void clear() { erase(m_size); }
    void erase(u32 count) {
        u32& size = m_size;
        size -= count;
    }
    u32 size() const { return m_size; }
    // HYPOTHESIS: MSL vector growth: 60 percent below 0x15555555 elements, 50 percent below 0x2AAAAAAA, else the
    // maximum of 0x3FFFFFFF.
    void push_back(const u32& bgmId) {
        const u32& currentCapacity = m_capacity;
        if (m_size < currentCapacity) {
            m_size = m_size + 1;
            m_data[m_size - 1] = bgmId;
        } else {
            u32 maxGrow;
            u32 newCapacity;
            u32* newData;
            u32 capacity;
            capacity = m_capacity;
            maxGrow = 0x3FFFFFFF - capacity;
            if (maxGrow < 1) {
                adBgmListLengthError();
            }
            adBgmListBuffer buffer(&m_capacity);
            const u32& currentSize = m_size;
            u32 needed = currentSize + 1 - currentCapacity;
            u32 growSlow;
            u32 growFast;
            if (needed > maxGrow) {
                adBgmListLengthError();
            }
            if (capacity < 0x15555555) {
                growFast = (capacity + 1) * 3 / 5;
                newCapacity = capacity + adBgmListMax(growFast, needed);
            } else if (capacity < 0x2AAAAAAA) {
                growSlow = (capacity + 1) / 2;
                newCapacity = capacity + adBgmListMax(growSlow, needed);
            } else {
                newCapacity = 0x3FFFFFFF;
            }
            if (newCapacity > 0x3FFFFFFF) {
                adBgmListLengthError();
            }
            newData = static_cast<u32*>(operator new(newCapacity * 4));
            if (newData == NULL) {
                std::__vector_alloc_error();
            }
            buffer.m_offset = m_size;
            buffer.m_data = newData;
            *(buffer.m_data + buffer.m_offset + buffer.m_count) = bgmId;
            buffer.m_capacity = newCapacity;
            buffer.m_count++;
            buffer.moveFront(m_data, m_data + m_size);
            std::swap(m_capacity, buffer.m_capacity);
            std::swap(m_data, buffer.m_data);
            m_size = buffer.m_count;
            buffer.m_count = 0;
        }
    }
    u32* m_data;
    u32 m_size;
    u32 m_capacity;
};

// HYPOTHESIS: rerolls the kind-11 rare items that were got (CDs): each one becomes a newly drawn BGM id, and they are
// added back as new entries.
extern "C" void fn_8015AAA4(adKeepManager* keepManager) {
    adBgmIdList bgmIds;
    u32 keptNum = 0;
    for (u32 i = 0; i < keepManager->m_gotRareItemNum; i++) {
        if (keepManager->m_gotRareItems[i].unk0 == 11) {
            for (u32 j = 0; j < keepManager->m_gotRareItems[i].unk8; j++) {
                u32 bgmId = gmLotCD();
                bgmIds.push_back(bgmId);
                gmSetBGMIDUseEnable__FUl(bgmId);
            }
        }
    }
    for (u32 i = 0; i < bgmIds.size(); i++) {
        gmResetBGMIDUseEnable__FUl(bgmIds.m_data[i]);
    }
    for (u32 i = 0; i < keepManager->m_gotRareItemNum; i++) {
        if (keepManager->m_gotRareItems[i].unk0 != 11) {
            keepManager->m_gotRareItems[keptNum] = keepManager->m_gotRareItems[i];
            keptNum++;
        }
    }
    keepManager->m_gotRareItemNum = keptNum;
    for (u32 i = 0; i < bgmIds.size(); i++) {
        jj_8015A434::Entry entry;
        entry.kind = 11;
        entry.value = bgmIds.m_data[i];
        entry.keep = true;
        entry.count = 1;
        fn_8015A434(keepManager, &entry);
    }
}

void adKeepManager::calculateCoin(bool addStageCoin) {
    gmAdvData* advData = getAdvData();
    // HYPOTHESIS: coin multiplier and bonus tables indexed by difficulty level / 3.
    float multiplier[5] = {0.0003f, 0.0004f, 0.0005f, 0.00065f, 0.0008f};
    float bonus[5] = {2.0f, 3.0f, 5.0f, 8.0f, 12.0f};
    int tier = advData->m_difficultyLevel / 3;
    float rate = 1.0f - 0.05f * advData->unk4916;
    if (rate <= 0.5f) {
        rate = 0.5f;
    }
    float coins = 0.0f;
    if (addStageCoin) {
        coins += rate * (advData->unk4910 * multiplier[tier]) + bonus[tier];
    }
    float scale = 0.5f;
    if (advData->unk491C != 0) {
        scale = 0.4f;
    }
    float total = coins + 0.08f * (scale * (advData->unk491C + advData->unk4918 + 1));
    advData->m_stageCoin += (u32)total;
    advData->unk4918 = 0;
    advData->unk491C = 0;
}

void adKeepManager::setNanaDeadFlag(u32 index, bool dead) {
    if (g_GameGlobal->m_advData) {
        getAdvData()->m_isNanaDead[index] = dead;
    }
}

bool adKeepManager::isNanaDeadFlag(u32 index) {
    if (g_GameGlobal->m_advData) {
        return getAdvData()->m_isNanaDead[index];
    }
    return false;
}
