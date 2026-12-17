#pragma once

#include <StaticAssert.h>
#include <gf/gf_thread.h>
#include <nt/nt_etc_sbs.h>
#include <revolution/OS/OSTime.h>
#include <sr/sr_common.h>
#include <types.h>

class gfCryptoAES;
class gmResultInfo;

// HYPOTHESIS: the upload settings block nteGlobal::getUploadSetting returns; layout and roles from
// nteWatching::_judgeUpload and its report strings. Rates are percentages compared with randi(99).
struct nteUploadSetting {
    u8 unk0;
    u8 m_charaMask[8];       // 0x01 big-endian bit set of the character kinds that may be uploaded
    u8 m_stageMask[8];       // 0x09 big-endian bit set of the stage kinds that may be uploaded
    u8 m_uploadRepeatedly;   // 0x11 0: only upload once (nteGlobal::getULCount)
    u8 m_checkCharaStage;    // 0x12 0: ignore the character and stage masks
    u8 m_serverLoadRate;     // 0x13
    u8 m_overlapRate[3];     // 0x14 two, three or four players with the same character
    u8 m_teamRate;           // 0x17
    u8 m_players4Rate[4];    // 0x18 four players: 4, 3, 2, 1 humans
    u8 m_players3Rate[3];    // 0x1C three players: 3, 2, 1 humans
    u8 m_players2Rate[2];    // 0x1F two players: 2, 1 humans
    s8 m_winCorrect[11];     // 0x21 correction for the winner's win count against the average: >200%, <=200% .. <=20%
    u8 m_hitThreshold[4];    // 0x2C human average thresholds for the +100/+75/+50/+25 rates
    u8 unk30[0x11];
    s8 m_twoPlayerBonus[4];  // 0x41 two-player bonus by the same thresholds
    s8 m_noDamagePenalty;    // 0x45 a player took no damage
};
class nteFile;

// HYPOTHESIS: field offsets follow the constructor stores. Object size 0x3A0.
// HYPOTHESIS: nteWatchingErrorProc sits at 0x340 and nteWatchingEndProc at 0x344.
class nteWatching : public gfThread, public nteWatchingErrorProc, public nteWatchingEndProc {
public:
    u8 m_unk348;
    s32 m_unk34C;
    s32 m_unk350;
    Heaps::HeapType m_heap;
    s32 m_unk358;
    u8 m_unk35C;
    u8 m_unk35D;
    u16 m_unk35E;
    u8 m_unk360[7];
    u8 m_unk367[7];
    u8 m_unk36E[7];
    u8 m_unk375[7];
    u8 m_unk37C[7];
    u16 m_unk384;
    u8 m_unk386;
    u8 m_unk387;
    u8 m_unk388;
    s32 m_unk38C;
    u8 m_unk390;
    nteSBS* m_sbs;
    u8 m_unk398;
    gfCryptoAES* m_crypto;

    nteWatching(Heaps::HeapType heap);
    ~nteWatching();
    virtual void run();
    bool cancel();
    bool upload();
    bool download();
    void showError(s32 kind, s32 code);
    void notifySBSEndProc(s32 arg, s32 code);
    bool _makeDataForUL(void** data, u32* size);
    bool _storeData(nteFile* file);
    bool _judgeUpload(s32* winCount);

    // HYPOTHESIS: m_unk358 is the timeout in milliseconds (stOperatorUploader sets 12000); 0 waits forever.
    bool isInTime(s64 start) {
        if (m_unk358 == 0) {
            return true;
        }
        return OSGetTime() <= start + OS_MSEC_TO_TICKS(m_unk358);
    }
};
static_assert(sizeof(nteWatching) == 0x3A0, "Class is the wrong size!");
static_assert(offsetof(nteWatching, m_unk350) == 0x350, "m_unk350");
static_assert(offsetof(nteWatching, m_unk388) == 0x388, "m_unk388");
static_assert(offsetof(nteWatching, m_unk38C) == 0x38C, "m_unk38C");
static_assert(offsetof(nteWatching, m_sbs) == 0x394, "m_sbs");
static_assert(offsetof(nteWatching, m_unk398) == 0x398, "m_unk398");
static_assert(offsetof(nteWatching, m_crypto) == 0x39C, "m_crypto");
