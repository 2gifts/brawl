#include <gm/gm_global.h>
#include <revolution/OS/OSError.h>
#include <st/st_event_rule.h>
#include <st/stage.h>
#include <types.h>

stEventRuleDeepDungeon::stEventRuleDeepDungeon() : stEventRule(1) { }

stEventRuleDeepDungeon::~stEventRuleDeepDungeon() { }

// Once the stage has decided the event, the fourth player joins it as a CPU (HYPOTHESIS: m_state 1), and the change is
// reported once on the debug console. The message is Shift-JIS: "stEventRuleDeepDungeon::chechEventRule() conditions met".
bool stEventRuleDeepDungeon::chechEventRule() {
    if (g_Stage != NULL) {
        if (g_Stage->isEventEnd(0, &unk8, &unkC)) {
            if (g_GameGlobal->m_modeMelee->m_playersInitData[3].m_state != 1) {
                g_GameGlobal->m_modeMelee->m_playersInitData[3].m_state = 1;
                OSReport("stEventRuleDeepDungeon::chechEventRule() \x92\x6e\x92\xea\x82\xc9\x92\x85\x82\xa2\x82\xbd\x82\xc6\x8e\x76\x82\xed\x82\xea\x81\x60\n");
            }
        }
    }
    return false;
}
