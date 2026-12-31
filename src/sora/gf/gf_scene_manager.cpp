#include <types.h>
#include <gf/gf_scene.h>
#include <memory.h>
#include <gf/gf_module.h>
#include <revolution/OS/OSError.h>
#include <string.h>

gfSceneManager* g_gfSceneManager;

static inline bool isModuleRequested(const char* name) {
    gfSceneManager* mgr = g_gfSceneManager;
    for (int i = 0; i < 11; i++) {
        if (mgr->m_loadModules[i].m_name != NULL && mgr->m_loadModules[i].m_state == 3 && strcmp(mgr->m_loadModules[i].m_name, name) == 0) {
            return true;
        }
    }
    return false;
}

static inline void addModuleRequest(const char* name, const char* sceneName, bool flag) {
    gfSceneManager* mgr = g_gfSceneManager;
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

gfSceneManager::gfSceneManager() :
    m_prevScene(NULL),
    m_currentScene(NULL),
    m_nextScene(NULL),
    m_prevSequence(NULL),
    m_currentSequence(NULL),
    m_nextSequence(NULL),
    m_sceneCount(0),
    m_sequenceCount(0),
    m_flag278_7(true),
    m_isSceneStarted(false),
    m_startedScene(NULL),
    m_memoryLayout(0),
    unk1(0),
    processStep(0),
    unk28C(0),
    m_loadModuleStep(0),
    unk31C(0) {
    for (int i = 0; i < 100; i++) {
        m_scenes[i] = NULL;
    }
    for (int i = 0; i < 50; i++) {
        m_sequences[i] = NULL;
    }
}

gfSceneManager* gfSceneManager::create() {
    if (g_gfSceneManager == NULL) {
        g_gfSceneManager = new (Heaps::SystemFW) gfSceneManager();
    }
    return g_gfSceneManager;
}

gfSceneManager* gfSceneManager::getInstance() {
    return g_gfSceneManager;
}

void gfSceneManager::changeNextScene() {
    m_prevScene = m_currentScene;
    m_currentScene = NULL;
    while (true) {
        m_currentSequence->setNext();
        if (unk28C != 3) {
            break;
        }
        // BYTES: the next sequence name is read before the null check (argument evaluation order; as so_collision_hit_group).
        const char* nextName = m_nextSequence->m_sequenceName;
        OSReport("%s -> %s\n", m_currentSequence != NULL ? m_currentSequence->m_sequenceName : "start", nextName);
        m_currentSequence->exit();
        gfSequence* nextSequence = m_nextSequence;
        m_nextSequence = NULL;
        m_prevSequence = m_currentSequence;
        m_currentSequence = nextSequence;
        unk28C = 0;
        nextSequence->start();
        unk28C = 1;
    }
    // BYTES: the next scene name is read before the null check (argument evaluation order; as so_collision_hit_group).
    const char* nextName = m_nextScene->m_sceneName;
    OSReport("%s -> %s\n", m_prevScene != NULL ? m_prevScene->m_sceneName : "start", nextName);
    processStep = 0;
    m_currentScene = m_nextScene;
    m_nextScene = NULL;
    m_currentScene->setModule();
}
