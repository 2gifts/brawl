// The fighter manager's log-event notifications (the second text run of the original ft_manager unit, after its weak
// template code): they keep the battle logs of the owners up to date when a fighter hits or dies. The run starts with the
// this-adjusting thunks of ftManager's observer overrides, which come with the vtable of ft_manager.cpp and are not
// emitted here.
#include <ft/fighter.h>
#include <ft/ft_entry_manager.h>
#include <ft/ft_log_transactor.h>
#include <ft/ft_manager.h>
#include <ft/ft_owner.h>
#include <gf/gf_task.h>
#include <so/article/so_article.h>
#include <so/so_external_value_accesser.h>

// TODO: 97%: the original keeps this in r24 and the attack kind in r25 (ours r25/r26), normalizes the team-attack bit
// to a bool as it does the team bit, and is three instructions longer.
// A hit between two tasks: the damage the attacker's owner dealt (all, with the kinds counted apart), the damage the
// target took from that player, team hits, and the attack the hit belongs to.
// HYPOTHESIS: the meaning of the log indices and of the attack kinds 0x34 and 0x5C/0x5D; work flag 0x1200002E marks a
// fighter played as the sub owner of its entry.
void ftManager::notifyLogEventCollisionHit(float damage, int attackerTaskId, int targetTaskId, int attackKind) {
    gfTask* attacker = gfTask::getTask(attackerTaskId);
    gfTask* attackerOwner = NULL;
    gfTask* target = gfTask::getTask(targetTaskId);
    int attackerEntryId = -1;
    int targetEntryId = -1;
    if (attacker != NULL) {
        u32 ownerTaskId = soExternalValueAccesser::getTeamOwnerId(&dynamic_cast<StageObject&>(*attacker));
        if (ownerTaskId == targetTaskId) {
            return;
        }
        attackerOwner = gfTask::getTask(ownerTaskId);
    }
    bool isSubOwner = false;
    if (attackerOwner != NULL && attackerOwner->m_taskCategory == gfTask::Category_Fighter) {
        Fighter* fighter = dynamic_cast<Fighter*>(attackerOwner);
        attackerEntryId = fighter->m_entryId;
        isSubOwner = soExternalValueAccesser::getWorkFlag(fighter, 0x1200002E);
    }
    if (target != NULL && target->m_taskCategory == gfTask::Category_Fighter) {
        targetEntryId = dynamic_cast<Fighter*>(target)->m_entryId;
    }
    if (attackerEntryId != -1 && target != NULL &&
        (target->m_taskCategory == gfTask::Category_Fighter || target->m_taskCategory == gfTask::Category_Enemy)) {
        ftOwner* owner;
        if (isSubOwner == true) {
            owner = getSubOwner(attackerEntryId);
        } else {
            owner = getOwner(attackerEntryId);
        }
        owner->addLogFloat(damage, 2, 0);
        if ((u32)attackKind == 0x34) {
            owner->addLogFloat(damage, 3, 0);
        }
        if ((u32)(attackKind - 0x5C) <= 1) {
            owner->addLogFloat(damage, 4, 0);
        }
        if (targetEntryId != -1) {
            int playerNo = getPlayerNo(attackerEntryId);
            ftOwner* targetOwner = getOwner(targetEntryId);
            targetOwner->addLogFloat(damage, 5, playerNo);
            if (bool(m_isTeams) == true && bool(static_cast<u8>(m_isTeamAttack)) == true) {
                if (owner->getPointTeam() == targetOwner->getPointTeam()) {
                    owner->addLogInt(1, 6, 0);
                }
            }
        }
    }
    if (attackerEntryId != -1) {
        ftOwner* owner = getOwner(attackerEntryId);
        int serial = 0;
        gfTask::Category category = attacker->m_taskCategory;
        if (category == gfTask::Category_Fighter) {
            Fighter* subFighter = g_ftManager->getSubFighter(attackerEntryId);
            if (subFighter == NULL || subFighter->m_taskId != attackerOwner->m_taskId) {
                ftLogTransactor::notifyEventCurrentAttack(owner, static_cast<StageObject*>(attacker));
                soLogAttackInfo* info = owner->getLog().m_logAttackInfoModule.getAttackInfo(0);
                if (info != NULL) {
                    serial = info->_4;
                }
            }
        } else if (category != gfTask::Category_Enemy && category != gfTask::Category_Ground) {
            soArticle* article = dynamic_cast<soArticle*>(attacker);
            if (article != NULL) {
                soLogAttackInfo info = article->getLogAttackInfo();
                serial = info._4;
                ftLogTransactor::notifyEventAttack(owner, info._0, static_cast<StageObject*>(attacker));
            }
        }
        if (targetEntryId != -1) {
            ftLogTransactor::notifyEventHit(getOwner(targetEntryId), serial, target);
        }
    }
}

// TODO: 99.3%: the owner and the entry count swap r30/r31.
// The death of an entry: the first one to fall, the falls that are suicides or self-destructs, the side of the blast
// zone, and the end of the current attack streak.
// HYPOTHESIS: the meaning of the flags and the parameters (fallKind and the blast zone side).
void ftManager::notifyLogEventDead(int entryId1, int entryId2, int side, int fallKind) {
    ftEntry* entry = m_entryManager->getEntity(entryId1);
    ftOwner* owner = m_entryManager->getEntity(entry->m_heartSwapEntryId != -1 ? entry->m_heartSwapEntryId : entryId1)->m_owner;
    if (!owner->getLog().m_logDataAccesser.isFlag(0x11, 0)) {
        int count = m_entryManager->m_entryArrayVector.size();
        bool isFirst = true;
        for (int i = 0, n = count; i < n; i++) {
            if (m_entryManager->m_entryArrayVector.at(i)->m_owner->getLog().m_logDataAccesser.isFlag(0x11, 0)) {
                isFirst = false;
            }
        }
        if (isFirst) {
            owner->onLogFlag(0x11, 0);
        }
    }
    if (fallKind == 2) {
        owner->onLogFlag(0x10, 0);
    }
    if (fallKind == 1) {
        owner->addLogInt(1, 2, 0);
    }
    switch (side) {
    case 0:
        owner->onLogFlag(10, 0);
        break;
    case 1:
        owner->onLogFlag(11, 0);
        break;
    case 3:
        owner->onLogFlag(8, 0);
        break;
    case 2:
        owner->onLogFlag(9, 0);
        break;
    }
    if (isValidEntryId(entryId2)) {
        ftEntry* attacker = m_entryManager->getEntity(entryId2);
        m_entryManager->getEntity(attacker->m_heartSwapEntryId != -1 ? attacker->m_heartSwapEntryId : entryId2);
    }
    owner->offLogFlag(0x12, 0);
    owner->offLogFlag(0x13, 0);
}
