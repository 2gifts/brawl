#include <types.h>
#include <ft/ft_status_uniq_process_gimmick.h>
#include <so/so_module_accesser.h>

void ftStatusUniqProcessGimmickLadder::initLadderCatch(soModuleAccesser* moduleAccesser, soGimmickLadderEventArgs* info) { }

void ftStatusUniqProcessGimmickLadder::execLadderCatch(soModuleAccesser* moduleAccesser, soGimmickLadderEventArgs* info) {
    adjustLadderMovement(moduleAccesser, info->m_upperNodePos.m_x, info->m_upperNodePos.m_y);
    correctX(moduleAccesser, info->m_upperNodePos.m_x, 1);
    correctY(moduleAccesser, info->m_upperNodePos.m_y, info->m_underNodePos.m_y, 1);
}

void ftStatusUniqProcessGimmickLadder::fixPosLadderCatch(soModuleAccesser* moduleAccesser, soGimmickLadderEventArgs* info) { }

void ftStatusUniqProcessGimmickLadder::exitLadderCatch(soModuleAccesser* moduleAccesser) { }

