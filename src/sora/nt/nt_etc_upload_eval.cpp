#include <gm/gm_global.h>
#include <nt/nt_etc_global.h>
#include <nt/nt_etc_upload_eval.h>
#include <sr/sr_common.h>
#include <types.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
nteUpdateEvaluator* lbl_805A0460[2] = { 0 };

nteUpdateEvaluator* nteUpdateEvaluator::getInstance() {
    return lbl_805A0460[0];
}

nteUpdateEvaluator* nteUpdateEvaluator::createInstance() {
    if (lbl_805A0460[0] == NULL) {
        lbl_805A0460[0] = new (Heaps::System) nteUpdateEvaluator;
    }
    return lbl_805A0460[0];
}

void nteUpdateEvaluator::dropInstance() {
    if (lbl_805A0460[0] != NULL) {
        delete lbl_805A0460[0];
        lbl_805A0460[0] = NULL;
    }
}

void nteUpdateEvaluator::reset() {
    unk0 = -1;
    unk4 = 0;
    unk8 = -1;
    unkC = 0;
    unk10 = 0;
    for (int player = 0; player < 4; ++player) {
        unk14[player] = -1;
        unk24[player] = 0;
    }
}

void nteUpdateEvaluator::notifyEventOnDamage(int playerNo, u32 amount) {
    u32 frame = g_GameGlobal->getGameFrame();
    // BYTES: the original compares unk0 + 0x10000 against 0xFFFF (an "unset" check on the u32 timestamp).
    if (unk0 + 0x10000 == 0xFFFF) {
        unk0 = frame;
        return;
    }
    u8* setting = nteGlobal::getUploadSetting();
    u32 elapsed = frame - unk0;
    if (elapsed <= 0x3C) {
        unk4 += static_cast<s8>(setting[0x30]);
    } else if (elapsed <= 0x78) {
        unk4 += static_cast<s8>(setting[0x31]);
    } else if (elapsed <= 0xB4) {
        unk4 += static_cast<s8>(setting[0x32]);
    } else if (elapsed <= 0xF0) {
        unk4 += static_cast<s8>(setting[0x33]);
    } else if (elapsed <= 0x12C) {
        unk4 += static_cast<s8>(setting[0x34]);
    } else if (elapsed <= 0x1E0) {
        unk4 += static_cast<s8>(setting[0x35]);
    } else if (elapsed <= 0x258) {
        unk4 += static_cast<s8>(setting[0x36]);
    } else if (elapsed <= 0x2D0) {
        unk4 += static_cast<s8>(setting[0x37]);
    } else {
        unk4 += static_cast<s8>(setting[0x38]);
    }
    unk0 = frame;
    if (playerNo >= 0 && playerNo < 4) {
        if (unk14[playerNo] + 0x10000 == 0xFFFF) {
            unk14[playerNo] = frame;
        } else if (frame / 600 != unk14[playerNo] / 600) {
            if (unk24[playerNo] >= setting[0x47]) {
                unk10 += static_cast<s8>(setting[0x46]);
            }
            unk14[playerNo] = frame;
            unk24[playerNo] = 0;
        }
        unk24[playerNo] += amount;
    }
}

void nteUpdateEvaluator::DamagePostProcess() {
    u8* setting = nteGlobal::getUploadSetting();
    for (int player = 0; player < 4; ++player) {
        if (unk14[player] != -1 && unk24[player] >= setting[0x47]) {
            unk10 += static_cast<s8>(setting[0x46]);
        }
    }
}

void nteUpdateEvaluator::notifyEventBeat(int playerNo1, int playerNo2) {
    u32 frame = g_GameGlobal->getGameFrame();
    if (unk8 == -1) {
        unk8 = frame;
    } else {
        u8* setting = nteGlobal::getUploadSetting();
        u32 elapsed = frame - unk8;
        if (elapsed <= 600) {
            unkC += static_cast<s8>(setting[0x39]);
        } else if (elapsed <= 900) {
            unkC += static_cast<s8>(setting[0x3A]);
        } else if (elapsed <= 1200) {
            unkC += static_cast<s8>(setting[0x3B]);
        } else if (elapsed <= 1500) {
            unkC += static_cast<s8>(setting[0x3C]);
        } else if (elapsed <= 1800) {
            unkC += static_cast<s8>(setting[0x3D]);
        } else if (elapsed <= 2100) {
            unkC += static_cast<s8>(setting[0x3E]);
        } else if (elapsed <= 2400) {
            unkC += static_cast<s8>(setting[0x3F]);
        } else {
            unkC += static_cast<s8>(setting[0x40]);
        }
        unk8 = frame;
    }
}
