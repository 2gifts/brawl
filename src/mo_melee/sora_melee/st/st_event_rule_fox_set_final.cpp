#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <revolution/OS/OSError.h>
#include <st/st_event_rule.h>
#include <types.h>

stEventRuleFoxSetFinal::stEventRuleFoxSetFinal() : stEventRule(1) { }

stEventRuleFoxSetFinal::~stEventRuleFoxSetFinal() { }

// The first player starts the event with a Final Smash ready.
void stEventRuleFoxSetFinal::notifyEventStartGame() {
    OSReport("stEventRuleFoxSetFinal::notifyEventStartGame()\n");
    int entryId = g_ftManager->getEntryId(0);
    if (g_ftManager->isValidEntryId(entryId)) {
        g_ftManager->setFinal(entryId, false);
        g_ftManager->getOwner(entryId)->setFinal(1, 1);
        OSReport("stEventRuleFoxSetFinal::notifyEventStartGame() setFinal()\n");
    }
}
