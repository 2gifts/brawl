#include "revolution.h"
#include "revolution/thp.h"

// the game declares this as a plain c++ function (void*, void*, u32), so the symbol is mangled.
// that is why this unit is a .cpp even though the rest of the sdk is c.

// pulls the next adpcm nibble out of the stream, sign extended but not scaled yet.
static inline s32 GetNewSample(THPAudioDecodeInfo* info) {
    s32 sample;

    // every 16 nibbles there is a new header byte (predictor index + scale)
    if (!(info->offsetNibbles & 0x0f)) {
        info->predictor = (u8)((*(info->encodeData) & 0x70) >> 4);
        info->scale = (u8)((*(info->encodeData) & 0xF));
        info->encodeData++;
        info->offsetNibbles += 2;
    }

    if (info->offsetNibbles & 0x1) {
        sample = (s32)((*(info->encodeData) & 0xF) << 28) >> 28;
        info->encodeData++;
    }
    else {
        sample = (s32)((*(info->encodeData) & 0xF0) << 24) >> 28;
    }

    info->offsetNibbles++;
    return sample;
}

static inline void Initialize(THPAudioDecodeInfo* info, u8* ptr) {
    info->encodeData = ptr;
    info->offsetNibbles = 2;
    info->predictor = (u8)((*(info->encodeData) & 0x70) >> 4);
    info->scale = (u8)((*(info->encodeData) & 0xF));
    info->encodeData++;
}

u32 THPAudioDecode(void *dst, void *src, u32 flag) {
    s16 *audioBuffer = (s16 *)dst;
    u8 *audioFrame = (u8 *)src;
    THPAudioRecordHeader *header;
    THPAudioDecodeInfo decInfo;
    u8 *left, *right;
    s16 *decLeftPtr, *decRightPtr;
    s16 yn1, yn2;
    s32 i;
    s32 step;
    s32 sample;
    s64 yn;

    if (audioBuffer == NULL || audioFrame == NULL) {
        return 0;
    }

    header = (THPAudioRecordHeader*)audioFrame;
    left = audioFrame + sizeof(THPAudioRecordHeader);
    right = left + header->offsetNextChannel;

    if ((s32)flag == 1) {
        decRightPtr = audioBuffer;
        decLeftPtr = audioBuffer + header->sampleSize;
        step = 1;
    }
    else {
        decRightPtr = audioBuffer;
        decLeftPtr = audioBuffer + 1;
        step = 2;
    }

    if (header->offsetNextChannel == 0) {
        Initialize(&decInfo, left);

        yn1 = header->lYn1;
        yn2 = header->lYn2;

        for (i = 0; i < header->sampleSize; i++) {
            // ((yn1 * c0 + yn2 * c1 + new) * 32 + 0x8000) >> 16 in 64 bit, saturated to s32 first
            sample = GetNewSample(&decInfo);
            yn  = header->lCoef[decInfo.predictor][1] * yn2;
            yn += header->lCoef[decInfo.predictor][0] * yn1;
            yn += (sample << decInfo.scale) << 11;
            yn <<= 5;
            yn += 0x8000;

            if (yn > 0x7FFFFFFFLL) {
                yn = 0x7FFFFFFFLL;
            }

            if (yn < -0x80000000LL) {
                yn = -0x80000000LL;
            }

            *decLeftPtr = (s16)(yn >> 16);
            decLeftPtr += step;
            *decRightPtr = (s16)(yn >> 16);
            decRightPtr += step;
            yn2 = yn1;
            yn1 = (s16)(yn >> 16);
        }
    }
    else {
        Initialize(&decInfo, left);

        yn1 = header->lYn1;
        yn2 = header->lYn2;

        for (i = 0 ; i < header->sampleSize ; i++) {
            sample = GetNewSample(&decInfo);
            yn  = header->lCoef[decInfo.predictor][1] * yn2;
            yn += header->lCoef[decInfo.predictor][0] * yn1;
            yn += (sample << decInfo.scale) << 11;
            yn <<= 5;
            yn += 0x8000;

            if (yn > 0x7FFFFFFFLL) {
                yn = 0x7FFFFFFFLL;
            }

            if (yn < -0x80000000LL) {
                yn = -0x80000000LL;
            }

            *decLeftPtr = (s16)(yn >> 16);
            decLeftPtr += step;
            yn2 = yn1;
            yn1 = (s16)(yn >> 16);
        }

        Initialize(&decInfo, right);

        yn1 = header->rYn1;
        yn2 = header->rYn2;

        for (i = 0 ; i < header->sampleSize ; i++) {
            sample = GetNewSample(&decInfo);
            yn  = header->rCoef[decInfo.predictor][1] * yn2;
            yn += header->rCoef[decInfo.predictor][0] * yn1;
            yn += (sample << decInfo.scale) << 11;
            yn <<= 5;
            yn += 0x8000;

            if (yn > 0x7FFFFFFFLL) {
                yn = 0x7FFFFFFFLL;
            }

            if (yn < -0x80000000LL) {
                yn = -0x80000000LL;
            }

            *decRightPtr = (s16)(yn >> 16);
            decRightPtr += step;
            yn2 = yn1;
            yn1 = (s16)(yn >> 16);
        }
    }

    return header->sampleSize;
}
