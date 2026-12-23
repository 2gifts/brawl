#include <memory.h>
#include <gm/gm_global.h>
#include <mu/selchar/mu_selchar_player_area.h>
#include <types.h>
#include <mu/wifi/mu_wifi_interface.h>
#include <mu/mu_msg.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_pad_system.h>
#include <stdio.h>
#include <string.h>
#include <gf/gf_archive.h>
#include <if/if_wifipr_player.h>
#include <revolution/CX/CXCompression.h>
#include <revolution/OS/OSCache.h>
#include <snd/snd_system.h>

// The menu helpers take three integers; this caller passes only the first one (see TIPS.md).
extern "C" int getNumCharColor__6muMenuFiii(int charKind);
extern "C" void startRumbleController__6muMenuFiii(int controller, int strength, int nameId);

// The pool ahead of the form tables. The form lookup addresses that pool and then these tables.
// HYPOTHESIS: these leading bytes are the constants the earlier missing functions emit; kept here so the
// form tables stay at the original offsets from the start of the pool.
// HYPOTHESIS: these leading bytes belong to functions that are still missing. They keep the form
// tables at the original offsets from the start of the pool.
#pragma force_active on
extern const u8 sFormPoolHead[0x10] = {
    0x00, 0x00, 0x00, 0x00, 0x3D, 0x80, 0x00, 0x00, 0x41, 0xE0, 0x00, 0x00, 0x01, 0x02, 0x05, 0x06,
};
// MATCH-ONLY: the scale of a hand with a coin, read from the pool at the offset the original has.
static const float sHeldScale[] = { 1.0f };
extern const u8 sFormPoolTail[0x4] = { 0x01, 0x02, 0x05, 0x06 };
#pragma force_active reset

// The two forms of Zelda and of Samus, and the Pokemon Trainer with his three Pokemon.
static const u8 sZeldaKinds[] = { 0x0E, 0x0F };
static const u8 sSamusKinds[] = { 0x03, 0x04 };
static const u8 sPokeKinds[] = { 0x1B, 0x1C, 0x1D, 0x1E };

// MATCH-ONLY: the scale of a hand without a coin and the dispWifiDispState state for each state of the wifi
// conditions. Arrays, so that they are read from the pool at the offsets the original has.
static const float sLooseScale[] = { 0.75f };
static const int sWifiDispStates[] = { 0, 0, 2, 3, 4, 5, 6, 7 };

// The animation of the colors of each team color.
static const u8 sTeamColorAnim[] = { 0, 1, 3 };

#pragma dont_inline on
// Reads the pad again and, after a short wait, shows the controller that is actually plugged in.
void muSelCharPlayerArea::updateController() {
    int read = 0;
    int nextKind = 4;
    int updated = 0;
    if (m_controllerNo >= 0) {
        gfPadStatus pad;
        g_gfPadSystem->getSysPadStatus(m_controllerNo, &pad);
        if (pad.m_error == gfPadError::NONE) {
            nextKind = pad.m_controllerType;
            read = 1;
        }
    }
    if (getControllerKind() != 4) {
        if (read == 0) {
            if (--unk1E4 <= 0) {
                m_controllerKind = static_cast<gfPadType::PadType>(4);
                // The pad-read flag is finished, so the player kind stays in that register across the call.
                read = *(volatile int*)&m_playerKind;
                dispControllerKind(read, getControllerKind(), m_controllerNo);
            }
            updated = 1;
        }
    }
    if (updated == 0) {
        if (m_controllerKind != nextKind) {
            m_controllerKind = static_cast<gfPadType::PadType>(nextKind);
            read = *(volatile int*)&m_playerKind;
            dispControllerKind(read, getControllerKind(), m_controllerNo);
        }
        unk1E4 = 0xF;
    }
}
#pragma dont_inline reset

int muSelCharPlayerArea::getNumCharColor(int charKind) {
    return getNumCharColor__6muMenuFiii(charKind);
}

// Rumbles the controller of a player (with the rumble setting of the name of the player).
void muSelCharPlayerArea::rumbleController() {
    if (m_controllerNo < 0) {
        return;
    }
    if (m_playerKind != 1) {
        return;
    }
    startRumbleController__6muMenuFiii(m_controllerNo, 10, m_nameId);
}

void muSelCharPlayerArea::addObj(int obj) {
    m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[obj]->m_sceneModel);
}

void muSelCharPlayerArea::removeObj(int obj) {
    m_scnGroup->Remove(m_objs[obj]->m_sceneModel);
}

gfPadType::PadType muSelCharPlayerArea::getControllerKind() {
    return m_controllerKind;
}

void muSelCharPlayerArea::removeFromBaseMdl(int obj) {
    m_baseMdlGroup->Remove(m_objs[obj]->m_sceneModel);
}

void muSelCharPlayerArea::closeHandiList() {
    m_chrList.close();
}

void muSelCharPlayerArea::closeCpLevelList() {
    m_chrList.close();
}

void muSelCharPlayerArea::addDisableNameList(int name) {
    m_chrList.addDisableName(name);
}

void muSelCharPlayerArea::delDisableNameList(int name) {
    m_chrList.delDisableName(name);
}

void muSelCharPlayerArea::clearDisableNameList() {
    m_chrList.clearDisableName();
}

// Opens the keyboard to type a new name, with the pad of the player.
void muSelCharPlayerArea::openNameEntry() {
    m_nameEntry.m_padNo = m_controllerNo;
    m_nameEntry.open(nullptr, nullptr, 5);
}

void muSelCharPlayerArea::closeNameEntry() {
    m_nameEntry.close();
}

// Lights up the picture of the character (unless it keeps its color).
void muSelCharPlayerArea::setCharPicInter(bool inter) {
    MuObject* charPic = m_objs[Obj_CharPic];
    if (!m_unk1F9) {
        charPic->changeAnimN(0, 0x10, false, false);
        float frame = inter ? 1.0f : 0.0f;
        charPic->setFrameMatCol(frame);
    }
    m_charPicInter = inter;
}

void muSelCharPlayerArea::addToBaseMdl(int obj) {
    m_baseMdlGroup->Remove(m_objs[obj]->m_sceneModel);
    m_baseMdlGroup->PushBack(m_objs[obj]->m_sceneModel, "pos00");
}

// The level of the computer on its button.
void muSelCharPlayerArea::dispCpLevel(int level) {
    m_objs[Obj_ComputerLvl]->setFrameTex(1.0f + level);
}

// The color of the button of the name: the color of the team or of the player.
void muSelCharPlayerArea::dispNameEntryButtonColor(bool isTeamBattle, int teamColor) {
    m_objs[Obj_TagBtn]->changeAnimN(isTeamBattle ? sTeamColorAnim[teamColor] : m_areaIdx, 0x10, false, false);
}

void muSelCharPlayerArea::openCpLevelList() {
    int level = m_cpLevel;
    MuSelctChrList* list = &m_chrList;
    Vec3f pos;
    pos.m_x = pos.m_y = pos.m_z = 0.0f;
    list->open(MuSelctChrList::Kind_CpLevel, level, &pos);
}

void muSelCharPlayerArea::openNameList() {
    int name = m_nameId;
    MuSelctChrList* list = &m_chrList;
    Vec3f pos;
    pos.m_x = pos.m_y = pos.m_z = 0.0f;
    list->open(MuSelctChrList::Kind_Name, name, &pos);
}

void muSelCharPlayerArea::closeNameList() {
    m_chrList.clearDisableName();
    m_chrList.close();
}

// MATCH-ONLY: the unit's literal pool is not reproduced in the source yet; the floats below are read from one
// table at the offsets the original's pool has. The leading bytes are the common-model table.
struct PicPool {
    u8 head[0xE8];
    float zero;
    u8 gap[0xC];
    float one;
    u8 gap2[0x78];
    float fifteen;
    u8 gap3[0x8];
    float twenty;
};
static const PicPool sPicPool = {
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x00 },
    0.0f,
    {},
    1.0f,
    {},
    15.0f,
    {},
    20.0f,
};

// The number of the player on the base of the area: none, the number of the area or the mark of the computer.
void muSelCharPlayerArea::dispPlayerNum(int playerKind) {
    float frame;
    switch (playerKind) {
    case 0:
        frame = 0.0f;
        break;
    case 2:
        frame = 9.0f;
        break;
    case 1:
        frame = 1.0f + m_areaIdx;
        break;
    }
    m_objs[Obj_PlayerNum]->setFrameTex(frame);
}

void muSelCharPlayerArea::dispPlayerKindButtonColor(int playerKind, bool isTeamBattle, int teamColor) {
    int anim;
    switch (playerKind) {
    case 0:
        anim = 5;
        break;
    case 2:
        anim = 4;
        break;
    case 1:
        anim = isTeamBattle ? sTeamColorAnim[teamColor] : m_areaIdx;
        break;
    }
    m_objs[Obj_Nameplate]->changeAnimN(anim, 0x10, false, false);
}

// The button of the level of the computer is only on the area of a computer.
void muSelCharPlayerArea::dispCpLevelVisible(int playerKind) {
    if (playerKind == 2) {
        addToBaseMdl(Obj_ComputerLvl);
        m_objs[Obj_ComputerLvl]->setFrameVisible(1.0f);
    } else {
        removeFromBaseMdl(Obj_ComputerLvl);
    }
}

// The button of the name is only on the area of a player.
void muSelCharPlayerArea::dispNameEntryButtonVisible(int playerKind, int unk) {
    if (playerKind == 1 && unk != 1) {
        addToBaseMdl(Obj_TagBtn);
    } else {
        removeFromBaseMdl(Obj_TagBtn);
    }
}

// MATCH-ONLY: the unit's literal pool is not reproduced in the source yet; the objects of the stars are read
// from the original's data label.
extern const int lbl_10_rodata_6EC[3];

// The number of stars of the player on the base: the digits of the number, or up to five stars.
// HYPOTHESIS: what the number counts and the parameter names.
void muSelCharPlayerArea::dispNumStar(int num, int playerKind) {
    for (int i = 0; i < 3; i++) {
        // MATCH-ONLY: adding to zero keeps the load of the object ahead of the load of the group.
        int obj = 0;
        obj = obj + lbl_10_rodata_6EC[i];
        m_scnGroup->Remove(m_objs[obj]->m_sceneModel);
    }
    int digit;
    int stars;
    int count;
    if (playerKind == 1) {
        stars = 999;
        int low = num > 0 ? num : 0;
        if (low < stars) stars = low;
        if (stars > 0) {
            float frame;
            if (stars <= 5) {
                count = 1;
                frame = stars;
            } else {
                frame = 6.0f;
                int rest = stars;
                for (count = 0; count < 3 && rest > 0; count++) {
                    rest /= 10;
                }
                for (digit = count - 1; digit >= 0 && stars > 0; digit--) {
                    m_objs[lbl_10_rodata_6EC[digit]]->setFrameTex(stars % 10);
                    stars /= 10;
                }
            }
            m_objs[11]->setFrameVisible(frame);
        } else {
            count = 0;
        }
        for (int i = 0; i < count; i++) {
            m_scnGroup->Insert(m_scnGroup->sceneItemsCount, m_objs[lbl_10_rodata_6EC[i]]->m_sceneModel);
        }
    }
}

// The handicap on its button.
void muSelCharPlayerArea::dispHandi(int handi) {
    MuObject* obj = m_objs[Obj_Handicap];
    obj->setFrameTex(handi);
    obj->setFrameNode(handi);
    obj->setFrameMatCol(handi);
}

void muSelCharPlayerArea::setHandiVisible(bool visible) {
    removeFromBaseMdl(Obj_Handicap);
    if (visible) {
        addToBaseMdl(Obj_Handicap);
    }
}

// Widens an index and adds one. Both branches of the color switches share this conversion.
static inline float onePlusIndex(int index) {
    return 1.0f + index;
}

// The color of the mark of the series of the character.
void muSelCharPlayerArea::dispMarkColor(int playerKind, bool isTeamBattle, int teamColor) {
    float frame;
    switch (playerKind) {
    case 0:
        frame = 0.0f;
        break;
    case 2:
        frame = 9.0f;
        break;
    case 1:
        if (isTeamBattle) {
            frame = onePlusIndex(sTeamColorAnim[teamColor]);
        } else {
            frame = onePlusIndex(m_areaIdx);
        }
        break;
    }
    m_objs[Obj_FranchiseIcon]->setFrameMatCol(frame);
}

// The kind of the controller of the player (and its number, for a Wii Remote) on the button of the player kind.
void muSelCharPlayerArea::dispControllerKind(int playerKind, int controllerKind, int controllerNo) {
    // The frame of the button of each kind of controller.
    static const u8 sControllerKindFrame[] = { 2, 1, 3, 4, 0 };
    MuObject* obj = m_objs[Obj_Nameplate];
    int number = 0;
    if (controllerKind != 4) {
        number = controllerNo % 4;
    }
    obj->setFrameTex(number);
    float frame = sControllerKindFrame[controllerKind];
    if (playerKind == 2) {
        frame += 5.0f;
    }
    obj->setFrameVisible(frame);
}

u8 muSelCharPlayerArea::exchangePoke3ToGmCharKind(int poke) {
    return sPokeKinds[poke];
}

// The two functions below keep the call to exchangeCharKindDetail out of line (the original has them in another object).
extern "C" int exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(muSelCharPlayerArea* self, int charKind);

// Whether another area with a player on it already uses this color of this character.
static inline int isCharColorUsed(muSelCharPlayerArea* self, muSelCharTask* task, int charKind, int color) {
    muSelCharPlayerArea* other;
    for (int i = 0; i < task->m_numPlayerAreas; i++) {
        if (i == self->m_areaIdx) {
            continue;
        }
        other = task->m_selCharPlayerAreas[i];
        if (other->m_playerKind != 0 && charKind == other->m_charKind && color == other->m_charColorNo) {
            return 1;
        }
    }
    return 0;
}

// Steps to the next color of the character that no other area already uses.
void muSelCharPlayerArea::incCharColorNo() {
    int charKind = m_charKind;
    if ((unsigned int)(charKind - 0x28) > 1) {
        int teamSet;
        int teamColor;
        int playerKind;
        bool isTeamBattle;
        int color;
        int numColor = getNumCharColor(charKind);
        muSelCharTask* task = m_selCharTask;
        color = m_charColorNo;
        do {
            color++;
            if (color >= numColor) {
                color = 0;
            }
        } while (isCharColorUsed(this, task, charKind, color));
        isTeamBattle = task->m_isTeamBattle;
        if (!isTeamBattle) {
            teamSet = m_teamSet;
            teamColor = m_teamColor;
            playerKind = m_playerKind;
            int kind = exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(this, m_charKind);
            setCharPic(kind, playerKind, color, isTeamBattle, teamColor, teamSet);
        }
        m_charColorNo = color;
    }
}

// Steps to the previous color of the character that no other area already uses.
void muSelCharPlayerArea::decCharColorNo() {
    int charKind = m_charKind;
    if ((unsigned int)(charKind - 0x28) > 1) {
        int teamSet;
        int teamColor;
        int playerKind;
        bool isTeamBattle;
        int color;
        int numColor = getNumCharColor(charKind);
        muSelCharTask* task = m_selCharTask;
        color = m_charColorNo;
        do {
            color--;
            if (color < 0) {
                color = numColor - 1;
            }
        } while (isCharColorUsed(this, task, charKind, color));
        isTeamBattle = task->m_isTeamBattle;
        if (!isTeamBattle) {
            teamSet = m_teamSet;
            teamColor = m_teamColor;
            playerKind = m_playerKind;
            int kind = exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(this, m_charKind);
            setCharPic(kind, playerKind, color, isTeamBattle, teamColor, teamSet);
        }
        m_charColorNo = color;
    }
}

// The character that is picked: the form of Zelda or Samus, or the Pokemon, that the area has chosen.
// Puts a new character on the area: the first color of it that no other area uses, its mark and its picture.
void muSelCharPlayerArea::setCharKind(MuSelchkind charKind) {
    if (charKind != 0x28 && charKind != 0x29) {
        int color;
        int teamSet;
        int teamColor;
        int playerKind;
        bool isTeamBattle;
        for (color = 0; color < getNumCharColor(charKind); color++) {
            if (!isCharColorUsed(this, m_selCharTask, charKind, color)) {
                break;
            }
        }
        isTeamBattle = m_selCharTask->m_isTeamBattle;
        if (!isTeamBattle) {
            teamSet = m_teamSet;
            teamColor = m_teamColor;
            playerKind = m_playerKind;
            int kind = exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(this, m_charKind);
            setCharPic(kind, playerKind, color, isTeamBattle, teamColor, teamSet);
        }
        m_charColorNo = color;
    }
    MuSelchkind kind = static_cast<MuSelchkind>(exchangeCharKindDetail__19muSelCharPlayerAreaF11MuSelchkind(this, charKind));
    dispMarkKind(kind);
    setCharPic(kind, m_playerKind, m_charColorNo, m_selCharTask->m_isTeamBattle, m_teamColor, m_teamSet);
    m_charKind = charKind;
}

MuSelchkind muSelCharPlayerArea::exchangeCharKindDetail(MuSelchkind charKind) {
    switch (charKind) {
    case 14:
        charKind = static_cast<MuSelchkind>(sZeldaKinds[m_selectedZelda]);
        break;
    case 3:
        charKind = static_cast<MuSelchkind>(sSamusKinds[m_selectedSamus]);
        break;
    case 27:
        charKind = static_cast<MuSelchkind>(sPokeKinds[m_selectedPoke]);
        break;
    }
    return charKind;
}

// The color of the base of the area: none, the color of the team or of the player, or the color of the computers.
void muSelCharPlayerArea::dispBaseMdlColor(int playerKind, bool isTeamBattle, int teamColor) {
    float frame;
    switch (playerKind) {
    case 0:
        frame = 0.0f;
        break;
    case 2:
        frame = 9.0f;
        break;
    case 1:
        if (isTeamBattle) {
            frame = onePlusIndex(sTeamColorAnim[teamColor]);
        } else {
            frame = onePlusIndex(m_areaIdx);
        }
        break;
    }
    m_objs[Obj_Backplate]->setFrameMatCol(frame);
}

// The animation of the base of the area for the kind of its player.
void muSelCharPlayerArea::dispBaseMdlAnim(int playerKind) {
    const PicPool* pool = &sPicPool;
    float frame;
    float rate;
    switch (playerKind) {
    case 0:
        frame = pool->zero;
        rate = pool->zero;
        break;
    case 1:
        frame = pool->zero;
        rate = pool->one;
        break;
    case 2:
        frame = pool->fifteen;
        rate = pool->zero;
        break;
    }
    MuObject* base = m_objs[Obj_Backplate];
    base->setFrameNode(frame);
    base->m_modelAnim->m_anmObjChrRes->SetUpdateRate(rate);
    base->setFrameVisible(frame);
    base->m_modelAnim->m_anmObjVisRes->SetUpdateRate(rate);
}

// Picks the form of Zelda (Zelda or Sheik): the picture changes when the area has Zelda.
void muSelCharPlayerArea::setZeldas(int zelda) {
    int color;
    int playerKind;
    int charKind = m_charKind;
    m_selectedZelda = zelda;
    if (charKind == 14) {
        charKind = exchangeCharKindDetail(static_cast<MuSelchkind>(charKind));
        color = m_charColorNo;
        playerKind = m_playerKind;
        setCharPic(charKind, playerKind, color, isTeamBattle(), m_teamColor, m_teamSet);
    }
}

// Picks the Pokemon of the Pokemon Trainer (or the trainer himself).
void muSelCharPlayerArea::setPoke3(int poke) {
    int color;
    int playerKind;
    int charKind = m_charKind;
    m_selectedPoke = poke;
    if (charKind == 27) {
        charKind = exchangeCharKindDetail(static_cast<MuSelchkind>(charKind));
        color = m_charColorNo;
        playerKind = m_playerKind;
        setCharPic(charKind, playerKind, color, isTeamBattle(), m_teamColor, m_teamSet);
    }
}

static inline bool isSelCharTypeIn(int type, int first, int end) {
    bool in;
    if (type >= first && type < end) {
        in = true;
    } else {
        in = false;
    }
    return in;
}

// muMenuController::init (the map name); include/mu/mu_menu_controller.h calls it by this stand-in name.
extern "C" void fn_800B96E8(muMenuController* controller, int pad);

muSelCharPlayerArea::muSelCharPlayerArea()
    : _0(0), m_scnGroup(NULL), m_objProcTask(NULL), m_selCharHand(NULL), m_selCharCoin(NULL),
      m_areaIdx(0), m_playerKind(0), m_charKind(static_cast<MuSelchkind>(0)), m_charColorNo(0),
      m_teamColor(0), m_teamSet(0), m_nameId(-1), unk1CC(0), m_handi(0), m_cpLevel(0), unk1D8(0),
      m_controllerKind(static_cast<gfPadType::PadType>(4)), unk1E4(0), m_selectedZelda(0),
      m_selectedSamus(0), m_selectedPoke(0), m_selCharTask(NULL), m_charPicInter(false), m_unk1F9(false),
      unk40CPad(NULL), unk410Value(0), unk414(0), unk418(1), unk41CPad(NULL), unk420Value(0),
      unk424(false), unk425Pad(0), unk426Pad(0), unk428(0), unk42CPad(0), unk430Value(0),
      unk434(0xFF), unk435(0xFF), m_charPicData(NULL), m_charPicRes(), unk440(0),
      unk444(0xFF), unk445(0xFF), unk446(0xFF), unk447(0xFF) {
    m_baseMdlGroup = NULL;
    unk408Group = NULL;
    for (int index = 0; index < Obj_Num; ++index) m_objs[index] = NULL;
    fn_800B96E8(&m_menuController, 0);
}



// How the handicap of the area is shown: 0 not at all (the solo modes), 1 or 2 (the setting of the rules).
// HYPOTHESIS: the groups of the kinds of the select screen and the meaning of the values.
int muSelCharPlayerArea::getHandiDispMode() {
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    int group;
    if (isSelCharTypeIn(type, 0, 4)) { group = 0; goto groupSelected; }
    if (isSelCharTypeIn(type, 4, 12)) { group = 1; goto groupSelected; }
    {
        bool inGroup = isSelCharTypeIn(type, 12, 16);
        group = 3;
        if (!inGroup) goto groupSelected;
        group = 2;
    }
    groupSelected:
    if (group == 1) {
        return 0;
    }
    if (m_selCharTask->m_unk5D0) {
        return 2;
    }
    return m_selCharTask->m_handiMode == 2;
}

bool muSelCharPlayerArea::isTeamBattle() {
    return m_selCharTask->m_isTeamBattle;
}

extern "C" int fn_800AF6F0(int stock);
extern void* lbl_10_bss_8[2];
extern const u8 lbl_10_rodata_648[0x40];
extern const u8 lbl_10_rodata_688[0x8];

void muSelCharPlayerArea::clearCharPicTexResArchive() {
    lbl_10_bss_8[0] = nullptr;
}

void muSelCharPlayerArea::setCharPicTexResArchive(void* archive) {
    lbl_10_bss_8[0] = archive;
}

// Leaves the entry mode: the area gets the pad that pressed, and the hand goes back to where it started.
void muSelCharPlayerArea::changeEntryModeToNormalMode(int controllerNo) {
    removeObj(0x23);
    setControllerNo(controllerNo);
    m_menuController.setControllerID((u8)controllerNo);
    initDispSelect();
    muSelCharHand* hand = m_selCharHand;
    hand->m_pos.m_x = hand->m_startPos.m_x;
    hand->m_pos.m_y = hand->m_startPos.m_y;
    hand->m_pos.m_z = hand->m_startPos.m_z;
    _0 = 0;
}

// The number of the color of the coin and of the hand (see the header).
int muSelCharPlayerArea::getColorNo(bool asKind1) {
    int kind = asKind1 ? 1 : m_playerKind;
    switch (kind) {
    case 0:
        return 6;
    case 2:
        return 5;
    }
    if (m_selCharTask->m_isTeamBattle) {
        return sTeamColorAnim[m_teamColor] + 1;
    }
    return m_areaIdx + 1;
}

// The mark of the character on the base of the area: the two special marks, or the number of the stock kind.
void muSelCharPlayerArea::dispMarkKind(MuSelchkind charKind) {
    float frame;
    switch (charKind) {
    case 0x28:
        frame = 0.0f;
        break;
    case 0x29:
        frame = 30.0f;
        break;
    default:
        frame = (float)(fn_800AF6F0(muMenu::exchangeMuSelchkind2MuStockchkind(charKind)) + 1);
        break;
    }
    m_objs[Obj_FranchiseIcon]->setFrameTex(frame);
}

void muSelCharPlayerArea::submitFriendCertify() {
    g_muWifiInterfaceTask->requestExchangeFriendKey(m_areaIdx);
}

void muSelCharPlayerArea::createNameModel(nw4r::g3d::ResFile* resFile, int priority) {
    createObjResFile(lbl_10_rodata_648, 8, resFile, priority);
}

void muSelCharPlayerArea::createSingleModel(nw4r::g3d::ResFile* resFile, int priority) {
    createObjResFile(lbl_10_rodata_688, 1, resFile, priority);
}

void muSelCharPlayerArea::submitFriendApply() {
    g_muWifiInterfaceTask->requestExchangeFriendKey(m_areaIdx);
    unk425 = true;
}

// Shows the step of the Wi-Fi menu of the area on its panel, with the name of the friend in a friend battle.
// HYPOTHESIS: the parameter names (the last one is 1 at every call).
void muSelCharPlayerArea::dispWifiMenuSeq(int seq, u8 aid, int noSound) {
    int type;
    IfWifiprPlayer* player;
    muWifiInterfaceTask* wifi;
    player = unk41C;
    wifi = g_muWifiInterfaceTask;
    type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::getSelCharTypeGroup(type) == 2 && !m_selCharTask->unk640) {
        bool visible = seq != 0;
        if (visible != getWifiFriendProfileNameVisible()) {
            setWifiFriendProfileNameVisible(visible);
        }
        if (visible) {
            wchar_t name[11];
            wifi->getAIDName(aid, name);
            dispWifiFriendProfileName(name);
            dispWifiFriendProfileNameBaseColor();
        }
    }
    switch (seq) {
    case 0:
        if (noSound) {
            player->setWifiDispState(1);
        } else {
            g_sndSystem->playSE(static_cast<SndID>(0x2052), -1, 0, 0, -1);
            player->setWifiDispState(5);
        }
        break;
    case 1:
        g_sndSystem->playSE(static_cast<SndID>(0x2051), -1, 0, 0, -1);
        player->setWifiDispState(2);
        break;
    case 2:
        player->setWifiDispState(3);
        break;
    case 3:
        player->setWifiDispState(4);
        break;
    case 4:
        player->setWifiDispState(6);
        break;
    }
}

void muSelCharPlayerArea::dispWifiFriendProfileName(const wchar_t* name) {
    char nameUtf8[0x20];
    Message::utf16to8(nameUtf8, name);
    unk40C->printf(0x1D, nameUtf8);
}

void muSelCharPlayerArea::dispWifiFriendProfileNameBaseColor() {
    m_objs[37]->setFrameMatCol(m_areaIdx);
}

bool muSelCharPlayerArea::getWifiFriendProfileNameVisible() {
    return 0.0f != m_objs[37]->m_modelAnim->m_anmObjVisRes->GetFrame();
}

void muSelCharPlayerArea::openHandiList() {
    int kind;
    int handi;
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    int group;
    if (isSelCharTypeIn(type, 0, 4)) { group = 0; goto groupSelected; }
    if (isSelCharTypeIn(type, 4, 12)) { group = 1; goto groupSelected; }
    {
        bool inGroup = isSelCharTypeIn(type, 12, 16);
        group = 3;
        if (!inGroup) goto groupSelected;
        group = 2;
    }
    groupSelected:
    int mode;
    if (group == 1) mode = 0;
    else if (m_selCharTask->m_unk5D0) mode = 2;
    else mode = m_selCharTask->m_handiMode == 2;
    switch (mode) {
    case 1:
        kind = MuSelctChrList::Kind_Handi;
        handi = m_handi;
        break;
    case 2:
        kind = MuSelctChrList::Kind_Hp;
        handi = m_handi;
        break;
    }
    Vec3f pos;
    pos.m_x = pos.m_y = pos.m_z = 0.0f;
    m_chrList.open(kind, handi, &pos);
}

void muSelCharPlayerArea::setNameNo(int name) {
    dispName(name, m_playerKind, m_selCharTask->m_isTeamBattle, m_teamColor);
    m_nameId = name;
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (wifi) {
        wchar_t text[6];
        if (name >= 0) {
            int type = g_GameGlobal->m_selCharData->m_selCharType;
            int group;
            if (isSelCharTypeIn(type, 0, 4)) { group = 0; goto groupSelected; }
            if (isSelCharTypeIn(type, 4, 12)) { group = 1; goto groupSelected; }
            {
                bool inGroup = isSelCharTypeIn(type, 12, 16);
                group = 3;
                if (!inGroup) goto groupSelected;
                group = 2;
            }
            groupSelected:
            if (group == 2) {
                g_GameGlobal->getNameUTF16(name, text);
                goto sendName;
            }
        }
        text[0] = 0;
    sendName:
        wifi->setLocalPlayersOnamae(m_areaIdx, text, name < 0 ? 120 : static_cast<u8>(name));
    }
}


void muSelCharPlayerArea::setControllerNo(int controller) {
    m_controllerNo = controller;
    if ((controller >= 0) & (controller < 8)) {
        gfPadStatus status;
        g_gfPadSystem->getSysPadStatus(controller, &status);
        m_controllerKind = status.m_controllerType;
    } else {
        m_controllerKind = static_cast<gfPadType::PadType>(4);
    }
    dispControllerKind(m_playerKind, m_controllerKind, m_controllerNo);
    if (controller < 0) forceCloseList();
    if (controller >= 0) m_menuController.setControllerID(static_cast<u8>(controller));
    m_selCharHand->updateControllerNo();
}

extern const u8 lbl_10_rodata_744[6][2];
extern char lbl_10_data_B08[0x18];

void muSelCharPlayerArea::colorChangePointed(int pointed) {
    if (!m_selCharTask->m_isTeamBattle) return;
    int anim;
    int teamColor = m_teamColor;
    if (pointed >= 0) anim = lbl_10_rodata_744[teamColor][1];
    else anim = lbl_10_rodata_744[teamColor][0];
    const char* name = lbl_10_data_B08;
    static MuAnimNameData animations[] = {
        {0.0f, 0.0f, 0, name, 0x10},
        {30.0f, 30.0f, 0, name, 0x10},
        {60.0f, 60.0f, 0, name, 0x10},
        {0.0f, 29.0f, 1, name, 0x10},
        {30.0f, 59.0f, 1, name, 0x10},
        {60.0f, 89.0f, 1, name, 0x10}
    };
    m_objs[Obj_Frag]->setAnimName(&animations[anim], false);
}

void muSelCharPlayerArea::initCharKind(MuSelchkind charKind) {
    switch (charKind) {
    case Selch_Samus: m_selectedSamus = 0; charKind = Selch_Samus; break;
    case Selch_SZeroSuit: m_selectedSamus = 0; charKind = Selch_Samus; break;
    case Selch_Zelda: m_selectedZelda = 0; charKind = Selch_Zelda; break;
    case Selch_Sheik: m_selectedZelda = 1; charKind = Selch_Zelda; break;
    case Selch_PokeTrainer: m_selectedPoke = 0; charKind = Selch_PokeTrainer; break;
    case Selch_PokeLizardon: m_selectedPoke = 1; charKind = Selch_PokeTrainer; break;
    case Selch_PokeZenigame: m_selectedPoke = 2; charKind = Selch_PokeTrainer; break;
    case Selch_PokeFushigisou: m_selectedPoke = 3; charKind = Selch_PokeTrainer; break;
    }
    m_charKind = charKind;
}

extern const GXColor lbl_10_rodata_750[6];

void muSelCharPlayerArea::dispWifiFriendName(const wchar_t* name, bool isTeamBattle, int teamColor) {
    GXColor color = lbl_10_rodata_750[isTeamBattle ? sTeamColorAnim[teamColor] : m_areaIdx];
    unk40C->setFontColor(0x1E, color.r, color.g, color.b, 255);
    char nameUtf8[0x14];
    Message::utf16to8(nameUtf8, name);
    unk40C->printf(0x1E, nameUtf8);
}

extern const u8 lbl_10_rodata_6AC[8];
void ScnObj_EnableCallbackTiming(nw4r::g3d::ScnObj* obj, u32 timing);
void ScnObj_EnableCallbackExecOp(nw4r::g3d::ScnObj* obj, u32 op);

void muSelCharPlayerArea::bindCalcWorldFlag() {
    nw4r::g3d::ScnMdl* model;
    for (int index = 0; index < 7; ++index) {
        int obj;
        if (index >= 0 && index < 7) obj = lbl_10_rodata_6AC[index];
        else obj = Obj_Num;
        MuObject* object = m_objs[obj];
        if (object) {
            model = object->getSceneModel();
            m_calcWorldCBs[index].m_next = model->m_callback;
            model->m_callback = &m_calcWorldCBs[index];
            ScnObj_EnableCallbackExecOp(model, 4);
            ScnObj_EnableCallbackTiming(model, 1);
        }
    }
}

void muSelCharPlayerArea::getDefName(char* name) {
    int nameNumber = unk1CC;
    int length;
    const char* message = unk40C->getMsgData(nameNumber > 0, &length);
    memcpy(name, message, length);
    char number[16];
    if (nameNumber > 0) sprintf(number, "%02d", nameNumber);
    else sprintf(number, "%2d", m_areaIdx + 1);
    strcpy(name + length, number);
}

void muSelCharPlayerArea::nameEntryButtonPointed(int pointed) {
    MuObject* object = m_objs[Obj_TagBtn];
    float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (pointed >= 0) {
        if (0.0f == rate) object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    } else {
        if (0.0f != rate) {
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
    }
}

u8 muSelCharPlayerArea::getWifiAID(u8* localPlayer) {
    u8 player;
    u8 aid = g_muWifiInterfaceTask->getPlayerArea(m_areaIdx, &player);
    if (aid == 0xFF) {
        player = 0xFF;
    }
    *localPlayer = player;
    return aid;
}

muSelCharPlayerArea* muSelCharPlayerArea::create(void* data) {
    muSelCharPlayerArea* area = new (Heaps::MenuInstance) muSelCharPlayerArea;
    area->initProc(data);
    return area;
}

void muSelCharPlayerArea::wifiRequestPlayerEntry(int entry) {
    if (g_muWifiInterfaceTask->requestApproval(m_areaIdx)) {
        dispWifiDispState(2);
        unk42C = entry;
        unk426Flag = true;
    }
}

nw4r::g3d::ResFile* muSelCharPlayerArea::getCharPicTexResFile(int charKind) {
    int stockKind = muMenu::exchangeMuSelchkind2MuStockchkind(charKind);
    int fileIndex = muMenu::exchangeGmCharacterKind2Something(stockKind);
    void* compressed = static_cast<gfArchive*>(lbl_10_bss_8[0])->getData(Data_Type_Misc, fileIndex, 0xFFFE);
    CXUncompressLZ(compressed, m_charPicData);
    DCFlushRange(m_charPicData, 0x40000);
    m_charPicRes = nw4r::g3d::ResFile(m_charPicData);
    nw4r::g3d::ResFile::Init(&m_charPicRes);
    return &m_charPicRes;
}


void muSelCharPlayerArea::dispCharPicEffect() {
    m_objs[Obj_CharPic]->changeAnimN(1, 0x10, true, false);
    m_objs[Obj_Unk5]->setFrameMatCol(1.0f);
    m_objs[Obj_Unk5]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
    m_unk1F9 = true;
}

extern char lbl_10_data_BA8[8];

void muSelCharPlayerArea::setWifiFriendProfileNameVisible(bool visible) {
    m_objs[37]->setFrameVisible(visible ? 1.0f : 0.0f);
    if (!visible) {
        unk40C->printf(0x1D, lbl_10_data_BA8);
        unk40C->printf(0x1E, lbl_10_data_BA8);
    }
}

extern const u8 lbl_10_rodata_690[0x18];

void muSelCharPlayerArea::createWifiModel(nw4r::g3d::ResFile* resFile, int priority) {
    createObjResFile(lbl_10_rodata_690, 3, resFile, priority);
    int playerNo = m_areaIdx;
    unk41C = new (Heaps::MenuInstance) IfWifiprPlayer(playerNo, 1);
    unk41C->createModel(resFile, priority);
}

void muSelCharPlayerArea::playerKindButtonPointed(int hand) {
    MuObject* object = m_objs[Obj_Nameplate];
    float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (hand >= 0) {
        if (0.0f == rate) {
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        }
    } else {
        if (0.0f != rate) {
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
    }
}

void muSelCharPlayerArea::cpLevelButtonPointed(int hand) {
    MuObject* object = m_objs[Obj_ComputerLvl];
    float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (hand >= 0) {
        if (0.0f == rate) {
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        }
    } else {
        if (0.0f != rate) {
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
    }
}

void muSelCharPlayerArea::wifiFriendCommandButtonPointed(int hand) {
    MuObject* object = m_objs[38];
    float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
    if (hand >= 0) {
        if (0.0f == rate) {
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(1.0f);
        }
    } else {
        if (0.0f != rate) {
            object->setFrameMatCol(0.0f);
            object->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(0.0f);
        }
    }
}

void muSelCharPlayerArea::handiButtonPointed(int hand) {
    MuObject* object = m_objs[Obj_Handicap];
    if (object) {
        float rate = object->m_modelAnim->m_anmObjMatClrRes->GetUpdateRate();
        if (hand >= 0) {
            if (0.0f == rate) {
                object->changeAnimN(1, 0x10, true, false);
            }
        } else {
            if (0.0f != rate) {
                object->changeAnimN(0, 0x10, false, false);
                object->setFrameMatCol(m_handi);
            }
        }
    }
}

void muSelCharPlayerArea::createObjResFile(const void* descriptors, int count, nw4r::g3d::ResFile* resFile, int priority) {
    int num;
    int index;
    int instance;
    // HYPOTHESIS: eight-byte descriptors contain a model name, index range and priority.
    const struct {
        const char* unk0;
        u8 unk4;
        u8 unk5;
        u8 unk6;
        u8 unk7;
    }* model = static_cast<const __typeof__(*model)*>(descriptors);
    for (index = 0; index < count; index++, model++) {
        num = 1;
        if (model->unk4 < model->unk5) {
            num = model->unk5 - model->unk4;
        }
        for (instance = 0; instance < num; instance++) {
            MuObject* object = MuObject::create(resFile, model->unk0, model->unk6 + priority, NULL, Heaps::MenuInstance);
            m_objs[model->unk4 + instance] = object;
            char animName[0x40];
            strcpy(animName, model->unk0);
            strcat(animName, "__0");
            object->changeAnimN(animName);
            if (object->m_modelAnim != NULL) {
                object->m_modelAnim->setUpdateRate(0.0f);
            }
        }
    }
}

extern const u32 lbl_10_rodata_788[4];

// HYPOTHESIS: an inline accessor returns the area controller status by value.

inline gfPadStatus muSelCharPlayerArea::getPadStatus() {
    gfPadStatus pad;
    if (m_controllerNo >= 0) {
        g_gfPadSystem->getSysPadStatus(m_controllerNo, &pad);
    } else {
        memset(&pad, 0, sizeof(pad));
    }
    return pad;
}

bool muSelCharPlayerArea::isColorIncButtonPushed() {
    gfPadStatus pad = getPadStatus();
    return (pad.m_buttonsPressedThisFrame.bits & lbl_10_rodata_788[pad.m_controllerType]) != 0;
}

extern const int lbl_10_rodata_590[12];

void muSelCharPlayerArea::wifiFriendMain() {
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (unk428 > 0 && --unk428 > 0) {
        return;
    }
    if (unk426Flag) {
        int permitted = wifi->isPermittedEntry(m_areaIdx);
        if (permitted == 1 || permitted == 2) {
            if (permitted == 1) {
                int entry = unk42C;
                unk41C->setWifiDispState(0);
                unk420Value = 0;
                removeObj(0x25);
                removeObj(0x26);
                removeObj(0x27);
                m_controllerNo = entry;
                if (entry >= 0) {
                    m_menuController.setControllerID(static_cast<u8>(entry));
                }
                initDispSelect();
                if (entry >= 0) {
                    muSelCharHand* hand = m_selCharHand;
                    hand->m_pos = hand->m_startPos;
                }
                _0 = 0;
                setPlayerKind(1);
                unk1D8 = 0;
                dispNumStar(0, m_playerKind);
                g_sndSystem->playSE(static_cast<SndID>(0x26), -1, 0, 0, -1);
            } else {
                dispWifiDispState(3);
                unk428 = 0x78;
                wifi->exitNodePlayer(m_areaIdx);
            }
            unk426Flag = false;
        }
    } else {
        int state = lbl_10_rodata_590[getWifiStateByWifiCond()];
        if (state == 0) {
            int type = g_GameGlobal->m_selCharData->m_selCharType;
            if (static_cast<u32>(type - 13) > 2 && m_selCharTask->isWifiGameMaster()) {
                state = 1;
            }
        }
        if (state != unk430Value) {
            dispWifiDispState(state);
            if (state == 1) {
                g_sndSystem->playSE(static_cast<SndID>(0x2052), -1, 0, 0, -1);
            }
        }
    }
}

extern const u32 lbl_10_rodata_798[8];

bool muSelCharPlayerArea::isColorDecButtonPushed() {
    gfPadStatus pad = getPadStatus();
    return (pad.m_buttonsPressedThisFrame.bits & lbl_10_rodata_798[pad.m_controllerType]) != 0;
}

// A computer takes the area over wifi: the entry models go away and the area becomes a computer.
void muSelCharPlayerArea::wifiCPUPlayerEntry() {
    g_muWifiInterfaceTask->setCpuPlayerArea(m_areaIdx, 1);
    unk41C->setWifiDispState(0);
    unk420Value = 0;
    removeObj(0x25);
    removeObj(0x26);
    removeObj(0x27);
    m_controllerNo = -1;
    initDispSelect();
    _0 = 0;
    setPlayerKind(2);
}

muSelCharPlayerArea::~muSelCharPlayerArea() {
    if (m_selCharCoin) {
        delete m_selCharCoin;
    }
    if (m_selCharHand) {
        m_selCharHand->exit();
    }
    if (m_objProcTask) {
        static_cast<gfTask*>(m_objProcTask)->exit();
        m_objProcTask = NULL;
    }
    for (int index = 0; index < 2; ++index) {
        nw4r::g3d::ScnMdlExpand* group = (&m_baseMdlGroup)[index];
        if (group) {
            group->Destroy();
        }
    }
    for (int index = 0; index < Obj_Num; ++index) {
        if (m_objs[index]) {
            delete m_objs[index];
        }
    }
    if (unk41C) {
        delete unk41C;
    }
    if (unk40C) {
        delete unk40C;
    }
    if (m_charPicData) {
        gfHeapManager::free(m_charPicData);
        m_charPicData = NULL;
    }
}

// The hand stores the mode through a pointer. Defined after the caller so the check stays.
static int readHandMode(muSelCharHand* hand, int* arg);

// Closes a list the hand of this area still has open, then puts that hand back to moving.
void muSelCharPlayerArea::forceCloseList() {
    int modeArg;
    int* pArg = &modeArg;
    muSelCharHand* hand;
    int index;
    int closed = 0;
    for (index = 0; index < m_selCharTask->m_numPlayerAreas; ++index) {
        hand = m_selCharTask->getHand(index);
        int mode = readHandMode(hand, pArg);
        switch (mode) {
        case 5:
            if (modeArg == m_areaIdx) {
                m_chrList.close();
                closed = 1;
            }
            break;
        case 6:
            if (modeArg == m_areaIdx) {
                m_chrList.close();
                closed = 1;
            }
            break;
        case 7:
            if (modeArg == m_areaIdx) {
                m_chrList.clearDisableName();
                m_chrList.close();
                closed = 1;
            }
            break;
        case 8:
            if (modeArg == m_areaIdx) {
                m_nameEntry.close();
                closed = 1;
            }
            break;
        }
        if (closed) {
            hand->setMode(0, 0);
            break;
        }
    }
}

// Finishes the flash of the character picture once its color animation has played out.
void muSelCharPlayerArea::charPicEffectMain() {
    const PicPool* pool = &sPicPool;
    MuObject* charPic = m_objs[Obj_CharPic];
    if (!m_unk1F9) {
        return;
    }
    float frame = m_objs[Obj_Unk5]->m_modelAnim->m_anmObjMatClrRes->GetFrame();
    if (frame >= pool->twenty) {
        charPic->changeAnimN(0, 0x10, false, false);
        float col = m_charPicInter ? pool->one : pool->zero;
        charPic->setFrameMatCol(col);
        m_objs[Obj_Unk5]->m_modelAnim->m_anmObjMatClrRes->SetUpdateRate(pool->zero);
        m_unk1F9 = false;
    }
}

static int readHandMode(muSelCharHand* hand, int* arg) {
    if (arg) {
        *arg = hand->m_modeArg;
    }
    return hand->m_mode;
}

// HYPOTHESIS: only the count of the friends held by the matching manager is used here.
struct SelCharMatchingHyp {
    char _pad[0x3408];
    int m_friendCount;
};
extern SelCharMatchingHyp* lbl_805A0434;
extern const int lbl_10_rodata_590[12];
extern "C" int fn_800C9F14(muWifiInterfaceTask* self, int index);

// The state that the wifi conditions give to the area (0 when the select screen is not the wifi one).
// HYPOTHESIS: the values are the states that dispWifiDispState shows.
int muSelCharPlayerArea::getWifiStateByWifiCond() {
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    int group;
    if (isSelCharTypeIn(type, 0, 4)) { group = 0; goto groupSelected; }
    if (isSelCharTypeIn(type, 4, 12)) { group = 1; goto groupSelected; }
    {
        bool inGroup = isSelCharTypeIn(type, 12, 16);
        group = 3;
        if (!inGroup) goto groupSelected;
        group = 2;
    }
    groupSelected:
    if (group != 2) {
        return 0;
    }
    if (unk428 > 0) {
        return 2;
    }
    if (unk426Flag) {
        return 1;
    }
    muWifiInterfaceTask* wifi = g_muWifiInterfaceTask;
    if (!fn_800C9F14(wifi, m_areaIdx)) {
        return 0;
    }
    if (wifi->isExchangingFriendKey(m_areaIdx)) {
        return 5;
    }
    if (wifi->getFriendAIDIndex(m_areaIdx) >= 0) {
        return 5;
    }
    if (unk425) {
        return 4;
    }
    if (wifi->isRequestedExchangeFriendKey(m_areaIdx)) {
        return 7;
    }
    if (!wifi->isEnoughRoomForFriendList(m_areaIdx) || lbl_805A0434->m_friendCount >= 0x40) {
        return 6;
    }
    return 3;
}

extern "C" void fn_10_11F04(void* self);

// A player leaves the area over wifi: the hand takes the coin back and the area closes. In a friend battle the
// panel then shows the friend again.
void muSelCharPlayerArea::wifiExitPlayer() {
    int state;
    g_muWifiInterfaceTask->exitNodePlayer(m_areaIdx);
    muSelCharHand* hand = m_selCharCoin->m_hand;
    if (hand) {
        int areaIdx = m_areaIdx;
        int playerNo = hand->getPlayerNo();
        if (playerNo != areaIdx) {
            hand->m_selCharCoin = nullptr;
            hand->m_scale = sLooseScale[0];
            hand->updateMtx();
            muSelCharHand* ownHand = m_selCharHand;
            muSelCharCoin* coin = m_selCharCoin;
            ownHand->m_selCharCoin = coin;
            if (!coin) {
                ownHand->m_scale = sLooseScale[0];
                ownHand->updateMtx();
            } else {
                ownHand->m_scale = sHeldScale[0];
                ownHand->updateMtx();
            }
            m_selCharCoin->setHand(m_selCharHand);
        }
    }
    fn_10_11F04(this);
    m_controllerNo = -1;
    m_selCharHand->updateControllerNo();
    m_selCharCoin->getCursorObj()->m_sceneModel->DetachFromParent();
    unk420Value = fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx);
    unk434 = getWifiAID(&unk435);
    dispWifiMenuSeq(unk420Value, unk434, 1);
    {
        int seq;
        muWifiInterfaceTask* wifi;
        int type;
        seq = unk420Value;
        wifi = g_muWifiInterfaceTask;
        type = g_GameGlobal->m_selCharData->m_selCharType;
        if (muSelCharTask::getSelCharTypeGroup(type) == 2 && !m_selCharTask->unk640 && seq) {
            wchar_t name[10];
            wifi->getGlobalPlayersOnamae(m_areaIdx, name, 0);
            dispWifiFriendName(name, isTeamBattle(), m_teamColor);
        }
    }
    unk424 = false;
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::getSelCharTypeGroup(type) == 2 && !m_selCharTask->unk640) {
        addObj(0x25);
        addObj(0x26);
        m_objs[0x26]->changeAnimN(1, 0x10, true, false);
        state = sWifiDispStates[getWifiStateByWifiCond()];
        if (state == 0) {
            int selType = g_GameGlobal->m_selCharData->m_selCharType;
            if (static_cast<u32>(selType - 13) > 2 && m_selCharTask->isWifiGameMaster()) {
                state = 1;
            }
        }
        dispWifiDispState(state);
    }
    setPlayerKind(0);
    _0 = 1;
}

// The computer of the area leaves over wifi, the same way as a player.
void muSelCharPlayerArea::wifiExitCpuPlayer() {
    int state;
    g_muWifiInterfaceTask->setCpuPlayerArea(m_areaIdx, 0);
    muSelCharHand* hand = m_selCharCoin->m_hand;
    if (hand) {
        int areaIdx = m_areaIdx;
        int playerNo = hand->getPlayerNo();
        if (playerNo != areaIdx) {
            hand->m_selCharCoin = nullptr;
            hand->m_scale = sLooseScale[0];
            hand->updateMtx();
            muSelCharHand* ownHand = m_selCharHand;
            muSelCharCoin* coin = m_selCharCoin;
            ownHand->m_selCharCoin = coin;
            if (!coin) {
                ownHand->m_scale = sLooseScale[0];
                ownHand->updateMtx();
            } else {
                ownHand->m_scale = sHeldScale[0];
                ownHand->updateMtx();
            }
            m_selCharCoin->setHand(m_selCharHand);
        }
    }
    fn_10_11F04(this);
    m_controllerNo = -1;
    m_selCharHand->updateControllerNo();
    m_selCharCoin->getCursorObj()->m_sceneModel->DetachFromParent();
    unk420Value = fn_800C9F14(g_muWifiInterfaceTask, m_areaIdx);
    unk434 = getWifiAID(&unk435);
    dispWifiMenuSeq(unk420Value, unk434, 1);
    {
        int seq;
        muWifiInterfaceTask* wifi;
        int type;
        seq = unk420Value;
        wifi = g_muWifiInterfaceTask;
        type = g_GameGlobal->m_selCharData->m_selCharType;
        if (muSelCharTask::getSelCharTypeGroup(type) == 2 && !m_selCharTask->unk640 && seq) {
            wchar_t name[10];
            wifi->getGlobalPlayersOnamae(m_areaIdx, name, 0);
            dispWifiFriendName(name, isTeamBattle(), m_teamColor);
        }
    }
    unk424 = false;
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::getSelCharTypeGroup(type) == 2 && !m_selCharTask->unk640) {
        addObj(0x25);
        addObj(0x26);
        m_objs[0x26]->changeAnimN(1, 0x10, true, false);
        state = sWifiDispStates[getWifiStateByWifiCond()];
        if (state == 0) {
            int selType = g_GameGlobal->m_selCharData->m_selCharType;
            if (static_cast<u32>(selType - 13) > 2 && m_selCharTask->isWifiGameMaster()) {
                state = 1;
            }
        }
        dispWifiDispState(state);
    }
    setPlayerKind(0);
    _0 = 1;
}

#include <gf/gf_pad_status.h>
// TODO: clean up, give variables real names
namespace jj_114FC {

extern "C" {
void* create__5MuMsgFUlQ25Heaps8HeapTypeUl(u32, u32, u32);
void allocMsgBuf__5MuMsgFUlUl(void*, u32, u32);
void setMsgData__5MuMsgFPv(void*, void*);
void attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(void*, u32, void*, u32, f32);
void setFontType__5MuMsgFUlUl(void*, u32, u32);
void setAlignMode__5MuMsgFUlQ25MuMsg9AlignMode(void*, u32, u32);
void setFontWidthModeFixed__5MuMsgFUlf(void*, u32, f32);
extern f32 lbl_10_rodata_56C;
extern f32 lbl_10_rodata_570;
}

extern "C" void fn_10_114FC(void* self, void* data) {
    void* msg;
    char* s = (char*)self;
    int i;
    u32 idx;
    char* p;

    msg = create__5MuMsgFUlQ25Heaps8HeapTypeUl(3, 0x2a, 0x2b);
    *(void**)(s + 0x40c) = msg;
    allocMsgBuf__5MuMsgFUlUl(msg, 0x100, 0x1f);
    setMsgData__5MuMsgFPv(msg, data);
    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 0, *(void**)((char*)*(void**)(s + 0xd0) + 0x10), 0, lbl_10_rodata_56C);
    setFontType__5MuMsgFUlUl(msg, 0, 1);

    p = s;
    for (i = 0; i < 9; i++) {
        idx = i + 1;
        attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, idx, *(void**)((char*)*(void**)(p + 0xf0) + 0x10), 0, lbl_10_rodata_56C);
        setFontType__5MuMsgFUlUl(msg, idx, 1);
        p += 4;
    }

    p = s;
    for (i = 0; i < 9; i++) {
        idx = i + 10;
        attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, idx, *(void**)((char*)*(void**)(p + 0xf0) + 0x10), 1, lbl_10_rodata_56C);
        setFontType__5MuMsgFUlUl(msg, idx, 1);
        p += 4;
    }

    p = s;
    for (i = 0; i < 9; i++) {
        idx = i + 0x13;
        attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, idx, *(void**)((char*)*(void**)(p + 0xf0) + 0x10), 2, lbl_10_rodata_56C);
        setFontType__5MuMsgFUlUl(msg, idx, 1);
        p += 4;
    }

    attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 0x1c, *(void**)((char*)*(void**)(s + 0x11c) + 0x10), 0, lbl_10_rodata_56C);
    setFontType__5MuMsgFUlUl(msg, 0x1c, 1);
    setAlignMode__5MuMsgFUlQ25MuMsg9AlignMode(msg, 0x1c, 1);
    setFontWidthModeFixed__5MuMsgFUlf(msg, 0x1c, lbl_10_rodata_570);

    s = *(char**)(s + 0x144);
    if (s != NULL) {
        attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 0x1d, *(void**)(s + 0x10), 0, lbl_10_rodata_56C);
        setFontType__5MuMsgFUlUl(msg, 0x1d, 1);
        attachScnMdlSimple__5MuMsgFUlPQ34nw4r3g3d12ScnMdlSimpleUlf(msg, 0x1e, *(void**)(s + 0x10), 1, lbl_10_rodata_56C);
        setFontType__5MuMsgFUlUl(msg, 0x1e, 1);
    }
}
}

// TODO: clean up, give variables real names
namespace jj_11C50 {
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

struct muSelCharPlayerArea {
    char pad0[0xAC];
    void* unkAC;
    char padB0[0x24];
    void* unkD4;
    char padD8[0xD0];
    s32 unk1A8;
    s32 unk1AC;
    char pad1B0[4];
    s32 unk1B4;
    s32 unk1B8;
    char pad1BC[4];
    s32 unk1C0;
    char pad1C4[4];
    s32 unk1C8;
    char pad1CC[4];
    s32 unk1D0;
    s32 unk1D4;
    s32 unk1D8;
    s32 unk1DC;
    char pad1E0[0x224];
    s32 unk404;
};

struct GGSub {
    char pad[4];
    u8 unk4;
};

struct GG {
    char pad[0x10];
    GGSub* unk10;
};

class VIface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(s32, s32);
};

extern u8 lbl_10_rodata_574[];
extern f32 lbl_10_rodata_578;

extern "C" {
void addObj__19muSelCharPlayerAreaFi(void* self, s32 idx);
void dispMarkKind__19muSelCharPlayerAreaF11MuSelchkind(void* self, s32 v);
void dispHandi__19muSelCharPlayerAreaFi(void* self, s32 v);
void setHandiVisible__19muSelCharPlayerAreaFb(void* self, s32 v);
void dispCpLevel__19muSelCharPlayerAreaFi(void* self, s32 v);
void dispNumStar__19muSelCharPlayerAreaFii(void* self, s32 a, s32 b);
s32 getControllerKind__19muSelCharPlayerAreaFv(void* self);
s32 getHandiDispMode__19muSelCharPlayerAreaFv(void* self);
void fn_10_16158(void* self);
void dispBaseMdlColor__19muSelCharPlayerAreaFibi(void* self, s32 a, s32 b, s32 c);
void dispBaseMdlAnim__19muSelCharPlayerAreaFi(void* self, s32 a);
void dispPlayerNum__19muSelCharPlayerAreaFi(void* self, s32 a);
void dispMarkColor__19muSelCharPlayerAreaFibi(void* self, s32 a, s32 b, s32 c);
void dispNameEntryButtonVisible__19muSelCharPlayerAreaFii(void* self, s32 a, u8 b);
void dispNameEntryButtonColor__19muSelCharPlayerAreaFbi(void* self, s32 a, s32 b);
void fn_10_16CDC(void* self, s32 a, u8 b);
void dispPlayerKindButtonColor__19muSelCharPlayerAreaFibi(void* self, s32 a, s32 b, s32 c);
void dispControllerKind__19muSelCharPlayerAreaFiii(void* self, s32 a, s32 b, s32 c);
void dispCpLevelVisible__19muSelCharPlayerAreaFi(void* self, s32 a);
void addToBaseMdl__19muSelCharPlayerAreaFi(void* self, u32 idx);
void dispName__19muSelCharPlayerAreaFiibi(void* self, s32 a, s32 b, s32 c, s32 d);
void updatePlayerNo__13muSelCharHandFv(s32 a);
void updateColorNo__13muSelCharHandFv(s32 a);
void updateControllerNo__13muSelCharHandFv(s32 a);
void updatePlayerKind__13muSelCharCoinFv(s32 a);
s32 isTeamBattle__19muSelCharPlayerAreaFv(void* self);
void setFrameVisible__8MuObjectFf(void* self, float f);
}

extern "C" void initDispSelect__19muSelCharPlayerAreaFv(muSelCharPlayerArea* arg0) {
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r30_3;
    s32 temp_r30_4;
    s32 temp_r30_5;
    s32 temp_r29;
    s32 temp_r29_2;
    u8* var_r29;
    s32 var_r28;
    void* temp_r3;

    var_r29 = lbl_10_rodata_574;
    var_r28 = 0;
    temp_r30 = arg0->unk404;
    do {
        addToBaseMdl__19muSelCharPlayerAreaFi(arg0, *var_r29);
        var_r28 += 1;
        var_r29 += 1;
    } while (var_r28 < 4);
    setFrameVisible__8MuObjectFf(arg0->unkD4, lbl_10_rodata_578);
    getHandiDispMode__19muSelCharPlayerAreaFv(arg0);
    dispHandi__19muSelCharPlayerAreaFi(arg0, arg0->unk1D0);
    if ((getHandiDispMode__19muSelCharPlayerAreaFv(arg0) == 1) || (getHandiDispMode__19muSelCharPlayerAreaFv(arg0) == 2)) {
        setHandiVisible__19muSelCharPlayerAreaFb(arg0, 1);
    }
    temp_r3 = arg0->unkAC;
    ((VIface*)temp_r3)->v11(*(s32*)((u8*)temp_r3 + 0xE4), temp_r30);
    addObj__19muSelCharPlayerAreaFi(arg0, 8);
    temp_r30_2 = arg0->unk1B4;
    dispBaseMdlColor__19muSelCharPlayerAreaFibi(arg0, temp_r30_2, isTeamBattle__19muSelCharPlayerAreaFv(arg0), arg0->unk1C0);
    dispBaseMdlAnim__19muSelCharPlayerAreaFi(arg0, arg0->unk1B4 != 0);
    dispPlayerNum__19muSelCharPlayerAreaFi(arg0, arg0->unk1B4);
    dispMarkKind__19muSelCharPlayerAreaF11MuSelchkind(arg0, arg0->unk1B8);
    temp_r30_3 = arg0->unk1B4;
    dispMarkColor__19muSelCharPlayerAreaFibi(arg0, temp_r30_3, isTeamBattle__19muSelCharPlayerAreaFv(arg0), arg0->unk1C0);
    dispNameEntryButtonVisible__19muSelCharPlayerAreaFii(arg0, arg0->unk1B4, ::g_GameGlobal->m_selCharData->m_selCharType);
    dispNameEntryButtonColor__19muSelCharPlayerAreaFbi(arg0, isTeamBattle__19muSelCharPlayerAreaFv(arg0), arg0->unk1C0);
    fn_10_16CDC(arg0, arg0->unk1B4, ::g_GameGlobal->m_selCharData->m_selCharType);
    temp_r30_4 = arg0->unk1B4;
    dispPlayerKindButtonColor__19muSelCharPlayerAreaFibi(arg0, temp_r30_4, isTeamBattle__19muSelCharPlayerAreaFv(arg0), arg0->unk1C0);
    temp_r30_5 = arg0->unk1B4;
    temp_r29 = arg0->unk1C8;
    dispName__19muSelCharPlayerAreaFiibi(arg0, temp_r29, temp_r30_5, isTeamBattle__19muSelCharPlayerAreaFv(arg0), arg0->unk1C0);
    dispCpLevelVisible__19muSelCharPlayerAreaFi(arg0, arg0->unk1B4);
    dispCpLevel__19muSelCharPlayerAreaFi(arg0, arg0->unk1D4);
    fn_10_16158(arg0);
    temp_r29_2 = arg0->unk1B4;
    dispControllerKind__19muSelCharPlayerAreaFiii(arg0, temp_r29_2, getControllerKind__19muSelCharPlayerAreaFv(arg0), arg0->unk1DC);
    dispNumStar__19muSelCharPlayerAreaFii(arg0, arg0->unk1D8, arg0->unk1B4);
    updatePlayerKind__13muSelCharCoinFv(arg0->unk1AC);
    updatePlayerNo__13muSelCharHandFv(arg0->unk1A8);
    updateColorNo__13muSelCharHandFv(arg0->unk1A8);
    updateControllerNo__13muSelCharHandFv(arg0->unk1A8);
}
}

// TODO: clean up, give variables real names
namespace jj_11F04 {
extern "C" {
extern void setPlayerKind__19muSelCharPlayerAreaFi(void* self, int a);
extern void forceCloseList__19muSelCharPlayerAreaFv(void* self);
extern void removeFromBaseMdl__19muSelCharPlayerAreaFi(void* self, unsigned char c);
extern void setHandiVisible__19muSelCharPlayerAreaFb(void* self, int a);
extern void removeObj__19muSelCharPlayerAreaFi(void* self, int a);
extern void dispNameEntryButtonVisible__19muSelCharPlayerAreaFii(void* self, int a, unsigned char b);
extern void dispCpLevelVisible__19muSelCharPlayerAreaFi(void* self, int a);
extern void fn_10_16158(void* self);
extern void updatePlayerKind__13muSelCharCoinFv(void* a);
extern void updatePlayerNo__13muSelCharHandFv(void* a);
extern void updateColorNo__13muSelCharHandFv(void* a);
extern void updateControllerNo__13muSelCharHandFv(void* a);
extern void* g_GameGlobal;
}

extern const unsigned char lbl_10_rodata_57C[12];

struct VObj {
    virtual void v0(void*);
    virtual void v1(void*);
    virtual void v2(void*);
    virtual void v3(void*);
    virtual void v4(void*);
    virtual void v5(void*);
    virtual void v6(void*);
    virtual void v7(void*);
    virtual void v8(void*);
    virtual void v9(void*);
    virtual void v10(void*);
    virtual void v11(void*);
    virtual void v12(void*);
    virtual void v13(void*);
    virtual void v14(void*);
    virtual void v15(void*);
};

extern "C" void fn_10_11F04(void* self) {
    u8* base = (u8*)self;
    setPlayerKind__19muSelCharPlayerAreaFi(self, 0);
    forceCloseList__19muSelCharPlayerAreaFv(self);
    VObj* field = *(VObj**)(base + 0x404);
    const unsigned char* p = lbl_10_rodata_57C;
    for (int i = 0; i < 4; i++) {
        removeFromBaseMdl__19muSelCharPlayerAreaFi(self, *p);
        p++;
    }
    setHandiVisible__19muSelCharPlayerAreaFb(self, 0);
    VObj* obj = *(VObj**)(base + 0xAC);
    obj->v13(field);
    removeObj__19muSelCharPlayerAreaFi(self, 8);
    {
        char* gg = *(char**)&g_GameGlobal;
        unsigned char v = *(unsigned char*)(*(char**)(gg + 0x10) + 4);
        dispNameEntryButtonVisible__19muSelCharPlayerAreaFii(self, 0, v);
    }
    dispCpLevelVisible__19muSelCharPlayerAreaFi(self, 0);
    fn_10_16158(self);
    updatePlayerKind__13muSelCharCoinFv(*(void**)(base + 0x1AC));
    updatePlayerNo__13muSelCharHandFv(*(void**)(base + 0x1A8));
    updateColorNo__13muSelCharHandFv(*(void**)(base + 0x1A8));
    updateControllerNo__13muSelCharHandFv(*(void**)(base + 0x1A8));
}
}

// TODO: clean up, give variables real names
namespace jj_13CAC {

extern "C" {

extern unsigned char lbl_10_rodata_568[];
int isTeamBattle__19muSelCharPlayerAreaFv(void* self);
int getCharColorNo__6muMenuFiii(int, int);
int exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(int);
int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int);
int getNumCharColor__6muMenuFiii(int);
int getFighterColorFileNo__6muMenuFii(int, int);
void fn_800CA498(void*, int, int, int);

struct SelArea {
    int f0;
    char pad4[0x1ac];
    int f1b0;
    char pad1b4[4];
    int f1b8;
    int f1bc;
    int f1c0;
    char pad1c4[0x24];
    int f1e8;
    int f1ec;
    int f1f0;
    char pad1f4[0x21c];
    int f410;
    int f414;
    int f418;
    char pad41c[0x28];
    unsigned char f444;
    unsigned char f445;
};

static inline int getMode(int state) {
    int result;
    if (state >= 0 && state < 4)
        result = 1;
    else
        result = 0;
    if (result != 0) {
        result = 0;
    } else {
        if (state >= 4 && state < 0xc)
            result = 1;
        else
            result = 0;
        if (result != 0) {
            result = 1;
        } else {
            int r0_4;
            if (state >= 0xc && state < 0x10)
                r0_4 = 1;
            else
                r0_4 = 0;
            result = 3;
            if (r0_4 != 0)
                result = 2;
        }
    }
    return result;
}

void sendSystemCharKind__19muSelCharPlayerAreaFv(SelArea* self) {
    const unsigned char* const base = lbl_10_rodata_568;
    const unsigned char* tbl;
    int kind = self->f1b8;
    switch (kind) {
    case 14:
        tbl = base;
        tbl = (const unsigned char*)((unsigned int)tbl + 0x18);
        kind = tbl[self->f1e8];
        break;
    case 3:
        tbl = base;
        tbl = (const unsigned char*)((unsigned int)tbl + 0x1c);
        kind = tbl[self->f1ec];
        break;
    case 27:
        tbl = base;
        tbl = (const unsigned char*)((unsigned int)tbl + 0x20);
        kind = tbl[self->f1f0];
        break;
    }
    if (kind == 0x28)
        return;
    int color = self->f1bc;
    if (kind == 0x29) {
        kind = self->f410;
        color = self->f414;
    }
    if (isTeamBattle__19muSelCharPlayerAreaFv(self)) {
        tbl = base;
        tbl = (const unsigned char*)((unsigned int)tbl + 0x48);
        color = getCharColorNo__6muMenuFiii(kind, tbl[self->f1c0]);
    }
    if (kind == 0x1b) {
        tbl = base;
        tbl = (const unsigned char*)((unsigned int)tbl + 0x20);
        kind = tbl[self->f418];
    }
    if (self->f0 != 0)
        return;
    int gm = exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(kind);
    int state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    int flag;
    if (getMode(state) == 0 || getMode(state) == 1)
        flag = 0;
    else
        flag = 1;
    if (flag && gm != 0x3e) {
        fn_800CA498(g_muWifiInterfaceTask, self->f1b0, gm, color);
    }
    if (gm == 0x3e)
        return;
    int fileNo = 0;
    int m = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(gm);
    int num = (m == 0x28) ? 1 : getNumCharColor__6muMenuFiii(m);
    if (color < num) {
        int m2 = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(gm);
        fileNo = (m2 == 0x28) ? 0 : getFighterColorFileNo__6muMenuFii(m2, color);
    }
    self->f444 = gm;
    self->f445 = fileNo;
}
}
}

extern "C" void fn_1_379C(int, int, int);
extern "C" int exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(int);
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(int);
extern "C" int getNumCharColor__6muMenuFiii(int);
extern "C" int getFighterColorFileNo__6muMenuFii(int, int);
extern "C" void fn_800CA498(void*, int, int, int);

// Sends the kind and the color of the character of the area to the system (and, online, to the other players),
// without the special forms that sendSystemCharKind resolves first.
// HYPOTHESIS: the parameter names; the last one asks for the scene of the system to be told as well.
void muSelCharPlayerArea::sendSystemCharKindDirect(int charKind, int color, int toScene) {
    u8 kind;
    u8 colorNo;
    int fileNo;
    int gm;
    if (_0 != 0) {
        return;
    }
    gm = exchangeMuSelchkind2GmCharacterKind__6muMenuFiii(charKind);
    int type = g_GameGlobal->m_selCharData->m_selCharType;
    if (muSelCharTask::isSelCharTypeOnline(type) && gm != 0x3e) {
        fn_800CA498(g_muWifiInterfaceTask, m_areaIdx, gm, color);
    }
    if (gm == 0x3e) {
        return;
    }
    fileNo = 0;
    int m = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(gm);
    int num = (m == 0x28) ? 1 : getNumCharColor__6muMenuFiii(m);
    if (color < num) {
        int m2 = exchangeGmCharacterKind2MuSelchkind__6muMenuFiii(gm);
        fileNo = (m2 == 0x28) ? 0 : getFighterColorFileNo__6muMenuFii(m2, color);
    }
    unk444 = gm;
    unk445 = fileNo;
    if (toScene) {
        colorNo = fileNo;
        kind = gm;
        fn_1_379C(m_areaIdx, kind, colorNo);
        unk446 = kind;
        unk447 = colorNo;
    }
}

// TODO: clean up, give variables real names
namespace jj_141A0 {

extern "C" {
void createObjResFile__19muSelCharPlayerAreaFPCviPQ34nw4r3g3d7ResFilei(void* a, const void* b, int c, void* d, void* e);
void* getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(int);
extern const char lbl_10_rodata_5C0[];
extern const char lbl_10_rodata_630[];
extern char lbl_10_data_7C8[];
}

struct SelSub {
    char pad[0x5cc];
    int m_5cc;
    unsigned char m_5d0;
};

struct SelSelf {
    char pad0[0xb0];
    char* m_b0;
    char pad1[0xec - 0xb4];
    char* m_ec;
    char pad2[0x1f4 - 0xf0];
    SelSub* m_1f4;
    char pad3[0x404 - 0x1f8];
    void* m_404;
    void* m_408;
};

extern "C" void fn_10_141A0(SelSelf* self, void* a, void* b, void* c) {
    char* base = lbl_10_data_7C8;
    createObjResFile__19muSelCharPlayerAreaFPCviPQ34nw4r3g3d7ResFilei(self, lbl_10_rodata_5C0, 0xe, a, b);
    createObjResFile__19muSelCharPlayerAreaFPCviPQ34nw4r3g3d7ResFilei(self, lbl_10_rodata_630, 3, a, c);

    int state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
    int result;
    if (state >= 0 && state < 4) result = 1; else result = 0;
    if (result != 0) {
        result = 0;
    } else {
        if (state >= 4 && state < 0xc) result = 1; else result = 0;
        if (result != 0) {
            result = 1;
        } else {
            int r0_4;
            if (state >= 0xc && state < 0x10) r0_4 = 1; else r0_4 = 0;
            result = 3;
            if (r0_4 != 0) result = 2;
        }
    }
    int r2;
    if (result == 1) {
        r2 = 0;
    } else {
        SelSub* s = self->m_1f4;
        if (s->m_5d0 != 0) {
            r2 = 2;
        } else {
            r2 = s->m_5cc == 2;
        }
    }
    char* p = base + 0x1ac;
    if (r2 == 2) p = base + 0x198;
    *(char**)(base + 0x190) = p;
    createObjResFile__19muSelCharPlayerAreaFPCviPQ34nw4r3g3d7ResFilei(self, base + 0x190, 1, a, b);

    void* heap = getMEMAllocator__13gfHeapManagerFQ25Heaps8HeapType(0x2a);
    self->m_404 = nw4r::g3d::ScnMdlExpand::Construct((MEMAllocator*)heap, 0, 0xf, *(nw4r::g3d::ScnMdl**)(self->m_b0 + 0x10));
    self->m_408 = nw4r::g3d::ScnMdlExpand::Construct((MEMAllocator*)heap, 0, 0xa, *(nw4r::g3d::ScnMdl**)(self->m_ec + 0x10));
}
}

// TODO: clean up, give variables real names
namespace jj_18908 {
extern "C" {
struct ColorRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

struct FontTextBuf {
    ColorRGBA color;
    char text[28];
};

extern const unsigned char sTeamColorAnim[4];
extern const ColorRGBA lbl_10_rodata_750[6];
extern void* g_GameGlobal;

void setFontColor__5MuMsgFUlUcUcUcUc(void* msg, unsigned long index, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
void printIndex__5MuMsgFUlUlPv(void* msg, unsigned long index, unsigned long value, void* extra);
void printf__5MuMsgFUlPCce(void* msg, unsigned long index, const char* fmt, ...);
int getName__10GameGlobalFiPc(void* global, int index, char* out);
void getDefName__19muSelCharPlayerAreaFPc(void* self, char* buf);

void dispName__19muSelCharPlayerAreaFiibi(void* self, int index, int mode, int flag, int tableIdx) {
    int colorIdx;
    FontTextBuf tb;
    int printMode = -1;
    int found = 0;

    switch (mode) {
    case 0:
        colorIdx = 5;
        break;
    case 2:
        colorIdx = 4;
        break;
    case 1:
        if (flag) {
            colorIdx = sTeamColorAnim[tableIdx];
        } else {
            colorIdx = *(int*)((char*)self + 0x1B0);
        }
        break;
    }

    void* msg = *(void**)((char*)self + 0x40C);
    const ColorRGBA* col = &lbl_10_rodata_750[colorIdx];
    tb.color = *col;
    setFontColor__5MuMsgFUlUcUcUcUc(msg, 0, col->r, col->g, col->b, 0xff);

    switch (mode) {
    case 1:
        if (index >= 0) {
            if (getName__10GameGlobalFiPc(g_GameGlobal, index, tb.text)) {
                found = 1;
            }
        }
        if (!found) {
            getDefName__19muSelCharPlayerAreaFPc(self, tb.text);
        }
        break;
    case 2:
        printMode = 2;
        break;
    case 0:
        printMode = 3;
        break;
    }

    if (printMode >= 0) {
        printIndex__5MuMsgFUlUlPv(*(void**)((char*)self + 0x40C), 0, printMode, 0);
    } else {
        printf__5MuMsgFUlPCce(*(void**)((char*)self + 0x40C), 0, tb.text);
    }
}
}
}

// TODO: clean up, give variables real names
namespace jj_18AC0 {
extern "C" {
struct TargetData { char pad[0x5c8]; unsigned char f5c8; };
struct SelCharSelf { char pad[0x1b0]; int f1b0; int f1b4; char p1b8[8]; int f1c0; char p1c4[4]; int f1c8; char p1cc[12]; int f1d8; char p1dc[0x18]; TargetData* f1f4; char p1f8[4]; char list[0x160]; };
void dispName__19muSelCharPlayerAreaFiibi(void*, int, int, int, int);
void getNameUTF16__10GameGlobalFiPw(void*, int, short*);
void setLocalPlayersOnamae__19muWifiInterfaceTaskFiPCwUc(void*, int, short*, int);
void dispNumStar__19muSelCharPlayerAreaFii(void*, int, int);
int main__14MuSelctChrListFP11gfPadStatusPi(void*, gfPadStatus*, int*);
void close__14MuSelctChrListFv(void*);
extern void* g_muWifiInterfaceTask;
}
static inline void copyPad(gfPadStatus& d, const gfPadStatus& s) {
 d.m_buttonsCurrentFrame = s.m_buttonsCurrentFrame;
 d.m_buttonsCurrentFrame2 = s.m_buttonsCurrentFrame2;
 d.m_buttonsHeld = s.m_buttonsHeld;
 d.m_buttonsPressedThisFrame = s.m_buttonsPressedThisFrame;
 d.m_buttonsReleasedThisFrame = s.m_buttonsReleasedThisFrame;
 d.m_buttonsPressedThisFrame2 = s.m_buttonsPressedThisFrame2;
 d._0x18 = s._0x18; d._0x1c = s._0x1c; d._0x20 = s._0x20;
 d._0x24 = s._0x24; d._0x28 = s._0x28; d._0x2c = s._0x2c;
 d.m_stickX = s.m_stickX; d.m_stickY = s.m_stickY;
 d.m_subStickX = s.m_subStickX; d.m_subStickY = s.m_subStickY;
 d.m_lTriggerAnalog = s.m_lTriggerAnalog; d.m_rTriggerAnalog = s.m_rTriggerAnalog;
 d._0x36 = s._0x36; d._0x37 = s._0x37; d.m_error = s.m_error;
 d.m_controllerType = s.m_controllerType;
}
extern "C" int fn_10_18AC0(void* arg0, const gfPadStatus* arg1, const gfPadStatus* arg2) {
 SelCharSelf* self = (SelCharSelf*)arg0;
 gfPadStatus status;
 copyPad(status, *arg1);
 status.m_buttonsCurrentFrame2 = arg2->m_buttonsHeld;
 status.m_buttonsPressedThisFrame = arg2->m_buttonsPressedThisFrame;
 status.m_buttonsPressedThisFrame2 = arg2->m_buttonsReleasedThisFrame;
 int name;
 int result;
 int index;
 switch (main__14MuSelctChrListFP11gfPadStatusPi(&self->list, &status, &name)) {
 case 2:
 {
  if (name != self->f1c8) {
   index = name;
   dispName__19muSelCharPlayerAreaFiibi(self, index, self->f1b4, self->f1f4[0].f5c8, self->f1c0);
   self->f1c8 = index;
   void* task = g_muWifiInterfaceTask;
   if (task != 0) {
    short text[6];
    int r;
    int kind = 0;
    if (index < 0) goto clear;
    {
     int state = ((unsigned char*)g_GameGlobal->m_selCharData)[4];
     if (state >= 0 && state < 4) kind = 1; else kind = 0;
     if (kind != 0) kind = 0;
     else {
      if (state >= 4 && state < 0xc) kind = 1; else kind = 0;
      if (kind != 0) kind = 1;
      else {
       if (state >= 0xc && state < 0x10) r = 1; else r = 0;
       kind = 3;
       if (r != 0) kind = 2;
      }
     }
    }
    if (kind == 2) getNameUTF16__10GameGlobalFiPw(g_GameGlobal, index, text);
    else goto clear;
    goto done;
clear:
    text[0] = 0;
done:
    int slot = self->f1b0;
    setLocalPlayersOnamae__19muWifiInterfaceTaskFiPCwUc(task, slot, text, index >= 0 ? index & 0xff : 0x78);
   }
   self->f1d8 = 0;
   dispNumStar__19muSelCharPlayerAreaFii(arg0, 0, self->f1b4);
  }
  result = 1;
  break;
 }
 case 3: result = 1; break;
 case 4: result = 2; break;
 case 5:
  name = -1;
  if (self->f1c8 != -1) {
   dispName__19muSelCharPlayerAreaFiibi(arg0, -1, self->f1b4, self->f1f4->f5c8, self->f1c0);
   self->f1c8 = -1;
   void* task = g_muWifiInterfaceTask;
   if (task != 0) {
    short text[6];
    text[0] = 0;
    setLocalPlayersOnamae__19muWifiInterfaceTaskFiPCwUc(task, self->f1b0, text, 0x78);
   }
   self->f1d8 = 0;
   dispNumStar__19muSelCharPlayerAreaFii(arg0, 0, self->f1b4);
  }
  result = 1; break;
 case 1: result = 0; break;
 }
 if (result != 0) close__14MuSelctChrListFv(&self->list);
 return result;
}
}

// TODO: clean up, give variables real names
namespace jj_19374 {
extern "C" {
extern int g_muWifiInterfaceTask;
extern const float lbl_10_rodata_6A8;
extern const unsigned char lbl_10_rodata_768[];
extern char lbl_10_data_BA8[];

void setWifiDispState__14IfWifiprPlayerFi(int, int);
int fn_800C9F14(int, int);
unsigned char getWifiAID__19muSelCharPlayerAreaFPUc(void*, void*);
void dispWifiMenuSeq__19muSelCharPlayerAreaFiUci(void*, int, unsigned char, int);
int changeAnimN__8MuObjectFiUlbb(void*, int, int, int, int);
void setFrameVisible__8MuObjectFf(void*, float);
void printf__5MuMsgFUlPCce(void*, unsigned long, const char*, ...);

class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int, int);
    virtual void v12();
    virtual void v13(int);
};

extern "C" void dispWifiDispState__19muSelCharPlayerAreaFi(char* self, int arg1) {
    char* p;
    const unsigned char* rec = lbl_10_rodata_768 + arg1 * 3;
    unsigned int flag = (rec[0] == 0);
    if (flag != (unsigned char)self[0x424]) {
        if (flag != 0) {
            setWifiDispState__14IfWifiprPlayerFi(*(int*)(self + 0x41c), 0);
        } else {
            *(int*)(self + 0x420) = fn_800C9F14(g_muWifiInterfaceTask, *(int*)(self + 0x1b0));
            unsigned char t = getWifiAID__19muSelCharPlayerAreaFPUc(self, self + 0x435);
            self[0x434] = t;
            dispWifiMenuSeq__19muSelCharPlayerAreaFiUci(self, *(int*)(self + 0x420), t, 1);
        }
        self[0x424] = flag;
        if (flag != 0) {
            setFrameVisible__8MuObjectFf(*(void**)(self + 0x144), lbl_10_rodata_6A8);
            printf__5MuMsgFUlPCce(*(void**)(self + 0x40c), 0x1d, lbl_10_data_BA8);
            printf__5MuMsgFUlPCce(*(void**)(self + 0x40c), 0x1e, lbl_10_data_BA8);
        }
    }
    int frame = rec[1];
    setFrameVisible__8MuObjectFf(*(void**)(self + 0x148), (float)frame);
    VObj* obj = *(VObj**)(self + 0xac);
    p = *(char**)(self + 0x14c);
    unsigned char flag2 = rec[2];
    obj->v13(*(int*)(p + 0x10));
    if (flag2 != 0) {
        changeAnimN__8MuObjectFiUlbb(p, flag2 != 1, 0x12, 1, 0);
        VObj* o2 = *(VObj**)(self + 0xac);
        o2->v11(*(int*)((char*)o2 + 0xe4), *(int*)(p + 0x10));
    }
    *(int*)(self + 0x430) = arg1;
}
}
}


int muSelCharPlayerArea::cpLevelListMain(const gfPadStatus* pad, const gfPadStatus* repeatPad) {
    int closed = 0;
    gfPadStatus status;
    jj_18AC0::copyPad(status, *pad);
    status.m_buttonsCurrentFrame2 = repeatPad->m_buttonsHeld;
    status.m_buttonsPressedThisFrame = repeatPad->m_buttonsPressedThisFrame;
    status.m_buttonsPressedThisFrame2 = repeatPad->m_buttonsReleasedThisFrame;
    int level;
    switch (m_chrList.main(&status, &level)) {
    case 0:
    case 1:
        break;
    case 2: {
        int selectedLevel = level;
        dispCpLevel(selectedLevel);
        m_cpLevel = selectedLevel;
        closed = 1;
        break;
    }
    }
    if (closed) {
        closeCpLevelList();
    }
    return closed;
}

int muSelCharPlayerArea::handiListMain(const gfPadStatus* pad, const gfPadStatus* repeatPad) {
    int closed = 0;
    gfPadStatus status;
    jj_18AC0::copyPad(status, *pad);
    status.m_buttonsCurrentFrame2 = repeatPad->m_buttonsHeld;
    status.m_buttonsPressedThisFrame = repeatPad->m_buttonsPressedThisFrame;
    status.m_buttonsPressedThisFrame2 = repeatPad->m_buttonsReleasedThisFrame;
    int handi;
    switch (m_chrList.main(&status, &handi)) {
    case 0:
    case 1:
        break;
    case 2: {
        int type = g_GameGlobal->m_selCharData->m_selCharType;
        int group;
        if (isSelCharTypeIn(type, 0, 4)) { group = 0; goto groupSelected; }
        if (isSelCharTypeIn(type, 4, 12)) { group = 1; goto groupSelected; }
        {
            bool inGroup = isSelCharTypeIn(type, 12, 16);
            group = 3;
            if (!inGroup) goto groupSelected;
            group = 2;
        }
        groupSelected:
        int mode;
        if (group == 1) mode = 0;
        else if (m_selCharTask->m_unk5D0) mode = 2;
        else mode = m_selCharTask->m_handiMode == 2;
        if (mode == 1) {
            int selectedHandi = handi;
            dispHandi(selectedHandi);
            m_handi = selectedHandi;
        } else {
            int selectedHandi = handi;
            m_handi = selectedHandi;
            dispHandi(selectedHandi);
        }
        closed = 1;
        break;
    }
    }
    if (closed) {
        closeHandiList();
    }
    return closed;
}
