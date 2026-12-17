#include <gf/gf_application.h>
#include <stdlib.h>
#include <gf/gf_pad_system.h>
#include <mu/mu_menu_controller.h>
#include <types.h>
#include <gm/gm_global.h>
#include <mt/mt_vector.h>

extern const u32 lbl_80407BF8[4];

void muMenuController::initRepeatCounter(int buttons) {
    for (int direction = 0; direction < 4; direction++) {
        if (buttons & lbl_80407BF8[direction]) {
            unk2C[0][direction].unk0 = 1;
            unk2C[0][direction].unk4 = 0;
            unk2C[0][direction].unk5 = 0;
        }
    }
}

bool muMenuController::setAButtonPushedControllerData() {
    gfPadStatus status;
    for (int controller = 0; controller < 8; controller++) {
        g_gfPadSystem->getSysPadStatus(controller, &status);
        if (status.m_error == gfPadError::NONE &&
            (status.m_buttonsPressedThisFrame.bits & 0x1100)) {
            gmSetRule* rule = g_GameGlobal->m_setRule;
            rule->m_ctrlNamePlayerNo = controller;
            rule->unk20 = status.m_controllerType;
            return true;
        }
    }
    return false;
}

Vec2f muMenuController::exchangeDir8ToVec(int direction) {
    Vec2f vector;
    if (direction == 8) {
        vector.m_y = 0.0f;
        vector.m_x = 0.0f;
        return vector;
    } else {
        float angle = 0.7853981852531433f * direction;
        vector.m_x = sin(angle);
        vector.m_y = cos(angle);
    }
    return vector;
}

// muMenuController::init(pad) (no name in the map; the inline constructor and other files call it by this stand-in name).
extern "C" void fn_800B96E8(muMenuController* self, int pad_) {
    u32 pad = pad_;  // BYTES: the compare is unsigned (cmplwi); callers pass an int
    self->m_initFlag = 1;
    if (pad != 0xFF) {
        if (pad == 0xF0) {
            self->unk4 = 0xFF;
        } else {
            self->unk4 = 1 << pad;
        }
    } else {
        self->unk4 = 0;
    }
    self->unk2C[0][0].unk0 = 0;
    self->unk2C[0][0].unk4 = 0;
    self->unk2C[0][0].unk5 = 0;
    self->unk2C[1][0].unk0 = 0;
    self->unk2C[1][0].unk4 = 0;
    self->unk2C[1][0].unk5 = 0;
    self->unk2C[2][0].unk0 = 0;
    self->unk2C[2][0].unk4 = 0;
    self->unk2C[2][0].unk5 = 0;
    self->unk2C[0][1].unk0 = 0;
    self->unk2C[0][1].unk4 = 0;
    self->unk2C[0][1].unk5 = 0;
    self->unk2C[1][1].unk0 = 0;
    self->unk2C[1][1].unk4 = 0;
    self->unk2C[1][1].unk5 = 0;
    self->unk2C[2][1].unk0 = 0;
    self->unk2C[2][1].unk4 = 0;
    self->unk2C[2][1].unk5 = 0;
    self->unk2C[0][2].unk0 = 0;
    self->unk2C[0][2].unk4 = 0;
    self->unk2C[0][2].unk5 = 0;
    self->unk2C[1][2].unk0 = 0;
    self->unk2C[1][2].unk4 = 0;
    self->unk2C[1][2].unk5 = 0;
    self->unk2C[2][2].unk0 = 0;
    self->unk2C[2][2].unk4 = 0;
    self->unk2C[2][2].unk5 = 0;
    self->unk2C[0][3].unk0 = 0;
    self->unk2C[0][3].unk4 = 0;
    self->unk2C[0][3].unk5 = 0;
    self->unk2C[1][3].unk0 = 0;
    self->unk2C[1][3].unk4 = 0;
    self->unk2C[1][3].unk5 = 0;
    self->unk2C[2][3].unk0 = 0;
    self->unk2C[2][3].unk4 = 0;
    self->unk2C[2][3].unk5 = 0;
    self->unk98.unk0 = 0;
    self->unk98.unk4 = 0;
    self->unk98.unk5 = 0;
    self->m_held = 0;
    self->m_pressed = 0;
    self->m_trigger = 0;
    self->m_subHeld = 0;
    self->m_subPressed = 0;
    self->m_subRepeat = 0;
    self->m_stickHeld = 0;
    self->m_stickPressed = 0;
    self->m_stickRepeat = 0;
    self->m_prevDir = 8;
    self->m_newDir = 8;
    self->m_repeatDir = 8;
    self->unkA0_0 = 0;
    self->unkA0_1 = 0;
    self->unkA4 = 0;
}

void muMenuController::setControllerFlag(u32 mask) {
    unk4 = mask;
    unk2C[0][0].unk0 = 0;
    unk2C[0][0].unk4 = 0;
    unk2C[0][0].unk5 = 0;
    unk2C[1][0].unk0 = 0;
    unk2C[1][0].unk4 = 0;
    unk2C[1][0].unk5 = 0;
    unk2C[2][0].unk0 = 0;
    unk2C[2][0].unk4 = 0;
    unk2C[2][0].unk5 = 0;
    unk2C[0][1].unk0 = 0;
    unk2C[0][1].unk4 = 0;
    unk2C[0][1].unk5 = 0;
    unk2C[1][1].unk0 = 0;
    unk2C[1][1].unk4 = 0;
    unk2C[1][1].unk5 = 0;
    unk2C[2][1].unk0 = 0;
    unk2C[2][1].unk4 = 0;
    unk2C[2][1].unk5 = 0;
    unk2C[0][2].unk0 = 0;
    unk2C[0][2].unk4 = 0;
    unk2C[0][2].unk5 = 0;
    unk2C[1][2].unk0 = 0;
    unk2C[1][2].unk4 = 0;
    unk2C[1][2].unk5 = 0;
    unk2C[2][2].unk0 = 0;
    unk2C[2][2].unk4 = 0;
    unk2C[2][2].unk5 = 0;
    unk2C[0][3].unk0 = 0;
    unk2C[0][3].unk4 = 0;
    unk2C[0][3].unk5 = 0;
    unk2C[1][3].unk0 = 0;
    unk2C[1][3].unk4 = 0;
    unk2C[1][3].unk5 = 0;
    unk2C[2][3].unk0 = 0;
    unk2C[2][3].unk4 = 0;
    unk2C[2][3].unk5 = 0;
    unk98.unk0 = 0;
    unk98.unk4 = 0;
    unk98.unk5 = 0;
}

void muMenuController::setControllerID(u32 controller) {
    if (controller != 0xFF) {
        if (controller == 0xF0) {
            unk4 = 0xFF;
        } else {
            unk4 = 1 << controller;
        }
    } else {
        unk4 = 0;
    }
    for (int direction = 0; direction < 4; direction++) {
        for (int group = 0; group < 3; group++) {
            unk2C[group][direction].unk0 = 0;
            unk2C[group][direction].unk4 = 0;
            unk2C[group][direction].unk5 = 0;
        }
    }
    unk98.unk0 = 0;
    unk98.unk4 = 0;
    unk98.unk5 = 0;
}

extern "C" gfPadStatus fn_800B9F90(muMenuController* self, int filterDirections);

// HYPOTHESIS: the repeat timing: the frames of a stage and the repeats before the next stage, for three stages.
extern const u8 lbl_805A2240[6];

// A stick pushed past 60 adds the direction button of its side.
static inline void addStickBits(u32& bits, int value, u32 negative, u32 positive) {
    if (__abs(value) > 60) {
        u32 side = negative;
        if (value > 0) {
            side = positive;
        }
        bits |= side;
    }
}

// Steps the auto-repeat of a direction that is held (or resets it); returns whether it repeats in this frame.
static inline bool stepRepeat(muMenuController::RepeatCounter* counter, bool held, bool tick) {
    bool repeat;
    if (!held) {
        counter->unk0 = 0;
        repeat = false;
        counter->unk4 = 0;
        counter->unk5 = 0;
    } else {
        repeat = false;
        if (tick) {
            u8 timer = counter->unk4 + 1;
            counter->unk4 = timer;
            if (timer >= lbl_805A2240[counter->unk0 * 2]) {
                counter->unk4 = 0;
                int step = counter->unk0;
                if (step < 3) {
                    u8 repeats = counter->unk5 + 1;
                    counter->unk5 = repeats;
                    if (repeats >= lbl_805A2240[step * 2 + 1]) {
                        counter->unk5 = 0;
                        counter->unk0 = step + 1;
                    }
                }
                repeat = true;
            }
        }
    }
    return repeat;
}

// muMenuController::main() (no name in the map; the menus call it by this stand-in name): reads the pad, turns the sticks into
// direction buttons and keeps three sets (pads with the main stick, the sub stick, and the main stick without the D-pad check) of
// held buttons, new presses and auto-repeating buttons, plus the repeating one of eight directions.
// TODO(wave10): 94%, the pad words and the repeat result flag sit in different registers.
extern "C" void fn_800B9984(muMenuController* self) {
    if (self->unk4 == 0) {
        return;
    }
    bool tick = false;
    u32 frame = g_gfApplication->unk100;
    if (self->unkA0_1 == 0) {
        self->unkA0_1 = 1;
        tick = true;
    } else if (frame != self->unkA4) {
        tick = true;
    }
    if (tick) {
        self->unkA4 = frame;
    }
    gfPadStatus status;
    status = fn_800B9F90(self, self->unkA0_0);
    u32 stick = status.m_buttonsCurrentFrame2.bits;
    u32 main = stick & 0xF;
    if (main != 0) {
        main = stick;
    } else {
        main = stick & ~0xF;
        addStickBits(main, status.m_stickX, GF_PAD_BUTTON_BIT_DPAD_LEFT, GF_PAD_BUTTON_BIT_DPAD_RIGHT);
        addStickBits(main, status.m_stickY, GF_PAD_BUTTON_BIT_DPAD_DOWN, GF_PAD_BUTTON_BIT_DPAD_UP);
    }
    u32 sub = 0;
    addStickBits(sub, status.m_subStickX, GF_PAD_BUTTON_BIT_DPAD_LEFT, GF_PAD_BUTTON_BIT_DPAD_RIGHT);
    addStickBits(sub, status.m_subStickY, GF_PAD_BUTTON_BIT_DPAD_DOWN, GF_PAD_BUTTON_BIT_DPAD_UP);
    stick &= ~0xF;
    addStickBits(stick, status.m_stickX, GF_PAD_BUTTON_BIT_DPAD_LEFT, GF_PAD_BUTTON_BIT_DPAD_RIGHT);
    addStickBits(stick, status.m_stickY, GF_PAD_BUTTON_BIT_DPAD_DOWN, GF_PAD_BUTTON_BIT_DPAD_UP);
    self->m_pressed = main & (main ^ self->m_held);
    self->m_subPressed = sub & (sub ^ self->m_subHeld);
    self->m_stickPressed = stick & (stick ^ self->m_stickHeld);
    self->m_trigger = 0;
    const u32* bit0 = lbl_80407BF8;
    muMenuController::RepeatCounter* counter0 = self->unk2C[0];
    for (int direction = 0; direction < 4; direction++, bit0++, counter0++) {
        u32 bit = *bit0;
        if (stepRepeat(counter0, (main & bit) != 0, tick)) {
            self->m_trigger |= bit;
        }
    }
    self->m_subRepeat = 0;
    const u32* bit1 = lbl_80407BF8;
    muMenuController::RepeatCounter* counter1 = self->unk2C[1];
    for (int direction = 0; direction < 4; direction++, bit1++, counter1++) {
        u32 bit = *bit1;
        if (stepRepeat(counter1, (sub & bit) != 0, tick)) {
            self->m_subRepeat |= bit;
        }
    }
    self->m_stickRepeat = 0;
    const u32* bit2 = lbl_80407BF8;
    muMenuController::RepeatCounter* counter2 = self->unk2C[2];
    for (int direction = 0; direction < 4; direction++, bit2++, counter2++) {
        u32 bit = *bit2;
        if (stepRepeat(counter2, (stick & bit) != 0, tick)) {
            self->m_stickRepeat |= bit;
        }
    }
    self->m_held = main;
    self->m_subHeld = sub;
    self->m_stickHeld = stick;
    int direction = muMenuController::exchangeButton2Dir8(main);
    if (direction != 8 && (int)self->m_prevDir != direction) {
        self->m_newDir = direction;
    } else {
        self->m_newDir = 8;
    }
    self->m_repeatDir = 8;
    if (direction != 8) {
        if (stepRepeat(&self->unk98, true, tick)) {
            self->m_repeatDir = direction;
        }
    } else {
        self->unk98.unk0 = 0;
        self->unk98.unk4 = 0;
        self->unk98.unk5 = 0;
    }
    self->m_prevDir = direction;
}

// muMenuController::getPadStatus (the map name); other files call it by this stand-in name.
extern "C" gfPadStatus fn_800B9F90(muMenuController* self, int filterDirections) {
    gfPadStatus pads[8];
    gfPadStatus merged;
    gfPadStatus* destination;
    int count;
    u8 bit;
    int controller;
    u16 padMask = g_gfPadSystem->m_gamePadMask;
    destination = pads;
    count = 0;
    bit = 1;
    for (controller = 0; controller < 8; controller++, bit <<= 1) {
        if ((self->unk4 & bit) && (padMask & bit)) {
            g_gfPadSystem->getSysPadStatus(controller, destination);
            if (filterDirections) {
                if (destination->m_controllerType == gfPadType::NUNCHUK ||
                    (destination->m_controllerType == gfPadType::WIIMOTE &&
                     (destination->m_buttonsCurrentFrame2.bits & GF_PAD_BUTTON_BIT_L))) {
                    destination->m_buttonsCurrentFrame2.bits &= ~0xF;
                }
            }
            destination++;
            count++;
        }
    }
    gfPadSystem::merge(pads, count, &merged);
    return merged;
}

int muMenuController::exchangeButton2Dir8(u32 buttons) {
    int direction;
    if (buttons & GF_PAD_BUTTON_BIT_DPAD_UP) {
        if (buttons & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
            direction = 1;
        } else if (buttons & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
            direction = 7;
        } else {
            direction = 0;
        }
    } else if (buttons & GF_PAD_BUTTON_BIT_DPAD_DOWN) {
        if (buttons & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
            direction = 3;
        } else if (buttons & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
            direction = 5;
        } else {
            direction = 4;
        }
    } else if (buttons & GF_PAD_BUTTON_BIT_DPAD_RIGHT) {
        direction = 2;
    } else if (buttons & GF_PAD_BUTTON_BIT_DPAD_LEFT) {
        direction = 6;
    } else {
        direction = 8;
    }
    return direction;
}

int muMenuController::getButtonPushedControllerID(u32 buttons) {
    gfPadStatus status;
    for (int controller = 0; controller < 8; controller++) {
        g_gfPadSystem->getSysPadStatus(controller, &status);
        if (status.m_error == gfPadError::NONE) {
            if ((status.m_buttonsPressedThisFrame.bits & buttons) ||
                ((buttons & GF_PAD_BUTTON_BIT_DPAD_LEFT) && status.m_stickX < -60) ||
                ((buttons & GF_PAD_BUTTON_BIT_DPAD_RIGHT) && status.m_stickX > 60) ||
                ((buttons & GF_PAD_BUTTON_BIT_DPAD_UP) && status.m_stickY < -60) ||
                ((buttons & GF_PAD_BUTTON_BIT_DPAD_DOWN) && status.m_stickY > 60)) {
                return controller;
            }
        }
    }
    return -1;
}

// muMenuController::getControllerID (the map name); other files call it by this stand-in name.
extern "C" int fn_800BA3D8(muMenuController* self) {
    u8 mask = self->unk4;
    if (mask == 0xFF) {
        return 0xF0;
    }
    int controller;
    for (controller = 0; controller < 8; controller++) {
        if (mask & (1 << controller)) {
            break;
        }
    }
    if (controller < 8) {
        return controller;
    }
    return -1;
}

// TODO: clean up, give variables real names
namespace jj_800B9640 {
extern "C" int isLanguageJp__10GameGlobalFv(void* obj);
extern "C" void* g_GameGlobal;
extern "C" void* lbl_8059E080;
extern "C" void* lbl_8059E08C;

// TODO: clean up, give variables real names
extern "C" void* fn_800B9640(void) {
    void* r;
    if (isLanguageJp__10GameGlobalFv(g_GameGlobal) != 0) {
        r = lbl_8059E080;
    } else {
        r = lbl_8059E08C;
    }
    return r;
}
}

namespace jj_800B9678 {
#pragma optimization_level 0

extern "C" int isLanguageJp__10GameGlobalFv(void* obj);
extern void* g_GameGlobal;
extern int lbl_8059E084;
extern int lbl_8059E094;

// TODO: clean up, give variables real names
extern "C" int fn_800B9678(void) {
    if (isLanguageJp__10GameGlobalFv(g_GameGlobal)) {
        return lbl_8059E084;
    }
    return lbl_8059E094;
}
}

namespace jj_800B96B0 {
#pragma optimization_level 0

extern "C" int isLanguageJp__10GameGlobalFv(void* obj);
extern void* g_GameGlobal;
extern int lbl_8059E098;
extern int lbl_8059E09C;

// TODO: clean up, give variables real names
extern "C" int fn_800B96B0(void) {
    if (isLanguageJp__10GameGlobalFv(g_GameGlobal)) {
        return lbl_8059E098;
    }
    return lbl_8059E09C;
}
}

// TODO: clean up, give variables real names
namespace jj_800BA2E0 {
extern "C" int getButtonPushedControllerID__16muMenuControllerFUl(int);

extern "C" int getAButtonPushedControllerID__16muMenuControllerFv(void) {
    return getButtonPushedControllerID__16muMenuControllerFUl(0x1100);
}
}

