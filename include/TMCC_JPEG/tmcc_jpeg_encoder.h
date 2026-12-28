#pragma once

#include <types.h>

// HYPOTHESIS: bitstream writer state
typedef struct TMCC_Bitstream {
    u8* start;
    u8* cur;
    int unk8;
    u8 overflow;
    int capacity;
    u32 total;
} TMCC_Bitstream;

typedef struct TMCC_Encoder TMCC_Encoder;
typedef struct TMCC_UsrParam TMCC_UsrParam;
typedef struct TMCC_ImageInfo TMCC_ImageInfo;
typedef struct TMCC_McuBuf TMCC_McuBuf;
typedef int (*TMCC_CompFn)(int, int, TMCC_ImageInfo*);
typedef int (*TMCC_EdgeFn)(int, int, int, TMCC_ImageInfo*);
typedef void (*TMCC_PutFn)(TMCC_Bitstream*, int, int);
typedef int (*TMCC_CvtFn)(TMCC_McuBuf*, TMCC_UsrParam*, int, int);

// HYPOTHESIS: huffman bit-count / encoding table for a component
typedef struct TMCC_CompHuff {
    int dcMax;
    int* dcCode;
    int* dcBits;
    int acMax;
    int* acCode;
    int* acBits;
} TMCC_CompHuff;

// HYPOTHESIS: component info inside image info
typedef struct TMCC_CompInfo {
    int unk0;
    int stride;
    int dcPred;
    int unkC;
    TMCC_CompHuff* unk10;
    int* unk14;
    int* unk18;
    TMCC_Bitstream* unk1C;
    TMCC_PutFn putFn; u8 pad24[4]; u16 nextW; u16 nextH;
    u8 unk2C;
    u8 unk2D;
    u8 nextBlocks; u8 nextEdgeW; u8 nextEdgeH; u8 nextFmt; u8 pad32[2];
} TMCC_CompInfo;

// HYPOTHESIS: image conversion info at offset 0x1580 of TMCC_Encoder
struct TMCC_ImageInfo {
    u16 width;
    u16 height;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 unk9;
    u8 padA[6]; u16 yW; u16 yH;
    u8 unk14;
    u8 unk15;
    u8 yBlocks; u8 yEdgeW; u8 yEdgeH; u8 yFmt; u8 pad1A[2];
    TMCC_CompInfo compY;
    TMCC_CompInfo compCb;
    int crUnk0;
    int crStride;
    int crDcPred;
    int crUnkC; TMCC_CompHuff* crUnk10; int* crUnk14; const int* crUnk18; TMCC_Bitstream* crUnk1C; TMCC_PutFn crPutFn;
    TMCC_UsrParam* usr;
    TMCC_CvtFn cvtFn;
    TMCC_CvtFn cvtEdgeFn;
};

// HYPOTHESIS: encoder state, only the fields these functions touch
struct TMCC_Encoder {
    u8 format;
    u8 pad1;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 unkE;
    u8 unkF;
    int unk10;
    int unk14;
    int restartCount;
    union {
        TMCC_Bitstream* stream;
        u8 unk1C;
    } u1C;
    union {
        TMCC_PutFn putFn;
        int unk20;
    } u20;
    TMCC_CompFn compFn;
    TMCC_EdgeFn edgeFn;
    const u8* huffSrc[8];
    u8 huffBuf[0x114c - 0x4C];
    struct {
        int unk0;
        void* unk4;
        void* unk8;
    } huffTbl[4];
    int qLum[64]; int qLumRecip[64]; int qChr[64]; int qChrRecip[64]; const int* zigzag;
    TMCC_ImageInfo img;
    TMCC_Bitstream outStream;
};

// HYPOTHESIS: user parameter block filled from the encoder state
struct TMCC_UsrParam {
    TMCC_Encoder* unk0;
    u16 unk4;
    u16 unk6;
    int unk8;
    u16 unkC;
    u16 unkE;
    int unk10;
    TMCC_PutFn unk14;
    int unk18;
    u16 unk1C;
    u16 unk1E;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u32 unk24;
    u32 unk28;
    u8 unk2C;
    u8 pad2D;
    u8 unk2E;
    u8 pad2F;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    u32 unk48;
    int unk4C;
    int unk50;
    int unk54;
    u8* unk58;
    u8* unk5C;
    u8* unk60;
    u16* unk64;
    u8 pad68[0x6FC - 0x68];
};

// HYPOTHESIS: init parameters
typedef struct TMCC_InitParam {
    TMCC_Encoder* enc;
    int unk4;
    u16 unk8;
    u16 unkA;
    u8 unkC;
    u8 padD;
    u16 unkE;
    u8 unk10;
    u8 pad11[3];
    int unk14;
    u32 unk18; u8 pad1C[0x9C - 0x1C];
    int bufSize;
} TMCC_InitParam;

void TMCC_JPEGENC_set_usr_parameters(TMCC_Encoder*, TMCC_UsrParam*);
void TMCC_JPEGENC_PutStream(TMCC_Bitstream*, int, int);
void TMCC_JPEGENC_PutStreamWithCheck(TMCC_Bitstream*, int, int);
void TMCC_JPEGENC_PutMaker(TMCC_Bitstream*, u16);
int TMCC_JPEGENC_encoder_y411edge(int, int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_encoder_y420edge(int, int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_encoder_y422edge(int, int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_encoder_y411(int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_encoder_y420(int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_encoder_y422(int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_counter_y411edge(int, int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_counter_y420edge(int, int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_counter_y422edge(int, int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_counter_y411(int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_counter_y420(int, int, TMCC_ImageInfo*);
int TMCC_JPEGENC_counter_y422(int, int, TMCC_ImageInfo*);

int fn_8026A62C(TMCC_InitParam*, TMCC_Encoder*);
void fn_8026C0AC(TMCC_Encoder*);
void TMCC_JPEGENC_q_table_init(TMCC_Encoder*);
void fn_8026A7D0(TMCC_Encoder*);
int fn_8026A3B8(TMCC_Encoder*);
void fn_8026BBF0(s8*, int*, int);
void fn_8026BDE8(s8*, int*, int);
int fn_802698AC(int*, TMCC_CompInfo*);
int fn_8026CE80(int*, TMCC_CompInfo*);
int fn_80269C98(TMCC_Encoder*, TMCC_UsrParam*, int);
int fn_8026D53C(TMCC_Encoder*, TMCC_UsrParam*, int, int);
void fn_80269508(TMCC_Bitstream*);
void fn_8026D514(TMCC_Bitstream*, int*);

int fn_8026DCEC(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026DF60(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026E104(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026E2B4(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026E4AC(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026E6A8(TMCC_McuBuf*, TMCC_UsrParam*, int, int);

int fn_8026E9B4(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026EBE4(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026ED68(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026EEF8(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026F0E0(TMCC_McuBuf*, TMCC_UsrParam*, int, int);
int fn_8026F2CC(TMCC_McuBuf*, TMCC_UsrParam*, int, int);

struct TMCC_McuBuf {
    int unk0;
    s8 data[384];
};

void TMCC_JPEGENC_Init_bitstream(TMCC_Bitstream* bs, u8* buf, int size);
void fn_8026BFFC(TMCC_Encoder* enc);
int fn_8026DBF8(TMCC_ImageInfo* img, TMCC_UsrParam* usr);
int fn_8026E8C0(TMCC_ImageInfo* img, TMCC_UsrParam* usr);
int TMCC_JPEGENC_CountMarker(TMCC_Encoder* enc);
int fn_8026A28C(TMCC_Encoder* enc);
int fn_8026BB2C(TMCC_Encoder* enc);
void TMCC_JPEGENC_CheckPutStream(TMCC_Encoder* enc);
void TMCC_JPEGENC_Get_bitstream(TMCC_Bitstream* bs, int* out);
void TMCC_JPEGENC_PutRstMarkerRC(TMCC_Encoder* enc);
void TMCC_JPEGENC_PutString(TMCC_Bitstream* bs, const u8* str, int len);
void TMCC_JPEGENC_PutWord(TMCC_Bitstream* bs, u16 word);
void TMCC_JPEGENC_enc_restart_interval(TMCC_Encoder* enc);
void TMCC_JPEGENC_init_comp(TMCC_Encoder* enc, int mode);
void TMCC_JPEGENC_init_comp_edge(TMCC_Encoder* enc, int mode);
void TMCC_JPEGENC_init_precomp(TMCC_Encoder* enc, int mode);
void TMCC_JPEGENC_init_precomp_edge(TMCC_Encoder* enc, int mode);
void fn_802692BC(TMCC_Bitstream* bs, u8 byte);
