#define SO_STATUS_DATA_FIELDS
#define SO_COLLISION_SEARCH_PART_CLASS
#define SO_COLLISION_SEARCH_MODULE_CTOR
#define SO_EVENT_PRESENTER_UPDATE_CHECK_MANAGE_ID
#define SO_EVENT_PRESENTER_LOOKUP_RESULT
#define SO_COLLISION_CTOR_DTOR
#define SO_COLLISION_GROUP_ALIGNED
#include <gf/gf_camera.h>
#include <so/anim/so_anim_cmd_event_presenter.h>
#include <so/status/so_status_event_presenter.h>
#include <so/collision/so_collision_search_module_impl.h>
#include <so/collision/so_collision_search_part.h>
#include <so/event/so_event_system.h>
#include <so/so_common_data_accesser.h>
#include <so/so_module_accesser.h>
#include <so/stop/so_stop_module_impl.h>
#include <types.h>

void soCollisionSetLogLife(soCollision* collision, soCollisionLog* log, int life, u32 groupIndex);
void soCollisionResetLogTaskId(soCollision* collision, soCollisionLog* log, u32 groupIndex);

inline soCollisionSearchModule::~soCollisionSearchModule() { }

soCollisionSearchModuleImpl::soCollisionSearchModuleImpl(soModuleAccesser* acc, int taskId, u8 category, void* parts, bool keepLog) :
    soStatusEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    soAnimCmdEventObserver(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), (s8)-1),
    soEventPresenter<soCollisionSearchEventObserver>(static_cast<soEventManager&>(acc->getEventManageModule()).getManageId(), 0x11, soEventPresenterLocalStore),
    m_moduleAccesser(acc),
    m_collisionSearchPartArray(static_cast<soArray<soCollisionSearchPart>*>(parts)),
    m_48(1.0f),
    m_collisionGroupArrayVector(1),
    m_collision(taskId, (gfTask::Category)category, (int)acc->getTeamModule().getTeam(), 5, &m_collisionGroupArrayVector, false) {
    m_nodeIndex = -1;
    m_isInflict = 0;
    m_checkInterval = 0;
    unk104 = 0;
    unk105 = keepLog;
}

soCollisionSearchModuleImpl::~soCollisionSearchModuleImpl() { }

void soCollisionSearchModuleImpl::activate(float param, int taskId) {
    m_collision.m_taskId = taskId;
    m_48 = param;
    unk100 = m_checkInterval;
    for (int i = 0; i < m_collisionSearchPartArray->size(); i++) {
        m_collisionSearchPartArray->at(i).reset();
    }
    m_isInflict = 0;
}

void soCollisionSearchModuleImpl::deactivate() {
    if (unk105 == 0) {
        m_collision.clean();
    } else {
        m_collision.initLogAll();
        m_collision.initPastLogAll(0);
    }
    m_collision.m_taskId = -1;
}

void soCollisionSearchModuleImpl::begin() {
    m_nodeIndex = -1;
    unk104 = 0;
}

void soCollisionSearchModuleImpl::clearAll() {
    for (int i = 0; i < m_collisionSearchPartArray->size(); i++) {
        m_collisionSearchPartArray->at(i).m_status = 0;
    }
}

void soCollisionSearchModuleImpl::clear(u32 partIndex) {
    soCollisionSearchPart& part = m_collisionSearchPartArray->at(partIndex);
    part.m_status = 0;
}

void soCollisionSearchModuleImpl::set(u32 partIndex, u32 groupIndex, soCollisionSearchData* collisionSearchData) {
    int index;
    int activeGroup;
    m_collision.allocateCollision(partIndex, collisionSearchData->m_unk14e, groupIndex);
    newCollision* collision = m_collision.getCollision(partIndex, groupIndex);
    if (m_collisionSearchPartArray->at(partIndex).m_status == 0 ||
        (int)groupIndex != m_collisionSearchPartArray->at(partIndex).unk58) {
        soCollisionSearchPart& newPart = m_collisionSearchPartArray->at(partIndex);
        newPart.m_status = 1;
        m_collisionSearchPartArray->at(partIndex).unk58 = groupIndex;
        m_collision.initLog(groupIndex);
        activeGroup = m_collisionSearchPartArray->at(partIndex).unk58;
        for (index = 0; index < m_collisionSearchPartArray->size(); index++) {
            if (m_collisionSearchPartArray->at(index).m_status != 0 && index != (int)partIndex &&
                activeGroup == m_collisionSearchPartArray->at(index).unk58) {
                goto setData;
            }
        }
        m_collision.initPastLog(activeGroup, false);
    }
setData:
    m_collisionSearchPartArray->at(partIndex).set(collisionSearchData, collision);
    m_collision.m_isNoTeam = collisionSearchData->m_isNoTeam;
    if (unk104 == 1) {
        soCollisionSearchPart* part;
        soModelModule* modelModule = m_moduleAccesser->m_enumerationStart->m_modelModule;
        part = &m_collisionSearchPartArray->at(partIndex);
        part->initPos(m_48, modelModule, collision);
    }
}

bool soCollisionSearchModuleImpl::isSearch(u32 partIndex) {
    return m_collisionSearchPartArray->at(partIndex).m_status != 0;
}

float soCollisionSearchModuleImpl::getSize(u32 partIndex) {
    return m_collisionSearchPartArray->at(partIndex).m_data.m_size;
}

void soCollisionSearchModuleImpl::setSize(u32 partIndex, float size) {
    m_collisionSearchPartArray->at(partIndex).m_data.m_size = size;
}

void soCollisionSearchModuleImpl::setPos(int nodeIndex, Vec3f* startOffsetPos, Vec3f* endOffsetPos) {
    float ez, ey, ex, sz, sy, sx;
    sx = startOffsetPos->m_x;
    sy = startOffsetPos->m_y;
    sz = startOffsetPos->m_z;
    ex = endOffsetPos->m_x;
    ey = endOffsetPos->m_y;
    ez = endOffsetPos->m_z;
    m_startOffsetPos.m_x = sx;
    m_startOffsetPos.m_y = sy;
    m_startOffsetPos.m_z = sz;
    m_endOffsetPos.m_x = ex;
    m_endOffsetPos.m_y = ey;
    m_endOffsetPos.m_z = ez;
    m_nodeIndex = nodeIndex;
}

soCollisionSearchData* soCollisionSearchModuleImpl::getData(u32 partIndex) const {
    return &m_collisionSearchPartArray->at(partIndex).m_data;
}

void soCollisionSearchModuleImpl::update(float posX, float scale) {
    int i;
    m_48 = scale;
    bool isStop = m_moduleAccesser->getStopModule().isStop();
    int groupNum = m_collisionGroupArrayVector.size();
    for (i = 0; i < groupNum; i++) {
        m_collision.initCheck(i);
        m_collision.updateGroup(posX, 0.0f, i);
        m_collision.updatePastLog(isStop, i);
    }
    if (m_checkInterval > 0) {
        if (unk100 == 0) {
            unk100 = m_checkInterval;
        } else {
            unk100--;
            return;
        }
    }
    soCollisionSearchPart* part;
    soModelModule* modelModule;
    int groupIndex;
    u32 isActive = false;
    int j;
    int partNum = m_collisionSearchPartArray->size();
    for (j = 0; j < partNum; j++) {
        if (m_collisionSearchPartArray->at(j).m_status != 0) {
            if (j == m_nodeIndex) {
                groupIndex = m_collisionSearchPartArray->at(j).unk58;
                modelModule = m_moduleAccesser->m_enumerationStart->m_modelModule;
                part = &m_collisionSearchPartArray->at(j);
                if (part->update(m_48, modelModule, m_collision.getCollision(j, groupIndex), &m_startOffsetPos, &m_endOffsetPos) == true) {
                    isActive = true;
                }
            } else {
                int groupIndex = m_collisionSearchPartArray->at(j).unk58;
                soModelModule* modelModule = m_moduleAccesser->m_enumerationStart->m_modelModule;
                soCollisionSearchPart* part = &m_collisionSearchPartArray->at(j);
                if (part->update(m_48, modelModule, m_collision.getCollision(j, groupIndex), NULL, NULL) == true) {
                    isActive = true;
                }
            }
        }
    }
    if (isActive == true) {
        m_collision.addCheckList();
    }
    unk104 = 1;
}

// Reports every logged hit of the search parts to the observers, then restarts the log's life.
void soCollisionSearchModuleImpl::checkLog() {
    m_isInflict = 0;
    soInstanceManagerFullProperty<soCollisionSearchEventObserver*>* list = getObserverList();
    int num = m_collisionGroupArrayVector.size();
    for (int i = 0; i < num; i++) {
        nw4r::ut::List* logList = static_cast<nw4r::ut::List*>(m_collision.getLogList(i));
        soCollisionLog* log = NULL;
        while ((log = static_cast<soCollisionLog*>(nw4r::ut::List_GetNext(logList, log))) != NULL) {
            for (int j = 0; j < (int)list->size(); j++) {
                list->atIndex(j)->notifyEventCollisionSearch(log, m_moduleAccesser);
            }
            m_isInflict |= 1 << log->m_kind;
            int life = m_collisionSearchPartArray->at(log->m_damageIndex).m_data.m_logLife;
            soCollisionSetLogLife(&m_collision, log, life, i);
        }
    }
}

bool soCollisionSearchModuleImpl::check() {
    if (m_isInflict == 0) {
        return false;
    }
    soInstanceManagerFullProperty<soCollisionSearchEventObserver*>* list = getObserverList();
    bool result = false;
    for (int i = 0; i < (s32)list->size(); i++) {
        if (list->atIndex(i)->notifyEventCollisionSearchCheck() == true) {
            result = true;
        }
    }
    return result;
}

bool soCollisionSearchEventObserver::notifyEventCollisionSearchCheck() {
    return false;
}

void soCollisionSearchModuleImpl::invalidLog(soCollisionLog* collisionLog, u32 groupIndex) {
    soCollisionResetLogTaskId(&m_collision, collisionLog, groupIndex);
}

void soCollisionSearchModuleImpl::renderDebug() {
    int groupIndex;
    nw4r::math::_MTX34 view = gfCameraManager::getManager()->m_cameras[0].m_viewMatrix;
    for (int i = 0; i < m_collisionSearchPartArray->size(); i++) {
        if (m_collisionSearchPartArray->at(i).m_status != 0) {
            if (m_checkInterval == 0 || unk100 == m_checkInterval) {
                groupIndex = m_collisionSearchPartArray->at(i).unk58;
                soCollisionSearchPart& part = m_collisionSearchPartArray->at(i);
                part.debugDisplay(&view, m_collision.getCollision(i, groupIndex));
            }
        }
    }
}

// Search anim cmds (group 6): 0x10 and 0x2E start a part's search, 0x11 changes its size, 0x12 stops it and 0x13 stops
// every part.
bool soCollisionSearchModuleImpl::notifyEventAnimCmd(acAnimCmd* acmd, soModuleAccesser* moduleAccesser, int unk3) {
    s8 group = acmd->getGroup();
    if (!isObserv(group)) {
        return false;
    }
    if (acmd->getType() <= -1 || acmd->getType() >= 0x30) {
        return false;
    }
    switch (acmd->getType()) {
    case 0x10:
    case 0x2e: {
        soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        soCollisionSearchData data;
        int partIndex = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        int groupIndex = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        data.m_node = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        data.m_size = acGetCmdArg(argList, 0).getFloatData();
        acShiftCmdArg(argList);
        data.m_offset.m_x = acGetCmdArg(argList, 0).getFloatData();
        acShiftCmdArg(argList);
        data.m_offset.m_y = acGetCmdArg(argList, 0).getFloatData();
        acShiftCmdArg(argList);
        data.m_offset.m_z = acGetCmdArg(argList, 0).getFloatData();
        acShiftCmdArg(argList);
        data.m_unk10a = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        data.m_unk10b = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        data.m_unk10c = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        data.m_unk10d = acGetCmdArg(argList, 0).getBoolData();
        acShiftCmdArg(argList);
        data.m_unk14a = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        data.m_unk14b = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        data.m_unk14c = acGetCmdArg(argList, 0).getBoolData();
        acShiftCmdArg(argList);
        data.m_logLife = acGetCmdArg(argList, 0).getIntData();
        acShiftCmdArg(argList);
        data.m_isNoTeam = acGetCmdArg(argList, 0).getBoolData();
        acShiftCmdArg(argList);
        acCmdArg lastArg = acGetCmdArg(argList, 0);
        data.m_unk14e = lastArg.getIntData();
        // The long form reads its last argument a second time as a flag.
        if (acmd->getType() == 0x2e) {
            data.m_unk14f = lastArg.getBoolData() == true;
        } else {
            data.m_unk14f = false;
        }
        set(partIndex, groupIndex, &data);
        return true;
    }
    case 0x12: {
        soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(argList, 0);
        if (partArg.getArgType() != 0) {
            return true;
        }
        clear(partArg.getIntData());
        return true;
    }
    case 0x13:
        clearAll();
        return true;
    case 0x11: {
        soArrayContractibleTable<const acCmdArgConv> argList = acmd->getArgList();
        const acCmdArg& partArg = acGetCmdArg(argList, 0);
        if (partArg.getArgType() != 0) {
            return true;
        }
        acShiftCmdArg(argList);
        const acCmdArg& sizeArg = acGetCmdArg(argList, 0);
        if (sizeArg.getArgType() != 1) {
            return true;
        }
        setSize(partArg.getIntData(), sizeArg.getFloatData());
        return true;
    }
    default:
        return false;
    }
}

bool soCollisionSearchModuleImpl::isObserv(char unk1) {
    return unk1 == 6;
}

void soCollisionSearchModuleImpl::notifyEventChangeStatus(int statusKind, int prevStatusKind, const soStatusData* statusData, soModuleAccesser* moduleAccesser) {
    if (!statusData->m_isKeepSearch) {
        clearAll();
    }
}

void soCollisionSearchModuleImpl::setCheckInterval(int interval) {
    unk100 = interval;
    m_checkInterval = interval;
}

int soCollisionSearchModuleImpl::isInflict() {
    return m_isInflict;
}
