#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <st/stage.h>
#include <st/st_event_rule.h>
#include <types.h>

extern "C" void OSReport(const char* msg, ...);

stEventRuleDeadReason::stEventRuleDeadReason(int reason) : stEventRule(1) {
    m_state = reason;
}

stEventRuleDeadReason::~stEventRuleDeadReason() { }

// Reason 0 ends the fighter's stock when the log says it was killed by the Dragoon (log flag 0x13), reason 1 when it
// was killed by a Final Smash (log flag 0x12); both report it on the debug console. Returns 0 when the stock was taken.
u8 stEventRuleDeadReason::notifyEventDead(int entryId, u32 playerIndex) {
    ftOwner* owner = g_ftManager->getOwner(entryId);
    switch (m_state) {
    case 0:
        if (owner->getLog().m_logDataAccesser.isFlag(0x13, 0) == true) {
            OSReport("dead from dragoon \n");
            owner->setStockCount(0);
            return 0;
        }
        break;
    case 1:
        if (owner->getLog().m_logDataAccesser.isFlag(0x12, 0) == true) {
            OSReport("dead from final \n");
            owner->setStockCount(0);
            return 0;
        }
        break;
    }
    return 1;
}

bool stEventRuleDeadReason::chechEventRule() {
    bool decide = false;
    if (m_state == 1 && g_Stage != NULL) {
        decide = true;
    }
    if (decide) {
        return g_Stage->isEventEnd(0, &unk8, &unkC);
    }
    return false;
}
