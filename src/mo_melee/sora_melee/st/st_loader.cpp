#include <gf/gf_task_scheduler.h>
#include <st/loader/st_loader.h>
#include <types.h>
#include <memory.h>

// HYPOTHESIS: m_state runs 0 (idle) .. 3 (loaded) .. 5 .. 6 (finished).

stLoader::stLoader(const char* taskName) : gfTask(taskName, gfTask::Category_None, 0xd, 6, true), m_globalModeMelee(NULL), m_state(0) {
    m_isEntity = false;
    m_isRequested = false;
    m_isLockRequested = false;
    m_globalModeMelee = g_GameGlobal->m_modeMelee;
    unk2C_b1 = false;
}

stLoader::~stLoader() { }

void stLoader::processBegin() { }

bool stLoader::isLoad() {
    return m_state == 3;
}

bool stLoader::isEmpty() {
    return m_state == 0;
}

bool stLoader::isFinish() {
    if (m_state == 6) {
        return true;
    }
    return isEmpty() == true;
}

bool stLoader::isEntity() {
    return m_isEntity == true;
}

void stLoader::entryEntity() {
    m_isEntity = true;
}

void stLoader::removeEntity() {
    m_isEntity = false;
}

void stLoader::setLockRequested() {
    m_isLockRequested = true;
}

bool stLoader::requestOnce() {
    if (m_isRequested == true) {
        return false;
    }
    m_isRequested = true;
    return true;
}

void stLoader::setGlobalModeMelee(gmGlobalModeMelee* globalModeMelee) {
    m_globalModeMelee = globalModeMelee;
}
