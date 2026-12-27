#include <st/st_event_rule.h>
#include <types.h>

stEventRuleYoshiEgg::stEventRuleYoshiEgg() : stEventRule(1) {
    m_count = 0;
}

stEventRuleYoshiEgg::~stEventRuleYoshiEgg() { }

void stEventRuleYoshiEgg::notifyEventYoshiEgg(int num) {
    m_count += num;
}

bool stEventRuleYoshiEgg::chechEventRule() {
    if (m_count >= 2) {
        unk8 = 7;
        unkC = 4;
        return true;
    }
    return false;
}
