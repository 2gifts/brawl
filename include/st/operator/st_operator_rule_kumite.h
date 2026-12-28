#pragma once

#include <StaticAssert.h>
#include <st/operator/st_operator_rule_melee.h>
#include <types.h>

// The rule of the multi-man brawls: one or two players against a line of opponents.
class stOperatorRuleKumite : public stOperatorRuleMelee {
public:
    // HYPOTHESIS: an entry of the list of opponents; the roles of the fields come from putCorpsPutMember.
    struct Member {
        enum {
            Next_Put = 0xFE, // the entry is an opponent
            Next_End = 0xFF  // the list ends here; any other value is the entry to go on with
        };
        enum {
            Chara_AnyPlayer = 0xFC, // the character of the first or the second player
            Chara_Player1 = 0xFD,
            Chara_Player2 = 0xFE,
            Chara_List = 0xFF       // the next character of the shuffled list
        };

        u8 m_next;
        u8 m_num;           // how many are out at a time
        u8 m_characterKind;
        u8 m_cpuRank;
        u8 m_cpuType;
        float m_attackReactionMul;
        float m_damageReactionMul;
    };

    const Member* m_members;
    int m_charaNum;
    int m_charaIndex;
    u8 m_charaList[0x40];
    int m_playerCharas[2];  // 0x2A8 the characters of the two players (Character_SelectNone for a missing one)
    int m_playerColors[2];  // 0x2B0 the colors of the opponents that have them

    void createRandomMyCharaList(u32);

    // HYPOTHESIS: forwards the stOperatorRuleMelee constructor argument.
    stOperatorRuleKumite(u8);
    virtual ~stOperatorRuleKumite();
    virtual void calcScore();
    virtual bool isSuddenDeath();
    virtual bool notifyEventDead(int entryId, u32 playerIndex, int);
    virtual void notifyEventStartStage();
    virtual void notifyEventSetupCorps();
    virtual void calcHighScore();
    virtual bool getNextCorpsPutMemberCharaKind(u8* characterKind, u8* colorNo);
    virtual void putCorpsPutMember(stLoaderPlayer* loader, u32 characterKind, u32 colorNo, s8 playerNo, bool);
};
static_assert(sizeof(stOperatorRuleKumite) == 0x2B8, "Class is wrong size!");
