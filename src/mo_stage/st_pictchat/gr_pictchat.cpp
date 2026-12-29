// The Ground chain's type information stops at Ground and refers to gfTask, which st_pictchat.cpp already emitted.
#pragma RTTI off
#include <gf/gf_task.h>
#pragma RTTI on

#include <memory.h>
#include <stdio.h>
#include <mt/mt_prng.h>
#include <mu/menu.h>
#include <types.h>

#include <st_pictchat/gr_pictchat.h>

// GameGlobal (main, unnamed): the two checks that say which language the font of the names is for
extern "C" int fn_8004D9FC(GameGlobal*);

// MATCH-ONLY: the original emits the weak Ground::setMdlIndex before the constructor, as if a function using it came
// first and was dropped; this unused static helper reproduces that position (same as gr_norfair.cpp, gr_earth.cpp).
static void unusedSetMdlIndex(grPictchat* ground) {
    ground->setMdlIndex(0);
}

grPictchat::grPictchat(const char* taskName) : grYakumono(taskName) {
    m_state = 0;
    m_timer = 0.0f;
    setupMelee();
}

grPictchat::~grPictchat() {
}

grPictchatBg* grPictchatBg::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grPictchatBg* ground = new (Heaps::StageInstance) grPictchatBg(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grPictchatBg::~grPictchatBg() {
    if (m_message != NULL) {
        delete m_message;
        m_message = NULL;
    }
}

void grPictchatBg::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateJoint(deltaFrame);
        updateMessage(deltaFrame);
    }
}

// The floor of the model (a joint of the collision that belongs to this ground) is turned on and off: the flag 0x2000 is
// set on it while the last picture (0x13) is drawn.
void grPictchatBg::updateJoint(float deltaFrame) {
    if (m_joint != NULL) {
        int flag = 0;
        if (*m_pictIDWork == 0x13) {
            // MATCH-ONLY: the post-increment keeps the zero in its own register (li r0,0; ori r5,r0).
            int none = 0;
            flag = none++ | 0x2000;
        }
        m_joint->m_0x52 = flag;
    } else {
        u16 count;
        grCollision* collision = m_collision;
        if (collision != NULL) {
            count = collision->m_jointLen;
            u32 index = 0;
            grCollisionJoint* joint = reinterpret_cast<grCollisionJoint*>(this);
            while (index != count) {
                joint = collision->getJoint(index);
                if (joint != NULL && reinterpret_cast<Ground*>(joint->m_ground) == this) {
                    break;
                }
                index++;
            }
            if (index != count) {
                m_joint = joint;
            }
        }
    }
}

// The name of a fighter who is playing is shown on the board: the first time a player is picked at random from those that are
// not out of the game (the state 3), and the name is written with the name of the fighter in the font of the stage.
static inline u32 pictClamp(u32 v, u32 lo, u32 hi) {
    v = (v > lo) ? v : lo;
    return (v < hi) ? v : hi;
}

static inline int pictRandi(u32 n) {
    return static_cast<int>(static_cast<float>(n) * randf());
}

void grPictchatBg::updateMessage(float deltaFrame) {
    switch (m_state) {
    case 0:
        m_message = new (Heaps::StageInstance) Message(10, Heaps::StageInstance);
        if (m_message == NULL) {
            return;
        }
        m_message->allocMsgBuf(0x400, 1, Heaps::StageInstance);
        m_message->attachMsgBuf(0, m_sceneModels[0], "pictchat_font", 1, 3, 0.0625f);
        m_state = 1;
    case 1: {
    m_message->changeMsgBuf(0);
    m_message->clearMsgBuf();
    m_message->setWindow(-1700.0f, 0.0f, 1700.0f, 570.0f);
    m_message->setFace(4);
    m_message->setFixedWidth(-1.0f);
    m_message->setColor(-1);
    gmGlobalModeMelee* melee = g_GameGlobal->m_modeMelee;
    if (melee == NULL) {
        return;
    }
    u8 player = m_charIndex;
    if (player == 0xFF) {
        u8 players[8];
        u8 count = 0;
        u8 i = 0;
        for (int left = 7; left != 0; left--) {
            players[i] = 0xFF;
            if (melee->m_playersInitData[i].m_state != 3) {
                u8 slot = count;
                count++;
                players[slot] = i;
            }
            i++;
        }
        if (count == 0) {
            return;
        }
        int picked = pictRandi(count);
        m_charIndex = picked;
        u8 last = pictClamp(static_cast<u8>(picked), 0, static_cast<u8>(count - 1));
        u32 next = players[last];
        player = next;
        m_charIndex = next;
        if (melee->m_playersInitData[next].m_state == 3) {
            return;
        }
    }
    int kind = muMenu::exchangeGmCharacterKind2MuStockchkind(melee->m_playersInitData[player].m_characterKind);
    switch (kind) {
    case 0x17:
        kind = 3;
        break;
    }
    float cursorY;
    float cursorX = 0.0f;
    float scale = 20.0f;
    if (g_GameGlobal->isLanguageJp() == 1) {
        cursorX = 800.0f;
    } else if (fn_8004D9FC(g_GameGlobal) == 1u) {
        cursorX = 1200.0f;
    }
    cursorY = 200.0f;
    m_message->setScale(scale, scale);
    m_message->setCursorX(cursorX);
    m_message->setCursorY(cursorY);
    switch (g_GameGlobal->getLanguage()) {
    case 0: {
        char text[0x80];
        char suffix[8];
        char* str;
        u32 len;
        memset(text, 0, sizeof(text));
        memset(suffix, 0, sizeof(suffix));
        Message::getPrintIndexData(m_msgData, 0xD, &str, &len);
        if (static_cast<int>(len) > 7) {
            len = 7;
        }
        memcpy(suffix, str, len);
        sprintf(text, "%s%s", muMenu::exchangeMuStockchkind2MuCharName(kind), suffix);
        m_message->printf(text);
        break;
    }
    default:
        m_message->printf(muMenu::exchangeMuStockchkind2MuCharName(kind));
    }
        break;
    }
        break;
    }

}
