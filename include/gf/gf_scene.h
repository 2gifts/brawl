#pragma once

// Supersedes include/lib/BrawlHeaders/Brawl/Include/gf/gf_scene.h (shadows it via -I include).
// Adds registScene, registSequence, searchSequence and the gfSequence constructor, which the BrawlHeaders submodule lacks. Keep in sync.

#include <StaticAssert.h>
#include <types.h>

class gfScene {
public:
    const char* m_sceneName;
    virtual void start() = 0;
    virtual s32 process() = 0;
    virtual s32 exit() = 0;
    virtual void setModule() { }

    bool setLoadModule(const char* name, bool p2);

    gfScene(const char* name) : m_sceneName(name) { }
};
static_assert(sizeof(gfScene) == 8, "Class is wrong size!");

class gfSequence {
public:
    const char* m_sequenceName;
#ifdef GF_SEQUENCE_PURE_VIRTUALS
    // BYTES: the sora_scene sequence units each carry a weak 0x14-byte gfSequence vtable with null slots
    // (visible as a hole in every unit but the first), so the base's virtuals are pure in the original.
    virtual void start() = 0;
    virtual void setNext() = 0;
    virtual void exit() = 0;
#else
    virtual void start();
    virtual void setNext();
    virtual void exit();
#endif

    gfSequence(const char* name) : m_sequenceName(name) { }
};
static_assert(sizeof(gfSequence) == 8, "Class is wrong size!");

class gfSceneManager {
public:
    gfScene* m_prevScene;
    gfScene* m_currentScene;
    gfScene* m_nextScene;
    gfSequence* m_prevSequence;
    gfSequence* m_currentSequence;
    gfSequence* m_nextSequence;
    gfScene* m_scenes[100];
    gfSequence* m_sequences[50];
    int m_sceneCount;
    int m_sequenceCount;
    union {
        char _spacer3[8];
        struct {
            u8 m_flag278_7 : 1;
            // HYPOTHESIS: set by process once the current scene has started, cleared by postProcess.
            u8 m_isSceneStarted : 1;
            u8 m_flag278_rest : 6;
            u8 _279[3];
            // HYPOTHESIS: the scene whose modules postProcess unloads.
            gfScene* m_startedScene; // 0x27C
        };
    };
    int m_memoryLayout; // 0x280
    int unk1;
    int processStep;
    s32 unk28C;
    // HYPOTHESIS: pending module-load requests (name, scene name, flag, state).
    struct LoadModuleEntry {
        const char* m_name;      // 0x00
        const char* m_sceneName; // 0x04
        bool m_flag;             // 0x08
        u8 m_state;              // 0x09
    };
    LoadModuleEntry m_loadModules[11];
    union {
        char _spacer4[8];
        struct {
            s32 m_loadModuleStep; // 0x314
            s32 m_loadModuleIndex; // 0x318
        };
    };
    s32 unk31C;

    void changeNextScene();
    // HYPOTHESIS: returns the entry index, or -1 when the table is full.
    s32 setLoadModuleName(const char* moduleName, const char* sceneName, bool flag, bool request);
    // HYPOTHESIS: returns true while a module is still loading.
    bool loadModule();
    s32 process();
    s32 postProcess();
    // HYPOTHESIS: p2 is a 32-bit payload; its semantic type is unknown.
    void startSequence(const char* name, int p2);
    void setNextScene(const char* name, int memoryLayout);
    void setNextSequence(const char* name, int p2);
    s32 registScene(gfScene* scene);
    s32 registSequence(gfSequence* sequence);
    gfScene* searchScene(const char* sceneName);
    gfSequence* searchSequence(const char* sequenceName);
    gfSceneManager();
    static gfSceneManager* create();
    static gfSceneManager* getInstance();
};
static_assert(sizeof(gfSceneManager) == 800, "Class is wrong size!");
