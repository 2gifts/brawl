#include <types.h>
#include <gf/gf_scene.h>
#include <memory.h>
#include <gf/gf_module.h>
#include <string.h>

extern "C" char lbl_80422EB8[];
extern "C" char lbl_8059C660;
extern "C" void OSReport(const char* msg, ...);

void gfSceneManager::changeNextScene() {
    m_prevScene = m_currentScene;
    m_currentScene = NULL;
    while (true) {
        m_currentSequence->setNext();
        if (unk28C != 3) {
            break;
        }
        // MATCH-ONLY: the next sequence name must be loaded before the null check to match the schedule.
        const char* nextName = m_nextSequence->m_sequenceName;
        OSReport(lbl_80422EB8, m_currentSequence != NULL ? m_currentSequence->m_sequenceName : &lbl_8059C660, nextName);
        m_currentSequence->exit();
        gfSequence* nextSequence = m_nextSequence;
        m_nextSequence = NULL;
        m_prevSequence = m_currentSequence;
        m_currentSequence = nextSequence;
        unk28C = 0;
        nextSequence->start();
        unk28C = 1;
    }
    // MATCH-ONLY: the next scene name must be loaded before the null check to match the schedule.
    const char* nextName = m_nextScene->m_sceneName;
    OSReport(lbl_80422EB8, m_prevScene != NULL ? m_prevScene->m_sceneName : &lbl_8059C660, nextName);
    processStep = 0;
    m_currentScene = m_nextScene;
    m_nextScene = NULL;
    m_currentScene->setModule();
}

// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
// HYPOTHESIS: singleton instance pointer; the original .sbss object is 8 bytes, the second word is unused here.
gfSceneManager* lbl_805A0060[2] = { 0 };

gfSceneManager::gfSceneManager() {
    m_prevScene = NULL;
    m_currentScene = NULL;
    m_nextScene = NULL;
    m_prevSequence = NULL;
    m_currentSequence = NULL;
    m_nextSequence = NULL;
    m_sceneCount = 0;
    m_sequenceCount = 0;
    m_flag278_7 = true;
    m_isSceneStarted = false;
    m_startedScene = NULL;
    m_memoryLayout = 0;
    unk1 = 0;
    processStep = 0;
    unk28C = 0;
    LoadModuleEntry* entry = m_loadModules;
    do {
        entry->m_name = NULL;
        entry->m_sceneName = NULL;
        entry->m_flag = false;
        entry->m_state = 0;
        entry++;
    } while (entry < m_loadModules + 11);
    m_loadModuleStep = 0;
    unk31C = 0;
    for (int i = 0; i < 100; i++) {
        m_scenes[i] = NULL;
    }
    for (int i = 0; i < 50; i++) {
        m_sequences[i] = NULL;
    }
}

gfSceneManager* gfSceneManager::create() {
    if (lbl_805A0060[0] == NULL) {
        lbl_805A0060[0] = new (Heaps::SystemFW) gfSceneManager();
    }
    return lbl_805A0060[0];
}

gfSceneManager* gfSceneManager::getInstance() {
    return lbl_805A0060[0];
}

static inline bool isModuleRequested(const char* name) {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    for (int i = 0; i < 11; i++) {
        if (mgr->m_loadModules[i].m_name != NULL && mgr->m_loadModules[i].m_state == 3 && strcmp(mgr->m_loadModules[i].m_name, name) == 0) {
            return true;
        }
    }
    return false;
}

static inline void addModuleRequest(const char* name, const char* sceneName, bool flag) {
    gfSceneManager* mgr = gfSceneManager::getInstance();
    for (int i = 0; i < 11; i++) {
        if (mgr->m_loadModules[i].m_name == NULL) {
            mgr->m_loadModules[i].m_name = name;
            mgr->m_loadModules[i].m_sceneName = sceneName;
            mgr->m_loadModules[i].m_flag = flag;
            mgr->m_loadModules[i].m_state = 1;
            break;
        }
    }
}

bool gfScene::setLoadModule(const char* name, bool p2) {
    if (!g_gfModuleManager->isLoaded(name) || isModuleRequested(name) == true) {
        addModuleRequest(name, m_sceneName, p2);
        return true;
    }
    return false;
}
