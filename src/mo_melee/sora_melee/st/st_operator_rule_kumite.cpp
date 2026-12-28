#define MU_SELCHAR_UNIT_DECLS // opt-in: the record views of the character select screen (the multi-man brawl records)
#include <gm/gm_common.h>
#include <gm/gm_global.h>
#include <if/if_center.h>
#include <if/if_mngr.h>
#include <mt/mt_prng.h>
#include <mu/menu.h>
#include <snd/snd_system.h>
#include <st/loader/st_loader_player.h>
#include <st/operator/st_operator_rule_kumite.h>
#include <types.h>

// TODO: clean up - placeholder name. gmAddSeal (main).
extern "C" void fn_80052AC0(int id, int num);

// muMenu::exchangeGmCharacterKind2MuSelchkind(int) and getNumCharColor(int, int, int), whose callers give one of the three integers.
extern "C" int exchangeGmCharacterKind2MuSelchkind__6muMenuFi(int kind);
extern "C" int getNumCharColor__6muMenuFiii(int kind);

typedef stOperatorRuleKumite::Member Member;

static Member s10ManMembers1[] = {
    { Member::Next_Put, 2, Character_Zako_Child, 0, 11, 0.7f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 5, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 15, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 25, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 35, 11, 0.75f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 45, 12, 0.75f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 55, 11, 0.75f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 65, 12, 0.75f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 75, 11, 0.75f, 3.5f },
    { Member::Next_Put, 3, Member::Chara_Player1, 45, 0, 0.8f, 3.0f },
    { Member::Next_End },
};

static Member s100ManMembers1[] = {
    { Member::Next_Put, 2, Character_Zako_Girl, 0, 11, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 0, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 5, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 15, 12, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Girl, 5, 11, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 0, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 5, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 15, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 5, 11, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 0, 12, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 5, 12, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 5, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 5, 11, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 5, 12, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Child, 15, 12, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 15, 12, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Girl, 5, 11, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 25, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 15, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 5, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 35, 11, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 5, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 15, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 25, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Member::Chara_List, 20, 0, 0.5f, 3.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Child, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 30, 11, 0.6f, 3.5f },
    { Member::Next_Put, 1, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Child, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 0, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 0, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 0, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 50, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Member::Chara_List, 30, 0, 0.6f, 3.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Child, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 10, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 10, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 0, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 30, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 70, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 80, 11, 0.7f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Child, 30, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Member::Chara_List, 40, 0, 0.7f, 3.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 30, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 0, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 50, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 60, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 60, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 50, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 60, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 60, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 70, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 80, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 90, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 90, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 90, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 90, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 90, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Member::Chara_Player1, 50, 0, 0.8f, 3.0f },
    { Member::Next_End },
};

static Member s3MinuteMembers1[] = {
    { Member::Next_Put, 2, Character_Zako_Child, 0, 11, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 0, 12, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Girl, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 40, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 50, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 0, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 0, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 50, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Member::Chara_List, 30, 0, 0.7f, 3.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 0, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 60, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 10, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 30, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 50, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 30, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 80, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Member::Chara_List, 40, 0, 0.7f, 3.0f },
    { 25 },
    { Member::Next_End },
};

static Member s15MinuteMembers1[] = {
    { Member::Next_Put, 3, Character_Zako_Girl, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 0, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 50, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 0, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 20, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Member::Chara_List, 20, 0, 0.6f, 3.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Child, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 30, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Child, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Ball, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 70, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Member::Chara_List, 30, 0, 0.6f, 3.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 0, 12, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Child, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 30, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 40, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 50, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 0, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 80, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 30, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Member::Chara_List, 35, 0, 0.6f, 3.0f },
    { 50 },
    { Member::Next_End },
};

static Member sEndlessMembers1[] = {
    { Member::Next_Put, 2, Character_Zako_Ball, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 50, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 50, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Member::Chara_List, 40, 0, 0.7f, 3.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 60, 11, 0.7f, 4.0f },
    { Member::Next_Put, 3, Member::Chara_List, 45, 0, 0.7f, 3.0f },
    { 25 },
    { Member::Next_End },
};

static Member sCruelMembers1[] = {
    { Member::Next_Put, 3, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Member::Chara_List, 100, 0, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Member::Chara_List, 100, 0, 3.0f, 1.0f },
    { 25 },
    { Member::Next_End },
};

static Member s10ManMembers2[] = {
    { Member::Next_Put, 2, Character_Zako_Child, 0, 11, 0.7f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 40, 11, 0.75f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 50, 12, 0.75f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 60, 11, 0.75f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 70, 12, 0.75f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Child, 80, 11, 0.75f, 3.5f },
    { Member::Next_Put, 1, Member::Chara_Player1, 45, 0, 0.8f, 2.0f },
    { Member::Next_End },
};

static Member s100ManMembers2[] = {
    { Member::Next_Put, 2, Character_Zako_Girl, 0, 11, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 0, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Girl, 10, 11, 0.5f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 0, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 11, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 0, 12, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 12, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 11, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 12, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 20, 12, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 20, 12, 0.5f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 10, 11, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 20, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 40, 11, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 20, 12, 0.5f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 30, 12, 0.5f, 3.5f },
    { Member::Next_Put, 1, Member::Chara_List, 40, 0, 0.5f, 2.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 30, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 0, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 0, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 0, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 50, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 1, Member::Chara_List, 50, 0, 0.5f, 2.0f },
    { Member::Next_Put, 1, Character_Zako_Girl, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 40, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 50, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 30, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 30, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 40, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 70, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 80, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 30, 11, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 1, Member::Chara_List, 60, 0, 0.6f, 2.0f },
    { Member::Next_Put, 1, Character_Zako_Girl, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 50, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 60, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 60, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 50, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 60, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 60, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 70, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 80, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 90, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 90, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 90, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 90, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 90, 12, 0.7f, 3.5f },
    { Member::Next_Put, 1, Member::Chara_AnyPlayer, 70, 0, 0.8f, 2.0f },
    { Member::Next_End },
};

static Member s3MinuteMembers2[] = {
    { Member::Next_Put, 2, Character_Zako_Child, 0, 11, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Ball, 0, 12, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Girl, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 2, Character_Zako_Boy, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 40, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 50, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 0, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 0, 11, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 10, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 20, 11, 0.6f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 30, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 40, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 50, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 11, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 20, 12, 0.6f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 70, 11, 0.7f, 3.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 0, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 60, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Girl, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Boy, 50, 11, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Child, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 5, Character_Zako_Ball, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 40, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Child, 70, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Boy, 30, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 40, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Ball, 80, 11, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Girl, 10, 12, 0.7f, 3.5f },
    { Member::Next_Put, 4, Character_Zako_Boy, 20, 11, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Child, 30, 12, 0.7f, 3.5f },
    { Member::Next_Put, 3, Character_Zako_Ball, 70, 11, 0.7f, 3.0f },
    { 25 },
    { Member::Next_End },
};

static Member s15MinuteMembers2[] = {
    { Member::Next_Put, 3, Character_Zako_Girl, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 0, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 50, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 0, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 20, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 20, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 70, 11, 0.6f, 3.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Ball, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 30, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Ball, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Child, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 5, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 70, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 5, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 70, 11, 0.6f, 3.0f },
    { Member::Next_Put, 2, Character_Zako_Child, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Ball, 0, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 0, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 0, 12, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 20, 12, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 30, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 20, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 20, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 50, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 20, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 80, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 10, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 30, 12, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 70, 11, 0.6f, 3.0f },
    { 50 },
    { Member::Next_End },
};

static Member sEndlessMembers2[] = {
    { Member::Next_Put, 2, Character_Zako_Ball, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Child, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 10, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 20, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 50, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 50, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 30, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 40, 11, 0.6f, 4.0f },
    { Member::Next_Put, 1, Member::Chara_List, 30, 0, 0.7f, 3.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Boy, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Girl, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 50, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 30, 11, 0.7f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Boy, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 2, Character_Zako_Girl, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 40, 11, 0.7f, 4.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 60, 11, 0.7f, 4.0f },
    { Member::Next_Put, 1, Member::Chara_List, 45, 0, 0.7f, 3.0f },
    { 25 },
    { Member::Next_End },
};

static Member sCruelMembers2[] = {
    { Member::Next_Put, 3, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 1, Member::Chara_List, 100, 0, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 4, Character_Zako_Ball, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 4, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Boy, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 5, Character_Zako_Girl, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Ball, 100, 12, 3.0f, 1.0f },
    { Member::Next_Put, 3, Character_Zako_Child, 100, 11, 3.0f, 1.0f },
    { Member::Next_Put, 1, Member::Chara_List, 100, 0, 3.0f, 1.0f },
    { 25 },
    { Member::Next_End },
};

// By the kind of the multi-man brawl, for one and for two players.
static const Member* sMembers[][2] = {
    { s10ManMembers1, s10ManMembers2 },
    { s100ManMembers1, s100ManMembers2 },
    { s3MinuteMembers1, s3MinuteMembers2 },
    { s15MinuteMembers1, s15MinuteMembers2 },
    { sEndlessMembers1, sEndlessMembers2 },
    { sCruelMembers1, sCruelMembers2 },
};

// The number of colors of a fighter.
static inline int getColorNum(int characterKind) {
    int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(characterKind);
    return selchKind == 0x28 ? 1 : getNumCharColor__6muMenuFiii(selchKind);
}

static inline int getNextColor(int color, int colorNum) {
    int next = color + 1;
    return next >= colorNum ? 0 : next;
}

// The color file of a color of a fighter.
static inline int getColorFileNo(int characterKind, int colorNo) {
    int selchKind = exchangeGmCharacterKind2MuSelchkind__6muMenuFi(characterKind);
    return selchKind == 0x28 ? 0 : muMenu::getFighterColorFileNo(selchKind, colorNo);
}

// Shows that the brawl is cleared. HYPOTHESIS: the frames the display stays.
static inline void dispClear() {
    if (g_IfMngr) {
        IfCenter* center = static_cast<IfCenter*>(g_IfMngr->m_ifCenter);
        if (center->m_timeDisp) {
            center->unk178 = 120;
        }
    }
}

stOperatorRuleKumite::stOperatorRuleKumite(u8 arg) : stOperatorRuleMelee(arg) { }

stOperatorRuleKumite::~stOperatorRuleKumite() { }

void stOperatorRuleKumite::notifyEventSetupCorps() {
    if (m_condition->m_meleeInitData.m_corpsKind >= 5 &&
        m_condition->m_meleeInitData.m_corpsKind <= 10) {
        initCorpsRule(g_GameGlobal->m_corps);
    }
}

// Gives the opponents that look like the players colors of their own, makes the list of the random opponents and
// picks the list and the end of the kind of brawl.
void stOperatorRuleKumite::notifyEventStartStage() {
    stOperatorRuleMelee::notifyEventStartStage();
    m_playerCharas[0] = m_condition->m_playersInitData[0].m_characterKind;
    m_playerColors[0] = static_cast<u8>(m_condition->m_playersInitData[0].m_colorNo);
    if (unk1B8 == 1) {
        m_playerCharas[1] = Character_SelectNone;
    } else {
        m_playerCharas[1] = m_condition->m_playersInitData[1].m_characterKind;
        m_playerColors[1] = static_cast<u8>(m_condition->m_playersInitData[1].m_colorNo);
    }

    if (m_playerCharas[0] == m_playerCharas[1]) {
        int color0 = m_playerColors[0];
        int colorNum = getColorNum(m_playerCharas[0]);
        do {
            color0 = getNextColor(color0, colorNum);
        } while (m_playerColors[0] == color0 || m_playerColors[1] == color0);
        int color1 = m_playerColors[1];
        do {
            color1 = getNextColor(color1, colorNum);
        } while (m_playerColors[0] == color1 || m_playerColors[1] == color1 || color0 == color1);
        m_playerColors[0] = color0;
        m_playerColors[1] = color1;
    } else {
        int colorNum = getColorNum(m_playerCharas[0]);
        m_playerColors[0] = getNextColor(m_playerColors[0], colorNum);
        if (m_playerCharas[1] != Character_SelectNone) {
            int colorNum = getColorNum(m_playerCharas[1]);
            m_playerColors[1] = getNextColor(m_playerColors[1], colorNum);
        }
    }

    // The second forms of a fighter do not come as random opponents.
    m_charaNum = 0;
    m_charaIndex = 0;
    for (int i = 0; i < 44; i++) {
        if (i != m_playerCharas[0] && i != m_playerCharas[1]) {
            u64 chara = 1 << i;
            if (!(chara & (1 << Character_ZeroSuitSamus | 1 << Character_Sheik | 1 << Character_IceClimbers_Popo |
                           1 << Character_IceClimbers_Nana | 1 << Character_PokeLizardon_Solo |
                           1 << Character_PokeZenigame_Trainer))) {
                if (gmCheckCharaAccept(m_condition->m_meleeInitData.m_charaMask, i)) {
                    m_charaList[m_charaNum] = i;
                    m_charaNum++;
                }
            }
        }
    }
    createRandomMyCharaList(0xFF);

    switch (m_condition->m_meleeInitData.m_corpsKind) {
    case 5:
        m_members = unk1B8 == 1 ? sMembers[0][0] : sMembers[0][1];
        unkD3 = true;
        unk100 = Decision_Failure;
        unk1B4 = Decision_Complete;
        break;
    case 6:
        m_members = unk1B8 == 1 ? sMembers[1][0] : sMembers[1][1];
        unkD3 = true;
        unk100 = Decision_Failure;
        unk1B4 = Decision_Complete;
        break;
    case 7:
        m_members = unk1B8 == 1 ? sMembers[2][0] : sMembers[2][1];
        unkF8 = Decision_Complete;
        unk100 = Decision_Failure;
        break;
    case 8:
        m_members = unk1B8 == 1 ? sMembers[3][0] : sMembers[3][1];
        unkF8 = Decision_Complete;
        unk100 = Decision_Failure;
        break;
    case 9:
        m_members = unk1B8 == 1 ? sMembers[4][0] : sMembers[4][1];
        break;
    case 10:
        m_members = unk1B8 == 1 ? sMembers[5][0] : sMembers[5][1];
        break;
    }
}

bool stOperatorRuleKumite::notifyEventDead(int entryId, u32 playerIndex, int arg) {
    if (m_condition->m_playersInitData[playerIndex].m_state == 1 &&
        m_condition->m_playersInitData[playerIndex].m_characterKind < 0x2E) {
        g_sndSystem->playSE(static_cast<SndID>(0x1B), -1, 0, 0, -1);
    }
    return stOperatorRuleMelee::notifyEventDead(entryId, playerIndex, arg);
}

// Follows the list to the next opponent; false at its end.
bool stOperatorRuleKumite::getNextCorpsPutMemberCharaKind(u8* characterKind, u8* colorNo) {
    while (unk1E0) {
        const Member* member = &m_members[unk1D4];
        if (member->m_next == Member::Next_Put) {
            *characterKind = member->m_characterKind;
            *colorNo = 0;
            if (*characterKind == Member::Chara_AnyPlayer) {
                *characterKind = 0.5f < randf() ? Member::Chara_Player1 : Member::Chara_Player2;
            }
            if (*characterKind == Member::Chara_Player1) {
                *characterKind = m_playerCharas[0];
                *colorNo = m_playerColors[0];
            } else if (*characterKind == Member::Chara_Player2) {
                *characterKind = m_playerCharas[1];
                *colorNo = m_playerColors[1];
            } else if (*characterKind == Member::Chara_List) {
                *characterKind = m_charaList[m_charaIndex];
            }
            return true;
        }
        if (member->m_next == Member::Next_End) {
            unk1E0 = false;
        } else {
            unk1D4 = member->m_next;
        }
    }
    return false;
}

// Sets up the next opponent of the list.
void stOperatorRuleKumite::putCorpsPutMember(stLoaderPlayer* loader, u32 characterKind, u32 colorNo, s8 playerNo, bool) {
    gmPlayerInitData* player = loader->getWatchPlayerInitData();
    const Member* member = &m_members[unk1D4];
    player->m_characterKind = characterKind;
    player->m_state = 1;
    player->m_playerId = playerNo;
    player->m_stockCount = 1;
    player->m_teamNo = 1;
    player->m_colorFileNo = getColorFileNo(characterKind, colorNo);
    player->m_colorNo = colorNo;
    player->m_cpuType = member->m_cpuType;
    player->m_cpuRank = member->m_cpuRank;
    player->m_attackRatio = 0.66666f;
    player->m_attackReactionMul = member->m_attackReactionMul;
    player->m_damageReactionMul = member->m_damageReactionMul;
    player->m_0x9 = randi(64) < 32 ? 1 : -1;
    if (characterKind >= Character_Zako_Boy) {
        player->m_startPointIdx = playerNo + 20;
    } else {
        player->m_startPointIdx = playerNo + 10;
    }
    int num = member->m_num;
    if (unk1BC - unk1B8 < num) {
        num = unk1BC - unk1B8;
    }
    unk1D0 = num;
    if (member->m_characterKind == Member::Chara_List) {
        m_charaIndex++;
        if (m_charaNum <= m_charaIndex) {
            createRandomMyCharaList(characterKind);
        }
    }
}

bool stOperatorRuleKumite::isSuddenDeath() {
    return false;
}

void stOperatorRuleKumite::calcScore() {
    setNormalResultInfo();
}

// Keeps the best result of the brawl: the time of a cleared one, else the number of beaten opponents. One player has the
// records of the character; two players share the records of the pair, here or online.
void stOperatorRuleKumite::calcHighScore() {
    if (unk75) {
        bool isClear = false;
        switch (m_condition->m_meleeInitData.m_corpsKind) {
        case 5:
            if (unk1C4 >= 10) {
                isClear = true;
            }
            break;
        case 6:
            if (unk1C4 >= 100) {
                isClear = true;
            }
            break;
        }
        if (isClear) {
            dispClear();
        }
        return;
    }
    gmGlobalRecord* record;
    bool isRecord = false;
    bool isClear = false;
    if (m_condition->m_meleeInitData.m_gameMode == 0xA) {
        if (unk1B8 == 1) {
            gmGlobalRecord::CharaNumData::SelCharView* chara = &g_GameGlobal->getGlobalRecordCharaNumDatap(exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind)))->m_selCharView;
            switch (m_condition->m_meleeInitData.m_corpsKind) {
            case 5: // 10 opponents
                if (unk1C4 >= 10) {
                    isClear = true;
                    if (!chara->unk9C_14 || m_framesElapsed < chara->unk14) {
                        isRecord = true;
                        chara->unk9C_14 = true;
                        chara->unk14 = m_framesElapsed;
                    }
                } else if (!chara->unk9C_14 && chara->unk14 < static_cast<u32>(unk1C4)) {
                    chara->unk14 = unk1C4;
                    isRecord = true;
                }
                break;
            case 6: // 100 opponents
                if (unk1C4 >= 100) {
                    isClear = true;
                    if (!chara->unk9C_13 || m_framesElapsed < chara->unk18) {
                        isRecord = true;
                        chara->unk9C_13 = true;
                        chara->unk18 = m_framesElapsed;
                    }
                    if (m_framesElapsed <= 10800 && isClearGetterOpen(20)) {
                        fn_80052AC0(0x209, 1);
                    }
                } else if (!chara->unk9C_13 && chara->unk18 < static_cast<u32>(unk1C4)) {
                    chara->unk18 = unk1C4;
                    isRecord = true;
                }
                break;
            case 7: // 3 minutes
                if (!chara->unk9C_12 && m_remainingFrameTime == 0) {
                    chara->unk9C_12 = true;
                }
                if (chara->unk1C < static_cast<u32>(unk1C4)) {
                    chara->unk1C = unk1C4;
                    isRecord = true;
                }
                break;
            case 8: // 15 minutes
                if (!chara->unk9C_11 && m_remainingFrameTime == 0) {
                    chara->unk9C_11 = true;
                }
                if (chara->unk20 < static_cast<u32>(unk1C4)) {
                    chara->unk20 = unk1C4;
                    isRecord = true;
                }
                break;
            case 9: // endless
                if (chara->unk24 < static_cast<u32>(unk1C4)) {
                    chara->unk24 = unk1C4;
                    isRecord = true;
                }
                break;
            case 10: // cruel
                if (chara->unk28 < static_cast<u32>(unk1C4)) {
                    chara->unk28 = unk1C4;
                    isRecord = true;
                }
                if (unk1C4 >= 10 && isClearGetterOpen(63)) {
                    fn_80052AC0(0x2A5, 1);
                }
                break;
            }
        } else {
            record = g_GameGlobal->m_record;
            switch (m_condition->m_meleeInitData.m_corpsKind) {
            case 5: // 10 opponents
                if (unk1C4 >= 10) {
                    isClear = true;
                    if (!record->m_pairRecord.unk0_14 || m_framesElapsed < record->m_pairRecord.scores[3]) {
                        isRecord = true;
                        record->m_pairRecord.unk0_14 = true;
                        record->m_pairRecord.scores[3] = m_framesElapsed;
                    }
                } else if (!record->m_pairRecord.unk0_14 && record->m_pairRecord.scores[3] < static_cast<u32>(unk1C4)) {
                    record->m_pairRecord.scores[3] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_pairRecord.unk2_14 = true;
                    record->m_pairRecord.pairs[3].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_pairRecord.pairs[3].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_pairRecord.pairs[3].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_pairRecord.pairs[3].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 6: // 100 opponents
                if (unk1C4 >= 100) {
                    isClear = true;
                    if (!record->m_pairRecord.unk0_13 || m_framesElapsed < record->m_pairRecord.scores[4]) {
                        isRecord = true;
                        record->m_pairRecord.unk0_13 = true;
                        record->m_pairRecord.scores[4] = m_framesElapsed;
                    }
                    if (m_framesElapsed <= 10800 && isClearGetterOpen(20)) {
                        fn_80052AC0(0x209, 1);
                    }
                } else if (!record->m_pairRecord.unk0_13 && record->m_pairRecord.scores[4] < static_cast<u32>(unk1C4)) {
                    record->m_pairRecord.scores[4] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_pairRecord.unk2_13 = true;
                    record->m_pairRecord.pairs[4].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_pairRecord.pairs[4].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_pairRecord.pairs[4].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_pairRecord.pairs[4].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 7: // 3 minutes
                if (!record->m_pairRecord.unk0_12 && m_remainingFrameTime == 0) {
                    record->m_pairRecord.unk0_12 = true;
                }
                if (record->m_pairRecord.scores[5] < static_cast<u32>(unk1C4)) {
                    record->m_pairRecord.scores[5] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_pairRecord.unk2_12 = true;
                    record->m_pairRecord.pairs[5].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_pairRecord.pairs[5].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_pairRecord.pairs[5].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_pairRecord.pairs[5].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 8: // 15 minutes
                if (!record->m_pairRecord.unk0_11 && m_remainingFrameTime == 0) {
                    record->m_pairRecord.unk0_11 = true;
                }
                if (record->m_pairRecord.scores[6] < static_cast<u32>(unk1C4)) {
                    record->m_pairRecord.scores[6] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_pairRecord.unk2_11 = true;
                    record->m_pairRecord.pairs[6].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_pairRecord.pairs[6].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_pairRecord.pairs[6].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_pairRecord.pairs[6].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 9: // endless
                if (record->m_pairRecord.scores[7] < static_cast<u32>(unk1C4)) {
                    record->m_pairRecord.scores[7] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_pairRecord.unk2_10 = true;
                    record->m_pairRecord.pairs[7].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_pairRecord.pairs[7].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_pairRecord.pairs[7].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_pairRecord.pairs[7].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 10: // cruel
                if (record->m_pairRecord.scores[8] < static_cast<u32>(unk1C4)) {
                    record->m_pairRecord.scores[8] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_pairRecord.unk2_9 = true;
                    record->m_pairRecord.pairs[8].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_pairRecord.pairs[8].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_pairRecord.pairs[8].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_pairRecord.pairs[8].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                if (unk1C4 >= 10 && isClearGetterOpen(63)) {
                    fn_80052AC0(0x2A5, 1);
                }
                break;
            }
        }
    } else if (m_condition->m_meleeInitData.m_gameMode == 0x10) {
        if (unk1B8 == 2) {
            record = g_GameGlobal->m_record;
            switch (m_condition->m_meleeInitData.m_corpsKind) {
            case 5: // 10 opponents
                if (unk1C4 >= 10) {
                    isClear = true;
                    if (!record->m_onlinePairRecord.flags.unk0_14 || m_framesElapsed < record->m_onlinePairRecord.scores[2]) {
                        isRecord = true;
                        record->m_onlinePairRecord.flags.unk0_14 = true;
                        record->m_onlinePairRecord.scores[2] = m_framesElapsed;
                    }
                } else if (!record->m_onlinePairRecord.flags.unk0_14 && record->m_onlinePairRecord.scores[2] < static_cast<u32>(unk1C4)) {
                    record->m_onlinePairRecord.scores[2] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_onlinePairRecord.flags.unk0_5 = true;
                    record->m_onlinePairRecord.pairs[2].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_onlinePairRecord.pairs[2].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_onlinePairRecord.pairs[2].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_onlinePairRecord.pairs[2].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 6: // 100 opponents
                if (unk1C4 >= 100) {
                    isClear = true;
                    if (!record->m_onlinePairRecord.flags.unk0_13 || m_framesElapsed < record->m_onlinePairRecord.scores[3]) {
                        isRecord = true;
                        record->m_onlinePairRecord.flags.unk0_13 = true;
                        record->m_onlinePairRecord.scores[3] = m_framesElapsed;
                    }
                } else if (!record->m_onlinePairRecord.flags.unk0_13 && record->m_onlinePairRecord.scores[3] < static_cast<u32>(unk1C4)) {
                    record->m_onlinePairRecord.scores[3] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_onlinePairRecord.flags.unk0_4 = true;
                    record->m_onlinePairRecord.pairs[3].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_onlinePairRecord.pairs[3].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_onlinePairRecord.pairs[3].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_onlinePairRecord.pairs[3].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 7: // 3 minutes
                if (!record->m_onlinePairRecord.flags.unk0_12 && m_remainingFrameTime == 0) {
                    record->m_onlinePairRecord.flags.unk0_12 = true;
                }
                if (record->m_onlinePairRecord.scores[4] < static_cast<u32>(unk1C4)) {
                    record->m_onlinePairRecord.scores[4] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_onlinePairRecord.flags.unk0_3 = true;
                    record->m_onlinePairRecord.pairs[4].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_onlinePairRecord.pairs[4].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_onlinePairRecord.pairs[4].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_onlinePairRecord.pairs[4].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 8: // 15 minutes
                if (!record->m_onlinePairRecord.flags.unk0_11 && m_remainingFrameTime == 0) {
                    record->m_onlinePairRecord.flags.unk0_11 = true;
                }
                if (record->m_onlinePairRecord.scores[5] < static_cast<u32>(unk1C4)) {
                    record->m_onlinePairRecord.scores[5] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_onlinePairRecord.flags.unk0_2 = true;
                    record->m_onlinePairRecord.pairs[5].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_onlinePairRecord.pairs[5].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_onlinePairRecord.pairs[5].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_onlinePairRecord.pairs[5].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 9: // endless
                if (record->m_onlinePairRecord.scores[6] < static_cast<u32>(unk1C4)) {
                    record->m_onlinePairRecord.scores[6] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_onlinePairRecord.flags.unk0_1 = true;
                    record->m_onlinePairRecord.pairs[6].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_onlinePairRecord.pairs[6].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_onlinePairRecord.pairs[6].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_onlinePairRecord.pairs[6].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            case 10: // cruel
                if (record->m_onlinePairRecord.scores[7] < static_cast<u32>(unk1C4)) {
                    record->m_onlinePairRecord.scores[7] = unk1C4;
                    isRecord = true;
                }
                if (isRecord) {
                    record->m_onlinePairRecord.flags.unk0_0 = true;
                    record->m_onlinePairRecord.pairs[7].char0 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[0].m_characterKind));
                    record->m_onlinePairRecord.pairs[7].color0 = m_condition->m_playersInitData[0].m_colorNo;
                    record->m_onlinePairRecord.pairs[7].char1 = exchangeGmCharacterKindToMuCharKind(static_cast<gmCharacterKind>(m_condition->m_playersInitData[1].m_characterKind));
                    record->m_onlinePairRecord.pairs[7].color1 = m_condition->m_playersInitData[1].m_colorNo;
                }
                break;
            }
        }
    }
    if (isClear) {
        dispClear();
    }
    m_0x258 = isRecord;
}

// Shuffles the random opponents; the first one is not the character that was out last.
void stOperatorRuleKumite::createRandomMyCharaList(u32 characterKind) {
    int i;
    int last = m_charaNum - 1;
    for (i = 0; i < m_charaNum; i++) {
        int index = randi(last);
        u8 value = m_charaList[i];
        m_charaList[i] = m_charaList[index];
        m_charaList[index] = value;
    }
    if (m_charaList[0] == characterKind) {
        u8 value = m_charaList[0];
        m_charaList[0] = m_charaList[1];
        m_charaList[1] = value;
    }
    for (int i = 0; i < m_charaNum; i++) {
        switch (m_charaList[i]) {
        case 3:
        case 4: {
            gmCharacterKind value = randi(99) < 50 ? Character_Samus : Character_ZeroSuitSamus;
            m_charaList[i] = value;
            break;
        }
        case 14:
        case 15: {
            gmCharacterKind value = randi(99) < 50 ? Character_Zelda : Character_Sheik;
            m_charaList[i] = value;
            break;
        }
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
            int value = randi(99);
            if (value < 33) {
                m_charaList[i] = 29;
            } else if (value < 66) {
                m_charaList[i] = 31;
            } else {
                m_charaList[i] = 33;
            }
            break;
        }
    }
    m_charaIndex = 0;
}
