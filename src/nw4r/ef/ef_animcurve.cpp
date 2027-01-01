// nw4r ef_animcurve.cpp (main.dol 0x80166EFC-0x8016B680).
#include <nw4r/ef.h>

namespace nw4r {
namespace ef {

// BYTES: define the interpolation constants after the functions so the
// frame conversion constants come first in .sdata2.
namespace {
extern const f32 kFrameEpsilon;
extern const f32 kFixedPointScale;
extern const f32 kHermiteThree;
extern const f32 kHermiteTwo;
extern const f32 kHermiteSlope;
extern const f32 kHermiteNegTwo;
extern const f32 kMaxByte;
}

// HYPOTHESIS: all key records start with a frame, a value selector and
// interpolation flags for up to eight components.
typedef struct {
    u16 frame;
    u8 flag;
    u8 unk03;
    u8 interpolation[8];
} KeyPrefix;

// HYPOTHESIS: the random seed is mixed one byte at a time, starting from its
// low byte.
typedef union {
    u32 word;
    u8 bytes[4];
} CurveSeed;

// Child command record (0xA bytes): an inherit setting followed by the index of
// the child resource in the name table.
struct AnimCurveChild {
    EmitterInheritSetting mInherit; // at 0x0
    u16 mNameIndex;                 // at 0x8
};

// HYPOTHESIS: a key holds either its value or the index of a range record.
typedef struct {
    KeyPrefix key;
    union {
        AnimCurveChild child;
        u16 index;
    };
} ChildKey;

// HYPOTHESIS: texture values pack the wrap modes, the reverse flags and the
// index of the texture in the name table.
typedef struct {
    u8 wrap;
    u8 reverse;
    u16 name;
} TextureValue;

// HYPOTHESIS: a texture key holds either its value or the index of a range record.
typedef struct {
    KeyPrefix key;
    union {
        TextureValue texture;
        u16 index;
    };
} TextureKey;

// HYPOTHESIS: a random texture range also selects how the reverse flags are
// drawn.
typedef struct {
    TextureValue texture;
    u8 mode;
    u8 unk05[3];
} TextureRange;

enum CurveInterpType {
    CURVETYPE_LINEAR = 0,
    CURVETYPE_HERMITE = 1,
    CURVETYPE_STEP = 2,
};

enum KeyFlag {
    KEYFLAG_RANDOM = (1 << 0),
    KEYFLAG_RANDOMTABLE = (1 << 1),
};

enum KeyOffset {
    KEY_FLAG = 2,
    KEY_CURVETYPE = 4,
    KEY_PARAM1 = 12,
};

#define U8RANDCLAMP(val, tbl, rand)                                            \
    val = *tbl++;                                                              \
    val += *tbl++ * static_cast<s16>(rand >> 16) / 32768;                      \
    if (val < 0) {                                                             \
        val = 0;                                                               \
    }                                                                          \
    if (val > 255) {                                                           \
        val = 255;                                                             \
    }

#define HAS_SYNCRAND(header)                                                   \
    (((header)->processFlag & AnimCurveHeader::PROC_FLAG_SYNC) != 0)

// Mixes the particle, curve and key seeds into the first value of a random sequence.
inline u32 RANDOM_INIT(u16 objectSeed, u16 keySeed, u16 keyIdx, u32 keyDiv) {
    CurveSeed result;
    result.word = objectSeed * 0x3F81F635UL + keySeed * 0x30A74193UL + keyIdx * 0x371097E7UL + keyDiv * 0x7B929UL + 0x4BF53UL;
    result.bytes[2] ^= result.bytes[3];
    result.bytes[1] ^= result.bytes[2];
    result.bytes[0] ^= result.bytes[1];
    return result.word;
}

inline u32 RANDOM_NEXT(u32 prev) { return prev * 0x343FDUL + 0x269EC3UL; }
static inline void getAnimHeaders(u8 *pHead, AnimCurveHeader **header,
                                  AnimCurveKey **key, AnimCurveRandom **random,
                                  AnimCurveRandomTable **randomTable,
                                  AnimCurveNameTable **nameTable) {
    *header = reinterpret_cast<AnimCurveHeader *>(pHead);
    *key = reinterpret_cast<AnimCurveKey *>(reinterpret_cast<u8 *>(*header) +
                                            sizeof(AnimCurveHeader));
    *random = reinterpret_cast<AnimCurveRandom *>(reinterpret_cast<u8 *>(*key) +
                                                  (*header)->keyTable);
    *randomTable = reinterpret_cast<AnimCurveRandomTable *>(
        reinterpret_cast<u8 *>(*random) + (*header)->rangeTable);
    *nameTable = reinterpret_cast<AnimCurveNameTable *>(
        reinterpret_cast<u8 *>(*randomTable) + (*header)->randomTable);
}

// Scale from the age of a particle to frames of a curve that turns around at both ends.
static inline f32 getTurnScale(const AnimCurveHeader* curve, u32 life) {
    return (1.0f + (f32)(curve->frameLength - 1) * curve->loopCount) / life;
}

// Turns the age of a particle into a position on the curve and the number of finished loops.
static inline void calcTick(const u32 life, const AnimCurveHeader *header, const u32 origTick, u16 *tick, f32 *tickF32, u32 *resDiv) {
    *resDiv = 0;
    if (header->frameLength <= 1) {
        *tick = 0;
        *tickF32 = 0;
        *resDiv = origTick;
        return;
    }
    if ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) == 0 && header->loopCount <= 1) {
        if ((header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING) == 0) {
            if (origTick >= header->frameLength - 1) {
                *tick = static_cast<u16>(header->frameLength - 1);
            } else {
                *tick = static_cast<u16>(origTick);
            }
            *tickF32 = *tick;
        } else {
            *tickF32 = origTick * (static_cast<f32>(header->frameLength - 1) / (life - 1));
            if (*tickF32 > header->frameLength - 1) {
                *tickF32 = header->frameLength - 1;
            }
            *tick = static_cast<u16>(*tickF32);
        }
    } else {
        if ((header->processFlag & AnimCurveHeader::PROC_FLAG_FITTING) == 0) {
            u32 div = origTick / (header->frameLength - 1);
            *resDiv = div;
            if ((header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) == 0) {
                if ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) == 0 && div >= header->loopCount) {
                    *tick = static_cast<u16>(header->frameLength - 1);
                    *resDiv = static_cast<u8>(header->loopCount - 1);
                } else {
                    *tick = static_cast<u16>(origTick - div * (header->frameLength - 1));
                }
            } else {
                if ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) == 0 && div >= header->loopCount) {
                    if ((header->loopCount % 2) == 0) {
                        *tick = 0;
                    } else {
                        *tick = static_cast<u16>(header->frameLength - 1);
                    }
                    *resDiv = static_cast<u8>(header->loopCount - 1);
                } else {
                    if ((div % 2) == 0) {
                        *tick = static_cast<u16>(origTick - div * (header->frameLength - 1));
                    } else {
                        *tick = static_cast<u16>((header->frameLength - 1) * (div + 1) - origTick);
                    }
                }
            }
            *tickF32 = *tick;
        } else {
            if (origTick >= life - 1) {
                if ((header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) == 0 || (header->loopCount % 2) != 0) {
                    *tick = static_cast<u8>(header->frameLength - 1);
                } else {
                    *tick = 0;
                }
                *tickF32 = *tick;
                *resDiv = static_cast<u8>(header->loopCount - 1);
            } else {
                f32 rate = header->loopCount * (static_cast<f32>(header->frameLength - 1) / (life - 1));
                u32 div = static_cast<u32>(origTick * rate / (header->frameLength - 1));
                *resDiv = div;
                f32 pos = origTick * rate - div * (header->frameLength - 1);
                if ((header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) == 0) {
                    *tickF32 = pos;
                } else {
                    if ((div & 1) == 0) {
                        *tickF32 = pos;
                    } else {
                        *tickF32 = header->frameLength - 1 - pos;
                    }
                }
                *tick = static_cast<u16>(*tickF32);
            }
        }
    }
}

// MATCH-ONLY (stripped by the linker): the original pools 0.0f, the two integer conversion constants and 1.0f before the
// constants of AnimCurveExecuteU8, so the file starts with code that is not in the image.
// HYPOTHESIS: out-of-line copies of the two time helpers.
void animCurveStrippedCalcTick(u32 life, const AnimCurveHeader* header, u32 origTick, u16* tick, f32* tickF32, u32* resDiv) {
    calcTick(life, header, origTick, tick, tickF32, resDiv);
}

f32 animCurveStrippedTurnScale(const AnimCurveHeader* curve, u32 life) {
    return getTurnScale(curve, life);
}

// Finds the keys around a tick. onKey is set when the value of one key is used as is.
inline void searchKey(int &frameIdx, bool &onKey, u16 &loFrame, u16 &hiFrame,
                      int tick, f32 tickF32, u8 *ptrBase, int framesize,
                      int start, int end) {
    int lo = start;
    int hi = end;
    int md = (lo + hi) / 2;
    bool isInt = (f32)__fabs(tick - tickF32) < kFrameEpsilon;

    loFrame = *reinterpret_cast<u16 *>(ptrBase + lo * framesize);

    if (tick < loFrame) {
        frameIdx = lo;
        onKey = true;
        return;
    }

    if (tick == loFrame) {
        frameIdx = lo;

        if (lo == end) {
            onKey = true;
        } else {
            onKey = isInt;

            if (!isInt) {
                hiFrame =
                    *reinterpret_cast<u16 *>(ptrBase + (lo + 1) * framesize);
            }
        }

        return;
    }

    hiFrame = *reinterpret_cast<u16 *>(ptrBase + hi * framesize);

    if (hiFrame <= tick) {
        frameIdx = hi;
        onKey = true;
        return;
    }

    u16 mdFrame = *reinterpret_cast<u16 *>(ptrBase + md * framesize);

    while (lo < md) {
        if (tick == mdFrame) {
            frameIdx = md;
            onKey = isInt;

            if (!isInt) {
                loFrame = mdFrame;
                hiFrame = *reinterpret_cast<u16 *>(ptrBase +
                                                   (frameIdx + 1) * framesize);
            }

            return;
        }

        if (mdFrame < tick) {
            lo = md;
            loFrame = mdFrame;
        } else {
            hi = md;
            hiFrame = mdFrame;
        }

        md = (lo + hi) / 2;
        mdFrame = *reinterpret_cast<u16 *>(ptrBase + md * framesize);
    }

    frameIdx = lo;
    onKey = false;
}

static inline u8 AnimCurveInterpolate(u32 posF, u8 valL, u8 valH, u8 type) {
    switch (type & 3) {
    case CURVETYPE_LINEAR: {
        return static_cast<u8>(
            ((posF * (static_cast<int>(valH) - valL)) >> 16) + valL);
    }

    case CURVETYPE_HERMITE: {
        f32 p = posF / kFixedPointScale;

        if (type == CURVETYPE_HERMITE) {
            return static_cast<u8>(valL +
                                   (kHermiteThree - kHermiteTwo * p) * (valH - valL) * p * p);
        }

        f32 p1;
        f32 p2;

        if (((type >> 2) & 1) == 0) {
            p2 = 0;
        } else {
            p2 = kHermiteSlope;
        }

        if (((type >> 3) & 1) == 0) {
            p1 = 0;
        } else {
            p1 = kHermiteSlope;
        }

        f32 result =
            valL + (valH - valL) * p *
                       ((p1 + p2 - kHermiteTwo) * p * p + (kHermiteNegTwo * p1 - p2 + kHermiteThree) * p + p1);

        if (result < 0) {
            return 0;
        }

        if (result > kMaxByte) {
            return 255;
        }

        return static_cast<u8>(result);
    }

    case CURVETYPE_STEP: {
        return valL;
    }
    }

    return 0;
}

static inline f32 AnimCurveInterpolate(f32 posF, f32 valL, f32 valH, u8 type) {
    switch (type & 3) {
    case CURVETYPE_LINEAR: {
        return valL + (valH - valL) * posF;
    }

    case CURVETYPE_HERMITE: {
        if (type == CURVETYPE_HERMITE) {
            return valL + (kHermiteThree - kHermiteTwo * posF) * (valH - valL) * posF * posF;
        }

        f32 p2 = ((type >> 2) & 1) == 0 ? 0.0f : kHermiteSlope;
        f32 p1 = ((type >> 3) & 1) == 0 ? 0.0f : kHermiteSlope;

        f32 result = valL + (valH - valL) * posF *
                                ((p1 + p2 - kHermiteTwo) * posF * posF +
                                 (kHermiteNegTwo * p1 - p2 + kHermiteThree) * posF + p1);
        return result;
    }

    case CURVETYPE_STEP: {
        return valL;
    }
    }

    return 0;
}

static inline void CalcTurnDiv(const AnimCurveHeader *header,
                               const AnimCurveKey *key, int frameIdx, u32 *divL,
                               u32 *divH) {
    *divH = *divL;

    if ((header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) != 0 &&
        ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) != 0 ||
         header->loopCount > 1)) {
        if ((*divL % 2) == 0 && frameIdx + 1 >= key->count - 1 &&
            ((header->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) != 0 ||
             *divL < header->loopCount - 1)) {
            ++*divH;
        }

        if ((*divL % 2) != 0 && frameIdx == 0 && *divL > 0) {
            ++*divL;
        }
    }
}

void AnimCurveExecuteU8(u8 *mCmdList, u8 *target, u32 origTick, u16 randomSeed,
                        u32 life) {
    u8 enableFlag = mCmdList[3];
    int elemCount;
    u8 mask;
    for (elemCount = 8, mask = 0x80; mask; mask >>= 1, elemCount--) {
        if (enableFlag & mask) {
            break;
        }
    }
    if (elemCount == 0) {
        return;
    }

    const int KEY_END = (KEY_PARAM1 + elemCount + 1) & ~1;
    const int framesize = KEY_END;

    AnimCurveHeader *header;
    AnimCurveKey *key;
    AnimCurveRandom *random;
    AnimCurveRandomTable *randomTable;
    AnimCurveNameTable *nameTable;
    getAnimHeaders(mCmdList, &header, &key, &random, &randomTable, &nameTable);

    const int RNDRANGE_SIZE = elemCount * 2;
    const int RNDSET_SIZE = elemCount * 2;

    f32 tickF32;
    u16 tick;
    u32 divL, divH;
    calcTick(life, header, origTick, &tick, &tickF32, &divL);
    divH = divL;

    u8 *ptrBase = reinterpret_cast<u8 *>(key) + 4;
    u8 *ptrFixed;
    int frameIdx;
    bool onKey;
    u16 loFrame;
    u16 hiFrame;
    searchKey(frameIdx, onKey, loFrame, hiFrame, tick, tickF32, ptrBase,
              framesize, 0, key->count - 1);

    if (onKey) {
        ptrFixed = ptrBase + frameIdx * framesize + KEY_PARAM1;

        if (*(ptrFixed - KEY_PARAM1 + KEY_FLAG) == 0) {
            for (u8 b = mask; b; b >>= 1) {
                if ((enableFlag & b) != 0) {
                    *target = *ptrFixed++;
                }

                ++target;
            }

            return;
        } else {
            u16 randIdx = *reinterpret_cast<u16 *>(ptrFixed);
            u32 rand =
                RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
            u8 *tbl;

            if ((*(ptrFixed - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) ==
                0) {
                tbl = random->datas + randIdx * RNDRANGE_SIZE;
            } else {
                tbl = randomTable->datas +
                      ((rand >> 16) % randomTable->count) * RNDSET_SIZE;
                rand = RANDOM_NEXT(rand);
            }

            int val;
            for (u8 b = mask; b; b >>= 1) {
                if ((enableFlag & b) != 0) {
                    U8RANDCLAMP(val, tbl, rand);
                    if (!HAS_SYNCRAND(header)) {
                        rand = RANDOM_NEXT(rand);
                    }
                    *target = static_cast<u8>(val);
                }

                ++target;
            }
        }

        return;
    }

    CalcTurnDiv(header, key, frameIdx, &divL, &divH);

    u32 posF = static_cast<u32>((tickF32 - loFrame) * kFixedPointScale);
    posF /= (hiFrame - loFrame);

    u8 *ptrL = ptrBase + frameIdx * framesize + KEY_PARAM1;
    u8 *ptrH = ptrBase + (frameIdx + 1) * framesize + KEY_PARAM1;
    u8 *type = ptrBase + frameIdx * framesize + KEY_CURVETYPE;
    const bool isRandL = *(ptrL - KEY_PARAM1 + KEY_FLAG) != 0;
    const bool isRandH = *(ptrH - KEY_PARAM1 + KEY_FLAG) != 0;

    if (!isRandL && !isRandH) {
        for (u8 b = mask; b; b >>= 1) {
            if ((enableFlag & b) != 0) {
                if (*ptrL == *ptrH) {
                    *target = *ptrL;
                } else {
                    *target = AnimCurveInterpolate(posF, *ptrL, *ptrH, *type);
                }

                ptrL++;
                ptrH++;
            }

            ++type;
            ++target;
        }
    } else if (isRandL && !isRandH) {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrL);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
        u8 *tbl;

        if ((*(ptrL - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tbl = random->datas + randIdx * RNDRANGE_SIZE;
        } else {
            tbl = randomTable->datas +
                  ((rand >> 16) % randomTable->count) * RNDSET_SIZE;
            rand = RANDOM_NEXT(rand);
        }

        int val;
        for (u8 b = mask; b; b >>= 1) {
            if ((enableFlag & b) != 0) {
                U8RANDCLAMP(val, tbl, rand);
                if (!HAS_SYNCRAND(header)) {
                    rand = RANDOM_NEXT(rand);
                }
                *target = AnimCurveInterpolate(posF, static_cast<u8>(val),
                                               *ptrH, *type);
                ptrH++;
            }

            ++type;
            ++target;
        }
    } else if (!isRandL && isRandH) {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrH);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divH);
        u8 *tbl;

        if ((*(ptrH - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tbl = random->datas + randIdx * RNDRANGE_SIZE;
        } else {
            tbl = randomTable->datas +
                  ((rand >> 16) % randomTable->count) * RNDSET_SIZE;
            rand = RANDOM_NEXT(rand);
        }

        int val;
        for (u8 b = mask; b; b >>= 1) {
            if ((enableFlag & b) != 0) {
                U8RANDCLAMP(val, tbl, rand);
                if (!HAS_SYNCRAND(header)) {
                    rand = RANDOM_NEXT(rand);
                }
                *target = AnimCurveInterpolate(posF, *ptrL,
                                               static_cast<u8>(val), *type);
                ptrL++;
            }

            ++type;
            ++target;
        }
    } else {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrL);
        u32 randL = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
        u8 *tblL;

        if ((*(ptrL - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tblL = random->datas + randIdx * RNDRANGE_SIZE;
        } else {
            tblL = randomTable->datas +
                   ((randL >> 16) % randomTable->count) * RNDSET_SIZE;
            randL = RANDOM_NEXT(randL);
        }

        randIdx = *reinterpret_cast<u16 *>(ptrH);
        u32 randH = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divH);
        u8 *tblH;

        if ((*(ptrH - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tblH = random->datas + randIdx * RNDRANGE_SIZE;
        } else {
            tblH = randomTable->datas +
                   ((randH >> 16) % randomTable->count) * RNDSET_SIZE;
            randH = RANDOM_NEXT(randH);
        }

        int valL;
        int valH;
        for (u8 b = mask; b; b >>= 1) {
            if ((enableFlag & b) != 0) {
                U8RANDCLAMP(valL, tblL, randL);

                if (!HAS_SYNCRAND(header)) {
                    randL = RANDOM_NEXT(randL);
                }

                U8RANDCLAMP(valH, tblH, randH);

                if (!HAS_SYNCRAND(header)) {
                    randH = RANDOM_NEXT(randH);
                }

                *target = AnimCurveInterpolate(posF, static_cast<u8>(valL),
                                               static_cast<u8>(valH), *type);
            }

            ++type;
            ++target;
        }
    }
}

void AnimCurveExecuteF32(u8 *mCmdList, f32 *target, u32 origTick,
                         u16 randomSeed, u32 life) {
    u8 enableFlag = mCmdList[3];

    AnimCurveHeader *header;
    AnimCurveKey *key;
    AnimCurveRandom *random;
    AnimCurveRandomTable *randomTable;
    AnimCurveNameTable *nameTable;
    getAnimHeaders(mCmdList, &header, &key, &random, &randomTable, &nameTable);

    f32 tickF32;
    u16 tick;
    u32 divL, divH;
    calcTick(life, header, origTick, &tick, &tickF32, &divL);
    divH = divL;

    int elemCount;
    u8 mask;
    for (elemCount = 8, mask = 0x80; mask; mask >>= 1, elemCount--) {
        if (enableFlag & mask) {
            break;
        }
    }
    if (elemCount == 0) {
        return;
    }

    const int KEY_END = 4 * elemCount + KEY_PARAM1;
    const int RNDRANGE_SIZE = 4 * elemCount * 2;
    const int RNDSET_SIZE = 4 * elemCount * 2;
    const int framesize = KEY_END;

    u8 *ptrBase = reinterpret_cast<u8 *>(key) + 4;
    u8 *ptrFixed;
    int frameIdx;
    bool onKey;
    u16 loFrame;
    u16 hiFrame;
    searchKey(frameIdx, onKey, loFrame, hiFrame, tick, tickF32, ptrBase,
              framesize, 0, key->count - 1);

    if (onKey) {
        ptrFixed = ptrBase + frameIdx * framesize + KEY_PARAM1;

        if (*(ptrFixed - KEY_PARAM1 + KEY_FLAG) == 0) {
            f32 *fp = reinterpret_cast<f32 *>(ptrFixed);

            for (u8 b = mask; b; b >>= 1) {
                if ((enableFlag & b) != 0) {
                    *target = *fp;
                }

                ++fp;
                ++target;
            }

            return;
        } else {
            u16 randIdx = *reinterpret_cast<u16 *>(ptrFixed);
            u32 rand =
                RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
            f32 *tbl;

            if ((*(ptrFixed - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) ==
                0) {
                tbl = reinterpret_cast<f32 *>(random->datas +
                                              randIdx * RNDRANGE_SIZE);
            } else {
                tbl = reinterpret_cast<f32 *>(
                    randomTable->datas +
                    ((rand >> 16) % randomTable->count) * RNDSET_SIZE);
                rand = RANDOM_NEXT(rand);
            }

            f32 val;
            for (u8 b = mask; b; b >>= 1) {
                if ((enableFlag & b) != 0) {
                    val = *tbl++;
                    *target = *tbl++ * (rand >> 16) + val;
                    if (!HAS_SYNCRAND(header)) {
                        rand = RANDOM_NEXT(rand);
                    }
                }

                ++target;
            }
        }

        return;
    }

    CalcTurnDiv(header, key, frameIdx, &divL, &divH);

    f32 posF = static_cast<f32>(tickF32 - loFrame) / (hiFrame - loFrame);
    u8 *ptrLu8 = ptrBase + frameIdx * framesize + KEY_PARAM1;
    u8 *ptrHu8 = ptrBase + (frameIdx + 1) * framesize + KEY_PARAM1;
    f32 *ptrL = reinterpret_cast<f32 *>(ptrLu8);
    f32 *ptrH = reinterpret_cast<f32 *>(ptrHu8);
    u8 *type = ptrBase + frameIdx * framesize + KEY_CURVETYPE;
    const bool isRandL = *(ptrLu8 - KEY_PARAM1 + KEY_FLAG) != 0;
    const bool isRandH = *(ptrHu8 - KEY_PARAM1 + KEY_FLAG) != 0;

    if (!isRandL && !isRandH) {
        f32 val;
        for (u8 b = mask; b; b >>= 1) {
            if ((enableFlag & b) != 0) {
                if (*ptrL == *ptrH) {
                    val = *ptrL;
                } else {
                    val = AnimCurveInterpolate(posF, *ptrL, *ptrH, *type);
                }

                *target = val;
                ptrL++;
                ptrH++;
            }

            ++type;
            ++target;
        }
    } else if (isRandL && !isRandH) {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrLu8);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
        f32 *tbl;

        if ((*(ptrLu8 - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tbl = reinterpret_cast<f32 *>(random->datas +
                                          randIdx * RNDRANGE_SIZE);
        } else {
            tbl = reinterpret_cast<f32 *>(randomTable->datas +
                                          ((rand >> 16) % randomTable->count) *
                                              RNDSET_SIZE);
            rand = RANDOM_NEXT(rand);
        }

        f32 val;
        for (u8 b = mask; b; b >>= 1) {
            if ((enableFlag & b) != 0) {
                val = *tbl++;
                val = *tbl++ * (rand >> 16) + val;

                if (!HAS_SYNCRAND(header)) {
                    rand = RANDOM_NEXT(rand);
                }

                *target = AnimCurveInterpolate(posF, val, *ptrH, *type);
                ptrH++;
            }

            ++type;
            ++target;
        }
    } else if (!isRandL && isRandH) {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrHu8);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divH);
        f32 *tbl;

        if ((*(ptrHu8 - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tbl = reinterpret_cast<f32 *>(random->datas +
                                          randIdx * RNDRANGE_SIZE);
        } else {
            tbl = reinterpret_cast<f32 *>(randomTable->datas +
                                          ((rand >> 16) % randomTable->count) *
                                              RNDSET_SIZE);
            rand = RANDOM_NEXT(rand);
        }

        f32 val;
        for (u8 b = mask; b; b >>= 1) {
            if ((enableFlag & b) != 0) {
                val = *tbl++;
                val = *tbl++ * (rand >> 16) + val;

                if (!HAS_SYNCRAND(header)) {
                    rand = RANDOM_NEXT(rand);
                }

                *target = AnimCurveInterpolate(posF, *ptrL, val, *type);
                ptrL++;
            }

            ++type;
            ++target;
        }
    } else {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrLu8);
        u32 randL = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
        f32 *tblL;

        if ((*(ptrLu8 - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tblL = reinterpret_cast<f32 *>(random->datas +
                                           randIdx * RNDRANGE_SIZE);
        } else {
            tblL = reinterpret_cast<f32 *>(
                randomTable->datas +
                ((randL >> 16) % randomTable->count) * RNDSET_SIZE);
            randL = RANDOM_NEXT(randL);
        }

        randIdx = *reinterpret_cast<u16 *>(ptrHu8);
        u32 randH = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divH);
        f32 *tblH;

        if ((*(ptrHu8 - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tblH = reinterpret_cast<f32 *>(random->datas +
                                           randIdx * RNDRANGE_SIZE);
        } else {
            tblH = reinterpret_cast<f32 *>(
                randomTable->datas +
                ((randH >> 16) % randomTable->count) * RNDSET_SIZE);
            randH = RANDOM_NEXT(randH);
        }

        f32 valL;
        f32 valH;
        for (u8 b = mask; b; b >>= 1) {
            if ((enableFlag & b) != 0) {
                valL = *tblL++;
                valL = *tblL++ * (randL >> 16) + valL;

                if (!HAS_SYNCRAND(header)) {
                    randL = RANDOM_NEXT(randL);
                }

                valH = *tblH++;
                valH = *tblH++ * (randH >> 16) + valH;

                if (!HAS_SYNCRAND(header)) {
                    randH = RANDOM_NEXT(randH);
                }

                *target = AnimCurveInterpolate(posF, valL, valH, *type);
            }

            ++type;
            ++target;
        }
    }
}

void AnimCurveExecuteRotate(u8 *mCmdList, f32 *target, u32 origTick,
                            u16 randomSeed, u32 life) {
    AnimCurveHeader *header;
    AnimCurveKey *key;
    AnimCurveRandom *random;
    AnimCurveRandomTable *randomTable;
    AnimCurveNameTable *nameTable;
    getAnimHeaders(mCmdList, &header, &key, &random, &randomTable, &nameTable);

    f32 tickF32;
    u16 tick;
    u32 divL, divH;
    calcTick(life, header, origTick, &tick, &tickF32, &divL);
    divH = divL;

    enum {
        KEY_END = 4 * 3 + KEY_PARAM1,
        RANDKEY_DIRECTION = 4 * 3 * 2,
        RNDRANGE_SIZE = 4 * 3 * 2 + 4,
        RNDSET_SIZE = 4 * 3 * 2 + 4,
        framesize = KEY_END,
    };

    u8 *ptrBase = reinterpret_cast<u8 *>(key) + 4;
    u8 *ptrFixed;
    int frameIdx;
    bool onKey;
    u16 loFrame;
    u16 hiFrame;
    searchKey(frameIdx, onKey, loFrame, hiFrame, tick, tickF32, ptrBase,
              framesize, 0, key->count - 1);

    if (onKey) {
        ptrFixed = ptrBase + frameIdx * framesize + KEY_PARAM1;

        if (*(ptrFixed - KEY_PARAM1 + KEY_FLAG) == 0) {
            f32 *fp = reinterpret_cast<f32 *>(ptrFixed);

            for (int i = 0; i < 3; ++i) {
                *target = *fp++;

                ++target;
            }

            return;
        } else {
            u16 randIdx = *reinterpret_cast<u16 *>(ptrFixed);
            u32 rand =
                RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
            f32 *tbl;

            if ((*(ptrFixed - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) ==
                0) {
                tbl = reinterpret_cast<f32 *>(random->datas +
                                              randIdx * RNDRANGE_SIZE);
            } else {
                tbl = reinterpret_cast<f32 *>(
                    randomTable->datas +
                    ((rand >> 16) % randomTable->count) * RNDSET_SIZE);
                rand = RANDOM_NEXT(rand);
            }

            bool dir = false;

            if (*(reinterpret_cast<u8 *>(tbl) + RANDKEY_DIRECTION)) {
                if ((rand & 0x10000) == 0) {
                    dir = true;
                }

                rand = RANDOM_NEXT(rand);
            }

            f32 val;
            val = *tbl++;
            val = *tbl++ * (rand >> 16) + val;
            if (dir) {
                val = -val;
            }
            target[0] = val;
            if (!HAS_SYNCRAND(header)) {
                rand = RANDOM_NEXT(rand);
            }

            val = *tbl++;
            val = *tbl++ * (rand >> 16) + val;
            if (dir) {
                val = -val;
            }
            target[1] = val;
            if (!HAS_SYNCRAND(header)) {
                rand = RANDOM_NEXT(rand);
            }

            val = *tbl++;
            val = *tbl++ * (rand >> 16) + val;
            if (dir) {
                val = -val;
            }
            target[2] = val;
            if (!HAS_SYNCRAND(header)) {
                rand = RANDOM_NEXT(rand);
            }
        }

        return;
    }

    CalcTurnDiv(header, key, frameIdx, &divL, &divH);

    f32 posF = static_cast<f32>(tickF32 - loFrame) / (hiFrame - loFrame);
    u8 *ptrLu8 = ptrBase + frameIdx * framesize + KEY_PARAM1;
    u8 *ptrHu8 = ptrBase + (frameIdx + 1) * framesize + KEY_PARAM1;
    f32 *ptrL = reinterpret_cast<f32 *>(ptrLu8);
    f32 *ptrH = reinterpret_cast<f32 *>(ptrHu8);
    u8 *type = ptrBase + frameIdx * framesize + KEY_CURVETYPE;
    const bool isRandL = *(ptrLu8 - KEY_PARAM1 + KEY_FLAG) != 0;
    const bool isRandH = *(ptrHu8 - KEY_PARAM1 + KEY_FLAG) != 0;

    if (!isRandL && !isRandH) {
        f32 val;
        for (int i = 0; i < 3; ++i) {
            if (*ptrL == *ptrH) {
                val = *ptrL;
            } else {
                val = AnimCurveInterpolate(posF, *ptrL, *ptrH, *type);
            }

            *target = val;

            ++target;
            ++ptrL;
            ++ptrH;
            ++type;
        }
    } else if (isRandL && !isRandH) {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrLu8);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
        f32 *tbl;

        if ((*(ptrLu8 - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tbl = reinterpret_cast<f32 *>(random->datas +
                                          randIdx * RNDRANGE_SIZE);
        } else {
            tbl = reinterpret_cast<f32 *>(randomTable->datas +
                                          ((rand >> 16) % randomTable->count) *
                                              RNDSET_SIZE);
            rand = RANDOM_NEXT(rand);
        }

        f32 val;
        bool dir = false;

        if (*(reinterpret_cast<u8 *>(tbl) + RANDKEY_DIRECTION)) {
            if ((rand & 0x10000) == 0) {
                dir = true;
            }

            rand = RANDOM_NEXT(rand);
        }

        for (int i = 0; i < 3; ++i) {
            val = *tbl++;
            val = *tbl++ * (rand >> 16) + val;

            if (dir) {
                val = -val;
            }

            *target = AnimCurveInterpolate(posF, val, *ptrH, *type);

            ++target;
            ++type;

            if (!HAS_SYNCRAND(header)) {
                rand = RANDOM_NEXT(rand);
            }
            ++ptrH;
        }
    } else if (!isRandL && isRandH) {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrHu8);
        u32 rand = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divH);
        f32 *tbl;

        if ((*(ptrHu8 - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tbl = reinterpret_cast<f32 *>(random->datas +
                                          randIdx * RNDRANGE_SIZE);
        } else {
            tbl = reinterpret_cast<f32 *>(randomTable->datas +
                                          ((rand >> 16) % randomTable->count) *
                                              RNDSET_SIZE);
            rand = RANDOM_NEXT(rand);
        }

        bool dir = false;

        if (*(reinterpret_cast<u8 *>(tbl) + RANDKEY_DIRECTION)) {
            if ((rand & 0x10000) == 0) {
                dir = true;
            }

            rand = RANDOM_NEXT(rand);
        }

        f32 val;
        for (int i = 0; i < 3; ++i) {
            val = *tbl++;
            val = *tbl++ * (rand >> 16) + val;

            if (dir) {
                val = -val;
            }

            *target = AnimCurveInterpolate(posF, *ptrL, val, *type);

            ++target;
            ++type;
            ++ptrL;

            if (!HAS_SYNCRAND(header)) {
                rand = RANDOM_NEXT(rand);
            }
        }
    } else {
        u16 randIdx = *reinterpret_cast<u16 *>(ptrLu8);
        u32 randL = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divL);
        f32 *tblL;

        if ((*(ptrLu8 - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tblL = reinterpret_cast<f32 *>(random->datas +
                                           randIdx * RNDRANGE_SIZE);
        } else {
            tblL = reinterpret_cast<f32 *>(
                randomTable->datas +
                ((randL >> 16) % randomTable->count) * RNDSET_SIZE);
            randL = RANDOM_NEXT(randL);
        }

        randIdx = *reinterpret_cast<u16 *>(ptrHu8);
        u32 randH = RANDOM_INIT(randomSeed, header->randomSeed, randIdx, divH);
        f32 *tblH;

        if ((*(ptrHu8 - KEY_PARAM1 + KEY_FLAG) & KEYFLAG_RANDOMTABLE) == 0) {
            tblH = reinterpret_cast<f32 *>(random->datas +
                                           randIdx * RNDRANGE_SIZE);
        } else {
            tblH = reinterpret_cast<f32 *>(
                randomTable->datas +
                ((randH >> 16) % randomTable->count) * RNDSET_SIZE);
            randH = RANDOM_NEXT(randH);
        }

        bool dirL = false;

        if (*(reinterpret_cast<u8 *>(tblL) + RANDKEY_DIRECTION)) {
            if ((randL & 0x10000) == 0) {
                dirL = true;
            }

            randL = RANDOM_NEXT(randL);
        }

        bool dirH = false;

        if (*(reinterpret_cast<u8 *>(tblH) + RANDKEY_DIRECTION)) {
            if ((randH & 0x10000) == 0) {
                dirH = true;
            }

            randH = RANDOM_NEXT(randH);
        }

        f32 valL;
        f32 valH;
        for (int i = 0; i < 3; ++i) {
            valL = *tblL++;
            valL = *tblL++ * (randL >> 16) + valL;

            if (dirL) {
                valL = -valL;
            }

            valH = *tblH++;
            valH = *tblH++ * (randH >> 16) + valH;

            if (dirH) {
                valH = -valH;
            }

            *target = AnimCurveInterpolate(posF, valL, valH, *type);

            ++target;
            ++type;

            if (!HAS_SYNCRAND(header)) {
                randL = RANDOM_NEXT(randL);
                randH = RANDOM_NEXT(randH);
            }
        }
    }
}

void AnimCurveExecuteTexture(u8* pCmdList, Particle* pParticle, u32 tick,
                             u16 seed, u32 life) {
    AnimCurveHeader* header = ResAnimCurve(pCmdList).ptr();
    AnimCurveKey* keys = (AnimCurveKey*)(header + 1);
    AnimCurveRandom* ranges = (AnimCurveRandom*)((u8*)keys + header->keyTable);
    AnimCurveRandomTable* random = (AnimCurveRandomTable*)((u8*)ranges + header->rangeTable);
    AnimCurveNameTable* names = (AnimCurveNameTable*)((u8*)random + header->randomTable);
    u32 loop = 0;
    u16 frame;
    int lo;
    int hi;
    int mid;
    u16 current;
    {
        // MATCH-ONLY: the const view keeps this block apart from the later header reads.
        const AnimCurveHeader* curve = header;
        if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && curve->loopCount <= 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
                if (tick >= curve->frameLength) {
                    frame = curve->frameLength;
                } else {
                    frame = tick;
                }
            } else {
                frame = curve->frameLength * tick / life;
            }
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                loop = tick / curve->frameLength;
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    frame = curve->frameLength;
                    loop = (u8)(curve->loopCount - 1);
                } else {
                    frame = tick - loop * curve->frameLength;
                }
            } else {
                int span = curve->frameLength - 1;
                loop = tick / span;
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    if (curve->loopCount % 2 == 0) {
                        frame = 0;
                    } else {
                        frame = (u8)span;
                    }
                    loop = (u8)(curve->loopCount - 1);
                } else if (loop % 2 == 0) {
                    frame = tick - loop * span;
                } else {
                    frame = span * (loop + 1) - tick;
                }
            }
        } else if (tick >= life) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || curve->loopCount % 2 != 0) {
                frame = curve->frameLength;
            } else {
                frame = 0;
            }
            loop = (u8)(curve->loopCount - 1);
        } else if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            f32 scale = curve->loopCount * ((f32)curve->frameLength / life);
            // MATCH-ONLY: a separate count fixes the float registers.
            u32 count = (u32)(tick * scale / curve->frameLength);
            loop = count;
            frame = (u16)(tick * scale - count * curve->frameLength);
        } else {
            f32 scale = getTurnScale(curve, life);
            u32 fitted = (u32)(tick * scale);
            loop = fitted / (curve->frameLength - 1);
            if (loop >= curve->loopCount) {
                if (curve->loopCount % 2 == 0) {
                    frame = 0;
                } else {
                    frame = (u8)(curve->frameLength - 1);
                }
                loop = (u8)(curve->loopCount - 1);
            } else if (loop % 2 == 0) {
                frame = fitted - loop * (curve->frameLength - 1);
            } else {
                frame = (curve->frameLength - 1) * (loop + 1) - fitted;
            }
        }

    }
    TextureData** target;
    int layer;
    switch (header->kindType) {
    case 14:
        target = &pParticle->mParameter.mTexture[0];
        layer = 0;
        break;
    case 15:
        target = &pParticle->mParameter.mTexture[1];
        layer = 1;
        break;
    case 16:
        target = &pParticle->mParameter.mTexture[2];
        layer = 2;
        break;
    default:
        return;
    }

    TextureKey* records = (TextureKey*)keys->datas;
    lo = 0;
    hi = keys->count - 1;
    mid = (lo + hi) / 2;
    int index;
    // MATCH-ONLY: the original search takes this as a constant argument.
    bool first = false;
    do {
        if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
            index = 0;
            break;
        }
        if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
            index = hi;
            break;
        }
        current = records[mid].key.frame;
        while (lo < mid) {
            if ((int)frame == current) {
                lo = mid;
            } else {
                if ((int)current < frame) {
                    lo = mid;
                }
                if ((int)current >= frame) {
                    hi = mid;
                }
            }
            mid = (lo + hi) / 2;
            current = records[mid].key.frame;
        }
        index = lo;
    } while (0);
    TextureKey* record = &records[index];
    u16 name;
    u8 wrap;
    u8 reverse;
    if (record->key.flag == 0) {
        name = record->texture.name;
        wrap = record->texture.wrap;
        reverse = record->texture.reverse;
    } else {
        u16 index = record->index;
        CurveSeed h;
        h.word = (seed * 0x3F81F635 + header->randomSeed * 0x30A74193) +
             (loop * 0x7B929 + index * 0x371097E7) + 0x4BF53;
        h.bytes[2] ^= h.bytes[3];
        h.bytes[1] ^= h.bytes[2];
        h.bytes[0] ^= h.bytes[1];
        if (!(record->key.flag & 2)) {
            TextureRange* range = &((TextureRange*)ranges->datas)[index];
            name = range->texture.name;
            wrap = range->texture.wrap;
            reverse = range->texture.reverse;
            switch (range->mode) {
            case 1:
                reverse = (reverse & 2) | ((h.word >> 16) & 1);
                break;
            case 2:
                reverse = (reverse & 1) | ((h.word >> 16) & 2);
                break;
            case 3:
                reverse = (h.word >> 16) & 3;
                break;
            }
        } else {
            TextureValue* value = &((TextureValue*)random->datas)[(h.word >> 16) % random->count];
            name = value->name;
            wrap = value->wrap;
            reverse = value->reverse;
        }
    }
    *target = (TextureData*)names->datas[name].work;
    pParticle->mParameter.mTextureWrap &= ~(15 << (layer * 4));
    pParticle->mParameter.mTextureWrap |= (wrap & 15) << (layer * 4);
    pParticle->mParameter.mTextureReverse &= ~(3 << (layer * 2));
    pParticle->mParameter.mTextureReverse |= (reverse & 3) << (layer * 2);
}

void createChild(u8* pCmdList, u16 seed, AnimCurveHeader* header,
                 AnimCurveNameTable* names, AnimCurveRandomTable* random,
                 Particle* pParticle, u32 loop) {
    ChildKey* record = (ChildKey*)pCmdList;
    AnimCurveChild* child;
    if (record->key.flag == 0) {
        child = &record->child;
    } else {
        u16 index = record->index;
        CurveSeed h;
        h.word = 0x4BF53 + ((loop * 0x7B929 + index * 0x371097E7) +
                           (seed * 0x3F81F635 + header->randomSeed * 0x30A74193));
        h.bytes[2] ^= h.bytes[3];
        h.bytes[1] ^= h.bytes[2];
        h.bytes[0] ^= h.bytes[1];
        // HYPOTHESIS: child curves only support direct or random records.
        if (record->key.flag & 2) {
            if (!random->count) {
                return;
            }
            child = &((AnimCurveChild*)random->datas)[(h.word >> 16) % random->count];
        }
    }
    EmitterResource* resource = (EmitterResource*)names->datas[child->mNameIndex].work;
    if (resource) {
        if (child->mInherit.type == 0) {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddParticleCreation(
                    &child->mInherit, pParticle, resource, pParticle->mCalcRemain);
        } else {
            pParticle->mParticleManager->mManagerEM->mManagerEF->mManagerES
                ->mCreationQueue.AddEmitterCreation(
                    &child->mInherit, pParticle, resource, pParticle->mCalcRemain);
        }
    }
}

void AnimCurveExecuteChild(u8* pCmdList, Particle* pParticle, u32 tick,
                           u16 seed, u32 life) {
    AnimCurveHeader* header = ResAnimCurve(pCmdList).ptr();
    AnimCurveKey* keys = (AnimCurveKey*)(header + 1);
    AnimCurveRandomTable* random = (AnimCurveRandomTable*)((u8*)keys + header->keyTable + header->rangeTable);
    AnimCurveNameTable* names = (AnimCurveNameTable*)((u8*)random + header->randomTable);
    u16 frame;
    u32 loop;
    u16 nextFrame;
    u32 nextLoop;
    int i;
    ChildKey* key;
    int index;
    loop = 0;
    bool lastTurn = false;
    int lo, hi, mid;
    {
        // MATCH-ONLY: the const view keeps this block apart from the later header reads.
        const AnimCurveHeader* curve = header;
        if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && curve->loopCount <= 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
                if (tick >= curve->frameLength) {
                    frame = curve->frameLength;
                } else {
                    frame = tick;
                }
            } else {
                frame = curve->frameLength * tick / life;
            }
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                loop = tick / curve->frameLength;
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    frame = curve->frameLength;
                    loop = (u8)(curve->loopCount - 1);
                } else {
                    frame = tick - loop * curve->frameLength;
                }
            } else {
                loop = tick / (curve->frameLength - 1);
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && loop >= curve->loopCount) {
                    if (curve->loopCount % 2 == 0) {
                        if (loop == curve->loopCount && tick % (curve->frameLength - 1) == 0) {
                            lastTurn = true;
                        }
                        frame = 0;
                    } else {
                        frame = (u8)(curve->frameLength - 1);
                    }
                    loop = (u8)(curve->loopCount - 1);
                } else if (loop % 2 == 0) {
                    frame = tick - loop * (curve->frameLength - 1);
                } else {
                    frame = (curve->frameLength - 1) * (loop + 1) - tick;
                }
            }
        } else if (tick >= life) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || curve->loopCount % 2 != 0) {
                frame = curve->frameLength;
            } else {
                frame = 0;
            }
            loop = (u8)(curve->loopCount - 1);
        } else if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            f32 scale = curve->loopCount * ((f32)curve->frameLength / life);
            // MATCH-ONLY: a separate count fixes the float registers.
            u32 count = (u32)(tick * scale / curve->frameLength);
            loop = count;
            frame = (u16)(tick * scale - count * curve->frameLength);
        } else {
            f32 scale = getTurnScale(curve, life);
            u32 fitted = (u32)(tick * scale);
            loop = fitted / (curve->frameLength - 1);
            if (loop >= curve->loopCount) {
                if (curve->loopCount % 2 == 0) {
                    if (tick == life - 1) {
                        lastTurn = true;
                    }
                    frame = 0;
                } else {
                    frame = (u8)(curve->frameLength - 1);
                }
                loop = (u8)(curve->loopCount - 1);
            } else if (loop % 2 == 0) {
                frame = fitted - loop * (curve->frameLength - 1);
            } else {
                frame = (curve->frameLength - 1) * (loop + 1) - fitted;
            }
        }
    }

    nextLoop = 0;
    {
        const AnimCurveHeader* curve = header;
        f32 position;
        if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && curve->loopCount <= 1) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
                if ((tick + 1) >= curve->frameLength) {
                    nextFrame = curve->frameLength;
                    // MATCH-ONLY: this unused value keeps the stack slots in order.
                    position = nextFrame;
                } else {
                    nextFrame = (tick + 1);
                }
            } else {
                nextFrame = curve->frameLength * (tick + 1) / life;
            }
        } else if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_FITTING)) {
            if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
                nextLoop = (tick + 1) / curve->frameLength;
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && nextLoop >= curve->loopCount) {
                    nextFrame = curve->frameLength;
                    nextLoop = (u8)(curve->loopCount - 1);
                } else {
                    nextFrame = (tick + 1) - nextLoop * curve->frameLength;
                }
            } else {
                nextLoop = (tick + 1) / (curve->frameLength - 1);
                if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_INFLOOP) && nextLoop >= curve->loopCount) {
                    if (curve->loopCount % 2 == 0) {
                        nextFrame = 0;
                    } else {
                        nextFrame = (u8)(curve->frameLength - 1);
                    }
                    nextLoop = (u8)(curve->loopCount - 1);
                } else if (nextLoop % 2 == 0) {
                    nextFrame = (tick + 1) - nextLoop * (curve->frameLength - 1);
                } else {
                    nextFrame = (curve->frameLength - 1) * (nextLoop + 1) - 1 - tick;
                }
            }
        } else if ((tick + 1) >= life) {
            if (!(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN) || curve->loopCount % 2 != 0) {
                nextFrame = curve->frameLength;
            } else {
                nextFrame = 0;
            }
            nextLoop = (u8)(curve->loopCount - 1);
        } else if (curve->frameLength <= 1 || !(curve->processFlag & AnimCurveHeader::PROC_FLAG_TURN)) {
            f32 scale = curve->loopCount * ((f32)curve->frameLength / life);
            nextLoop = (u32)((tick + 1) * scale / curve->frameLength);
            position = (tick + 1) * scale - nextLoop * curve->frameLength;
            nextFrame = (u16)position;
        } else {
            f32 scale = getTurnScale(curve, life);
            u32 fitted = (u32)((tick + 1) * scale);
            nextLoop = fitted / (curve->frameLength - 1);
            if (nextLoop >= curve->loopCount) {
                if (curve->loopCount % 2 == 0) {
                    nextFrame = 0;
                } else {
                    nextFrame = (u8)(curve->frameLength - 1);
                }
                nextLoop = (u8)(curve->loopCount - 1);
            } else if (nextLoop % 2 == 0) {
                nextFrame = fitted - nextLoop * (curve->frameLength - 1);
            } else {
                nextFrame = (curve->frameLength - 1) * (nextLoop + 1) - fitted;
            }
        }
    }

    // MATCH-ONLY: widened once, before the loop counts are compared.
    u32 end = nextFrame;
    ChildKey* records = (ChildKey*)keys->datas;
    if (loop == nextLoop) {
        if (frame == end) {
            if (!lastTurn) {
                return;
            }
            nextFrame = 1;
        }
        if (frame < nextFrame) {
            lo = 0;
            hi = keys->count - 1;
            mid = (lo + hi) / 2;
            // MATCH-ONLY: the original search takes this as a constant argument.
            bool first = true;
            do {
                if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                    index = 0;
                    break;
                }
                if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                    index = hi;
                    break;
                }
                u16 current = records[mid].key.frame;
                while (lo < mid) {
                    if ((int)frame == current) {
                        hi = mid;
                    } else {
                        if ((int)current < frame) {
                            lo = mid;
                        }
                        if ((int)current >= frame) {
                            hi = mid;
                        }
                    }
                    mid = (lo + hi) / 2;
                    current = records[mid].key.frame;
                }
                index = lo;
            } while (0);
            for (i = index; i < keys->count; ++i) {
                ChildKey* record = &records[i];
                if (record->key.frame < frame) {
                    continue;
                }
                if (nextFrame <= record->key.frame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        } else {
            lo = 0;
            hi = keys->count - 1;
            mid = (lo + hi) / 2;
            bool first = false;
            do {
                if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                    index = 0;
                    break;
                }
                if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                    index = hi;
                    break;
                }
                u16 current = records[mid].key.frame;
                while (lo < mid) {
                    if ((int)frame == current) {
                        lo = mid;
                    } else {
                        if ((int)current < frame) {
                            lo = mid;
                        }
                        if ((int)current >= frame) {
                            hi = mid;
                        }
                    }
                    mid = (lo + hi) / 2;
                    current = records[mid].key.frame;
                }
                index = lo;
            } while (0);
            for (i = index; i >= 0; --i) {
                ChildKey* record = &records[i];
                if (frame < record->key.frame) {
                    continue;
                }
                if (record->key.frame <= nextFrame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
    } else if (header->processFlag & AnimCurveHeader::PROC_FLAG_TURN) {
        // The endpoint belongs to the return pass.
        if (!(loop & 1)) {
            lo = 0;
            hi = keys->count - 1;
            mid = (lo + hi) / 2;
            bool first = true;
            do {
                if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                    index = 0;
                    break;
                }
                if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                    index = hi;
                    break;
                }
                u16 current = records[mid].key.frame;
                while (lo < mid) {
                    if ((int)frame == current) {
                        hi = mid;
                    } else {
                        if ((int)current < frame) {
                            lo = mid;
                        }
                        if ((int)current >= frame) {
                            hi = mid;
                        }
                    }
                    mid = (lo + hi) / 2;
                    current = records[mid].key.frame;
                }
                index = lo;
            } while (0);
            for (i = index; i < keys->count; ++i) {
                ChildKey* record = &records[i];
                if (record->key.frame < frame) {
                    continue;
                }
                if (record->key.frame == header->frameLength - 1) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        } else {
            lo = 0;
            hi = keys->count - 1;
            mid = (lo + hi) / 2;
            bool first = false;
            do {
                if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                    index = 0;
                    break;
                }
                if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                    index = hi;
                    break;
                }
                u16 current = records[mid].key.frame;
                while (lo < mid) {
                    if ((int)frame == current) {
                        lo = mid;
                    } else {
                        if ((int)current < frame) {
                            lo = mid;
                        }
                        if ((int)current >= frame) {
                            hi = mid;
                        }
                    }
                    mid = (lo + hi) / 2;
                    current = records[mid].key.frame;
                }
                index = lo;
            } while (0);
            for (i = index; i >= 0; --i) {
                ChildKey* record = &records[i];
                if (frame < record->key.frame) {
                    continue;
                }
                if (record->key.frame == 0) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
        for (u32 pass = loop + 1; pass < nextLoop; ++pass) {
            if (!(loop & 1)) {
                i = 0;
                key = records;
                for (; i < keys->count; ++key, ++i) {
                    ChildKey* record = key;
                    if (record->key.frame == header->frameLength - 1) {
                        break;
                    }
                    createChild((u8*)record, seed, header, names, random, pParticle, loop);
                }
            } else {
                i = keys->count - 1;
                ChildKey* record = &records[i];
                for (; i >= 0; --record, --i) {
                    if (record->key.frame == 0) {
                        break;
                    }
                    createChild((u8*)record, seed, header, names, random, pParticle, loop);
                }
            }
        }
        if (!(nextLoop & 1)) {
            for (i = 0; i < keys->count; ++i) {
                ChildKey* record = &records[i];
                if (nextFrame <= record->key.frame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        } else {
            i = keys->count - 1;
            ChildKey* record = &records[i];
            for (; i >= 0; --record, --i) {
                if (nextFrame >= record->key.frame) {
                    break;
                }
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
    } else {
        lo = 0;
        hi = keys->count - 1;
        mid = (lo + hi) / 2;
        bool first = true;
        do {
            if ((int)frame < records[0].key.frame || ((int)frame == records[0].key.frame && first)) {
                index = 0;
                break;
            }
            if (records[hi].key.frame < (int)frame || ((int)frame == records[hi].key.frame && !first)) {
                index = hi;
                break;
            }
            u16 current = records[mid].key.frame;
            while (lo < mid) {
                if ((int)frame == current) {
                    hi = mid;
                } else {
                    if ((int)current < frame) {
                        lo = mid;
                    }
                    if ((int)current >= frame) {
                        hi = mid;
                    }
                }
                mid = (lo + hi) / 2;
                current = records[mid].key.frame;
            }
            index = lo;
        } while (0);
        for (i = index; i < keys->count; ++i) {
            ChildKey* record = &records[i];
            if (record->key.frame < frame) {
                continue;
            }
            createChild((u8*)record, seed, header, names, random, pParticle, loop);
        }
        for (u32 pass = loop + 1; pass < nextLoop; ++pass) {
            i = 0;
            key = records;
            for (; i < keys->count; ++key, ++i) {
                ChildKey* record = key;
                createChild((u8*)record, seed, header, names, random, pParticle, loop);
            }
        }
        for (i = 0; i < keys->count; ++i) {
            ChildKey* record = &records[i];
            if (nextFrame <= record->key.frame) {
                break;
            }
            createChild((u8*)record, seed, header, names, random, pParticle, loop);
        }
    }
}

namespace {
const f32 kFrameEpsilon = 1.1920928955078125e-7f;
const f32 kFixedPointScale = 65536.0f;
const f32 kHermiteThree = 3.0f;
const f32 kHermiteTwo = 2.0f;
const f32 kHermiteSlope = 1.5f;
const f32 kHermiteNegTwo = -2.0f;
const f32 kMaxByte = 255.0f;
}

} // namespace ef
} // namespace nw4r
