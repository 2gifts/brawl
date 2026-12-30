#define MT_VEC2F_SET_INLINE    // isCross expands Vec2f::set in place.
#define MT_PSMINMAX_IN_PLACE // isCross takes the in-place selects.
#include <gf/gf_heap_manager.h>
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <string.h>
#include <mt/mt_coll2d.h>
#include <mt/mt_ps_minmax.h>
#include <ty/ty_seal_listmng.h>
#include <ut/ut_relocate.h>
#include <types.h>

tySealListDataManager::tySealListDataManager(bool load) {
    unk3EA8 = false;
    unk3EAC.m_request = NULL;
    unk3EB0 = true;
    if (load) {
        if (!unk3EAC.m_request) {
            unk3EA8 = false;
            unk3EB0 = false;
            unk3EAC.readRequest("/toy/seal/ty_seal_data.dat", Heaps::MenuResource, 0, 0);
        }
    }
}

tySealListDataManager::~tySealListDataManager() {
    if (!unk3EB0) {
        gfHeapManager::free(unk3EAC.getBuffer());
        unk3EAC.release();
    }
}

extern "C" int fn_800AD8F8(tySealListDataManager* self) {
    if (self->unk3EA8) {
        return 0;
    }
    self->unk3EA8 = false;
    self->unk3EB0 = false;
    self->unk3EAC.readRequest("/toy/seal/ty_seal_data.dat", Heaps::MenuResource, 0, 0);
    return 1;
}

bool tySealListDataManager::isLoadFinish() {
    if (!unk3EA8) {
        if (!unk3EAC.isReady()) {
            return false;
        }
        u32 size = unk3EAC.getSize();
        setData(static_cast<u8*>(unk3EAC.getBuffer()), size);
        unk3EA8 = true;
        return true;
    }
    return true;
}

extern "C" void fn_800ADD1C(tySealListDataManager* self, u32 mode, int skip);

void tySealListDataManager::setData(u8* data, u32 size) {
    utRelocate object(data, size);
    unk0 = static_cast<__typeof__(unk0)>(object.getPublicAddress("tySealList"));
    unk4 = static_cast<u32*>(object.getPublicAddress("tySealVertData"));
    unk8 = static_cast<u32*>(object.getPublicAddress("tySealVertList"));
    memset(unk2724, 0, sizeof(unk2724));
    memset(unk2B0C, 0, sizeof(unk2B0C));
    unk2EF4 = 0;
    unk2EF8 = 0;
    unk2EFC = 0;
    unk2F00 = 1;
    unk2F04 = 0;
    memset(unk2F08, 0, sizeof(unk2F08));
    do {
        if (static_cast<s32>(unk0[unk2EF4].unk0) >= 0) {
            unk2EF4++;
        }
    } while (static_cast<s32>(unk0[unk2EF4].unk0) >= 0);
    u16* flags = g_GameGlobal->m_record->m_sealData.m_flags - 1;
    if (g_GameGlobal->getDistributionType() == 0) {
        unk2F00 = 1;
    } else {
        unk2F00 = 2;
    }
    for (u32 i = 0; i < unk2EF4; i++) {
        int index = -1;
        if (gmGetSealMaxCount() > 0) {
            index = gmSeal_Id2Index(unk0[i].unk0);
        }
        if (index >= 0) {
            unk14[i] = flags[index + 1] & 0x3FF;
            unk2724[i] = !(flags[index + 1] & 0x4000);
            unk2B0C[i] = (flags[index + 1] >> 15) & 1;
            if (unk2724[i] == 1 && unk2B0C[i] == 1) {
                unk2F04++;
            }
            if (unk2B0C[i] == 1) {
                unk2EFC++;
            }
            if (unk2B0C[i] == 1 && (unk2F00 & unk0[i].unk29)) {
                unk2EF8++;
            }
        }
        unk7E4[i] = i;
    }
    for (u16 i = 0; i < unk2EF4; i++) {
        unk0[i].unk5C = unk4[i + 1];
        unk0[i].unk60 = &unk8[unk4[unk4[0] + i + 1]];
    }
    unkC = 1000;
    clearNarrow();
    unk10 = unk2EF4;
    fn_800ADD1C(this, 5, 1);
    for (u32 i = 0; i < unk2F04; i++) {
        unk2F08[i] = unk7E4[i];
    }
}

void tySealListDataManager::sortNew() {
    for (u32 i = 0; i < unk2F04; ++i) {
        unk7E4[i] = unk2F08[i];
    }
}

// Sort the sticker indices, optionally keeping only stickers available in this distribution.
extern "C" void fn_800ADD1C(tySealListDataManager* self, u32 mode, int skip) {
    switch (mode) {
    case 0:
        for (u32 i = 0; i < self->unk2EF4; i++)
            self->unk7E4[i] = self->unk0[i].unk0 - 1;
        break;
    case 1:
        for (u32 i = 0; i < self->unk2EF4; i++)
            self->unk7E4[self->unk0[i].unk58] = i;
        break;
    case 2:
        for (u32 i = 0; i < self->unk2EF4; i++)
            self->unk7E4[i] = self->unk0[i].unk0 - 1;
        break;
    case 3:
        for (u32 i = 0; i < self->unk2EF4; i++)
            self->unk7E4[i] = self->unk0[i].unk0 - 1;
        u32 b, a;
        for (u32 i = 0; i < self->unk2EF4 - 1; i++) {
            for (u32 j = self->unk2EF4 - 1; j > i; j--) {
                a = self->unk7E4[j - 1];
                b = self->unk7E4[j];
                if (self->unk0[b].unk24 > self->unk0[a].unk24) {
                    self->unk7E4[j] = a;
                    self->unk7E4[j - 1] = b;
                }
            }
        }
        break;
    case 4:
        for (u32 i = 0; i < self->unk2EF4; i++)
            self->unk7E4[i] = self->unk0[i].unk0 - 1;
        u32 d, c;
        for (u32 i = 0; i < self->unk2EF4 - 1; i++) {
            for (u32 j = self->unk2EF4 - 1; j > i; j--) {
                c = self->unk7E4[j - 1];
                d = self->unk7E4[j];
                if (self->unk14[d] > self->unk14[c]) {
                    self->unk7E4[j] = c;
                    self->unk7E4[j - 1] = d;
                }
            }
        }
        break;
    case 5:
        u32 value;
        const u8* row;
        u32 previous;
        for (u32 i = 0; i < self->unk2EF4; i++)
            self->unk7E4[i] = self->unk0[i].unk0 - 1;
        for (u32 i = 0; i < self->unk2EF4 - 1; i++) {
            for (u32 j = self->unk2EF4 - 1; j > i; j--) {
                value = self->unk7E4[j];
                // BYTES: MWCC keeps one indexed base for both flag arrays.
                row = reinterpret_cast<const u8*>(self) + value;
                if ((row[offsetof(tySealListDataManager, unk2724)] == 1 && self->unk2724[previous = self->unk7E4[j - 1]] == 0) ||
                    (row[offsetof(tySealListDataManager, unk2B0C)] == 1 && self->unk2B0C[previous = self->unk7E4[j - 1]] == 0)) {
                    self->unk7E4[j] = previous;
                    self->unk7E4[j - 1] = value;
                }
            }
        }
        break;
    case 6:
        if (g_GameGlobal->getGlobalRecordMenuDatap()->m_language == 0) {
            for (u32 i = 0; i < self->unk2EF4; i++)
                self->unk7E4[self->unk0[i].unk14 - 1] = i;
        } else {
            for (u32 i = 0; i < self->unk2EF4; i++)
                self->unk7E4[self->unk0[i].unk16 - 1] = i;
        }
        break;
    case 7:
        u32 second, first;
        for (u32 i = 0; i < self->unk2EF4; i++)
            self->unk7E4[i] = self->unk0[i].unk0 - 1;
        for (u32 i = 0; i < self->unk2EF4 - 1; i++) {
            for (u32 j = self->unk2EF4 - 1; j > i; j--) {
                first = self->unk7E4[j - 1];
                second = self->unk7E4[j];
                if (self->unk0[second].unk18 < self->unk0[first].unk18) {
                    self->unk7E4[j] = first;
                    self->unk7E4[j - 1] = second;
                }
            }
        }
        break;
    }
    if (skip == 0) {
        u32 index;
        u32 n = 0;
        for (u32 i = 0; i < self->unk2EF4; ++i) {
            index = self->unk7E4[i];
            if (self->unk2B0C[index] == 1 && (self->unk2F00 & self->unk0[index].unk29)) {
                self->unk7E4[n] = index;
                ++n;
            }
        }
        self->unk10 = n;
    } else {
        self->unk10 = self->unk2EF4;
    }
}

// Narrow the sorted list by effect category or by the new-sticker flag.
extern "C" u32 fn_800AE200(tySealListDataManager* self, int mode, int skip) {
    u32 n = 0;
    switch (mode) {
    case 0: {
        for (u32 i = 0; i < self->unk10; ++i) {
            int k = self->unk0[self->unk7E4[i]].m_effKind;
            if (k == 0 || (k >= 6 && k <= 0x17) ||
                (k >= 0x1C && k <= 0x1D) ||
                (k >= 0x2F && k <= 0x45 && k != 0x35 && k != 0x37)) {
                self->unk1784[n] = i;
                ++n;
            }
        }
        break;
    }
    case 1: {
        for (u32 i = 0; i < self->unk10; ++i) {
            int k = self->unk0[self->unk7E4[i]].m_effKind;
            if (k == 1 || (k >= 0x18 && k <= 0x1B) || k == 0x35 || k == 0x37) {
                self->unk1784[n] = i;
                ++n;
            }
        }
        break;
    }
    case 2: {
        for (u32 i = 0; i < self->unk10; ++i) {
            int k = self->unk0[self->unk7E4[i]].m_effKind;
            if (!(k == 0 || (k >= 6 && k <= 0x17) ||
                (k >= 0x1C && k <= 0x1D) ||
                (k >= 0x2F && k <= 0x45 && k != 0x35 && k != 0x37)) &&
                !(k == 1 || (k >= 0x18 && k <= 0x1B) || k == 0x35 || k == 0x37)) {
                self->unk1784[n] = i;
                ++n;
            }
        }
        break;
    }
    case 3: {
        for (u32 i = 0; i < self->unk10; ++i) {
            if (self->unk2724[self->unk7E4[i]]) {
                self->unk1784[n] = i;
                ++n;
            }
        }
        break;
    }
    }
    if (skip == 0) {
        if (g_GameGlobal->getDistributionType() == 0)
            self->unk2F00 = 1;
        else
            self->unk2F00 = 2;
        u32 dst = 0;
        for (u32 i = 0, end = n; i < end; ++i) {
            u32 selected = self->unk1784[i];
            int index = self->unk7E4[selected];
            if (self->unk2B0C[index] == 1 && (self->unk2F00 & self->unk0[index].unk29)) {
                self->unk1784[dst] = selected;
                ++dst;
            } else {
                --n;
            }
        }
    }
    self->unkC = n;
    return n;
}

void tySealListDataManager::clearNarrow() {
    for (u32 i = 0; i < unkC; ++i) {
        unk1784[i] = 0;
    }
    unkC = 0;
}

u32 tySealListDataManager::getSealList(u32 count, u32 start, void** output) {
    u32 i = 0;
    for (; i < count && i + start < unk2EF4; ++i) {
        *output++ = &unk0[unk7E4[i + start]];
    }
    return i;
}

void* tySealListDataManager::getSealDataId(u32 id) {
    if (!unk3EA8 && !unk3EB0) {
        return NULL;
    }
    for (u32 i = 0; i < unk2EF4; ++i) {
        if (id == unk0[i].unk0) {
            return &unk0[i];
        }
    }
    return NULL;
}

// Check whether any vertex of the first outline is inside the second by counting crossings to its right.
bool isPut(Vec2f* a, u32 na, Vec2f* b, u32 nb) {
    for (u32 i = 0; i < na - 1; i++) {
        Vec2f p;
        p.m_x = a[i].m_x;
        p.m_y = a[i].m_y;
        u32 count = 0;
        for (u32 j = 0; j < nb - 1; j++) {
            Vec2f v;
            v.m_x = b[j].m_x;
            v.m_y = b[j].m_y;
            Vec2f w;
            w.m_x = b[j + 1].m_x;
            w.m_y = b[j + 1].m_y;
            if (v.m_y == w.m_y && w.m_y == p.m_y) {
                float maxx = v.m_x < w.m_x ? w.m_x : v.m_x;
                if (p.m_x <= maxx) {
                    if (j == nb - 2) break;
                    u32 prev = j == 0 ? nb - 2 : j - 1;
                    float py = b[prev].m_y;
                    float ny = b[j + 2].m_y;
                    if ((py < p.m_y && ny > p.m_y) || (py > p.m_y && ny < p.m_y)) count++;
                    j++;
                }
            } else {
                float low, high;
                if (v.m_y < w.m_y) { low = v.m_y; high = w.m_y; }
                else { low = w.m_y; high = v.m_y; }
                if (p.m_y < low || p.m_y > high) continue;
                if (v.m_y == p.m_y) {
                    if (!(v.m_x < p.m_x)) {
                        float py = j == 0 ? b[nb - 2].m_y : b[j - 1].m_y;
                        if ((v.m_y < w.m_y && v.m_y > py) || (v.m_y > w.m_y && v.m_y < py)) count++;
                    }
                } else if (w.m_y == p.m_y) {
                    if (j == nb - 2) break;
                    if (w.m_x < p.m_x) { j++; continue; }
                    float ny = b[j + 2].m_y;
                    if (ny != p.m_y) {
                        if ((w.m_y < v.m_y && w.m_y > ny) || (w.m_y > v.m_y && w.m_y < ny)) count++;
                        j++;
                    }
                } else {
                    float minx, maxx;
                    if (v.m_x < w.m_x) { minx = v.m_x; maxx = w.m_x; }
                    else { minx = w.m_x; maxx = v.m_x; }
                    if (p.m_x < minx) count++;
                    else if (!(p.m_x > maxx)) {
                        if (v.m_x == w.m_x) {
                            if (p.m_x < v.m_x) count++;
                        } else {
                            float slope = (v.m_y - w.m_y) / (v.m_x - w.m_x);
                            float y = v.m_y + slope * p.m_x - slope * v.m_x;
                            if (slope < 0.0f) {
                                if (p.m_y <= y) count++;
                            } else {
                                if (p.m_y >= y) count++;
                            }
                        }
                    }
                }
            }
        }
        if ((count & 1) == 1) return true;
    }
    return false;
}

// The product of the cross products of two vectors with a direction; it is not positive when they lie on opposite
// sides of the direction's line (or on it).
static inline float sideProduct(const Vec2f& dir, const Vec2f& v1, const Vec2f& v2) {
    return (v1.m_x * dir.m_y - v1.m_y * dir.m_x) * (v2.m_x * dir.m_y - v2.m_y * dir.m_x);
}

// True when a segment of the first polyline crosses a segment of the second one.
bool isCross(Vec2f* first, u32 firstCount, Vec2f* second, u32 secondCount) {
    for (u32 i = 0; i < firstCount - 1; i++) {
        clSegment2D a;
        a.m_p0Pos.set(first[i].m_x, first[i].m_y);
        a.m_p1Pos.set(first[i + 1].m_x, first[i + 1].m_y);
        for (u32 j = 0; j < secondCount - 1; j++) {
            clSegment2D b;
            Vec2f dir;
            Vec2f v1;
            Vec2f v2;
            b.m_p0Pos.set(second[j].m_x, second[j].m_y);
            b.m_p1Pos.set(second[j + 1].m_x, second[j + 1].m_y);
            if (psMin(a.m_p0Pos.m_x, a.m_p1Pos.m_x) > psMax(b.m_p0Pos.m_x, b.m_p1Pos.m_x)) {
                continue;
            }
            if (psMin(a.m_p0Pos.m_y, a.m_p1Pos.m_y) > psMax(b.m_p0Pos.m_y, b.m_p1Pos.m_y)) {
                continue;
            }
            if (psMin(b.m_p0Pos.m_x, b.m_p1Pos.m_x) > psMax(a.m_p0Pos.m_x, a.m_p1Pos.m_x)) {
                continue;
            }
            if (psMin(b.m_p0Pos.m_y, b.m_p1Pos.m_y) > psMax(a.m_p0Pos.m_y, a.m_p1Pos.m_y)) {
                continue;
            }
            dir = a.m_p1Pos - a.m_p0Pos;
            v1 = b.m_p0Pos - a.m_p0Pos;
            v2 = b.m_p1Pos - a.m_p0Pos;
            if (sideProduct(dir, v1, v2) > 0.0f) {
                continue;
            }
            dir = b.m_p1Pos - b.m_p0Pos;
            v1 = a.m_p0Pos - b.m_p0Pos;
            v2 = a.m_p1Pos - b.m_p0Pos;
            if (sideProduct(dir, v1, v2) <= 0.0f) {
                return true;
            }
        }
    }
    return false;
}

bool isPuttingOn(Vec2f* first, u32 firstCount, Vec2f* second, u32 secondCount, bool both) {
    if (isPut(first, firstCount, second, secondCount)) {
        return true;
    }
    if (both) {
        if (isPut(second, secondCount, first, firstCount)) {
            return true;
        }
    }
    if (isCross(first, firstCount, second, secondCount)) {
        return true;
    }
    return false;
}

extern "C" void fn_800AEC70(tySealListDataManager* self) {
    for (u32 i = 0; i < self->unk2EF4; ++i) {
        gmSetFlagCountSeal(static_cast<u16>(self->unk0[i].unk0), self->unk14[i]);
        gmSetFlagReferSeal(static_cast<u16>(self->unk0[i].unk0), !self->unk2724[i]);
    }
    g_GameGlobal->m_advData->m_flags.m_unk4 = true;
}

bool tySealListDataManager::isPutChara(int chara, u32 id) {
    if (chara == 4) {
        chara = 3;
    }
    u32 mask;
    u32 flags;
    if (chara < 32) {
        mask = 1 << chara;
        flags = static_cast<__typeof__(unk0)>(getSealDataId(id))->unk1C;
    } else {
        mask = 1 << (chara - 32);
        flags = static_cast<__typeof__(unk0)>(getSealDataId(id))->unk20;
    }
    return (flags & mask) != 0;
}

u32 tySealListDataManager::getPutCharaNum(u32 id) {
    u32 count = 0;
    for (u32 chara = 0; chara < 62; ++chara) {
        if (isPutChara(chara, id)) {
            ++count;
        }
    }
    return count;
}

u32 tySealListDataManager::getPutCharaNo(u32 id, u32 index) {
    u32 count = 0;
    for (u32 chara = 0; chara < 62; ++chara) {
        if (isPutChara(chara, id)) {
            if (count == index) {
                return chara;
            }
            ++count;
        }
    }
    return 62;
}
