#include <gf/gf_module.h>
#include <gf/gf_scene.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_memory_pool.h>
#include <types.h>

s32 gfSceneManager::setLoadModuleName(const char* moduleName, const char* sceneName, bool flag, bool request) {
    for (s32 i = 0; i < 11; i++) {
        if (m_loadModules[i].m_name == NULL) {
            m_loadModules[i].m_name = moduleName;
            m_loadModules[i].m_sceneName = sceneName;
            m_loadModules[i].m_flag = flag;
            if (request == true) {
                m_loadModules[i].m_state = 1;
            } else {
                m_loadModules[i].m_state = 2;
            }
            return i;
        }
    }
    return -1;
}

bool gfSceneManager::loadModule() {
    bool loading = false;
    switch (m_loadModuleStep) {
    case 0:
        for (s32 i = 0; i < 11; i++) {
            if (m_loadModules[i].m_name != NULL && m_loadModules[i].m_state == 1) {
                m_loadModuleIndex = i;
                if (m_loadModules[m_loadModuleIndex].m_flag) {
                    gfModuleManager::LoadRequestResult result;
                    g_gfModuleManager->setTempolaryLoadHeap(Heaps::Network);
                    gfModuleManager::loadModuleRequest(&result, g_gfModuleManager, m_loadModules[m_loadModuleIndex].m_name,
                                                       Heaps::OverlayCommon, true, false);
                } else {
                    gfModuleManager::LoadRequestResult result;
                    if (g_HeapInfos[Heaps::MenuInstance].m_name != NULL) {
                        g_gfModuleManager->setTempolaryLoadHeap(Heaps::MenuInstance);
                    } else {
                        g_gfModuleManager->setTempolaryLoadHeap(Heaps::InfoInstance);
                    }
                    gfModuleManager::loadModuleRequest(&result, g_gfModuleManager, m_loadModules[m_loadModuleIndex].m_name,
                                                       Heaps::OverlayMenu, true, false);
                }
                m_loadModuleStep = 1;
                loading = true;
                break;
            }
        }
        break;
    case 1:
        if (g_gfModuleManager->isLoaded(m_loadModules[m_loadModuleIndex].m_name) == true) {
            m_loadModules[m_loadModuleIndex].m_state = 2;
            m_loadModuleStep = 0;
        }
        loading = true;
        break;
    }
    return loading;
}
