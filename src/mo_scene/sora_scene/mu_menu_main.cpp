#define MU_MENU_MAIN_FULL
#include <cm/cm_camera_controller.h>
#include <gf/gf_application.h>
#include <gf/gf_archive.h>
#include <gf/gf_display.h>
#include <gf/gf_heap_manager.h>
#include <gf/gf_keep_fb.h>
#include <gf/gf_scene.h>
#include <gf/gf_task.h>
#include <gm/gm_global.h>
#include <gm/gm_syssave_task.h>
#include <mu/menu.h>
#include <mu/mu_menu_main.h>
#include <mu/mu_object.h>
#include <mu/mu_proc_menu.h>
#include <mu/mu_rule.h>
#include <nw4r/g3d/g3d_obj.h>
#include <snd/snd_system.h>
#include <sr/sr_common.h>
#include <types.h>

// HYPOTHESIS: module data of the scene: the global the scene was started with, a value the scene copies in start, and the table
// of the starting values of the menus (two bytes for each code of the menu).
static GameGlobal* s_global;
extern int lbl_1_bss_1C;
extern "C" void fn_1_3AC0();
static const u8 s_startTable[0x60] = { 0 };

static inline int getStartValue(int code) {
    return s_startTable[code * 2];
}

muMenuMain::muMenuMain() : muMenu("sora_menu_main") {
    m_unkAC0 = 0;
    m_unkAC4 = 0;
}

muMenuMain* muMenuMain::create() {
    muMenuMain* scene = new (Heaps::GlobalMode) muMenuMain();
    scene->init();
    return scene;
}

void muMenuMain::init() { }

// HYPOTHESIS: the music each exit code stops before the next scene (1 cuts it, 2 fades it out).
extern const u8 lbl_1_rodata_86C[];

void muMenuMain::exitScene(int code) {
    switch (lbl_1_rodata_86C[code]) {
    case 0:
        break;
    case 1:
        g_sndSystem->stopBGM(0);
        break;
    case 2:
        g_sndSystem->stopBGM(0x1E);
        break;
    }
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    a = m_color.a;
    b = m_color.b;
    g = m_color.g;
    r = m_color.r;
    gfFrameBuffer* buffer = gfFrameBuffer::getInstance();
    buffer->m_clearColor.r = r;
    buffer->m_clearColor.g = g;
    buffer->m_clearColor.b = b;
    buffer->m_clearColor.a = a;
    gfSceneManager* manager = gfSceneManager::getInstance();
    manager->unk1 = code;
    manager->processStep = 2;
    g_gfApplication->unkD0.startKeepScreen();
}

s32 muMenuMain::exit() {
    if (m_taskA != NULL) {
        m_taskA->exit();
        m_taskA = NULL;
    }
    m_taskB->exit();
    m_taskB = NULL;
    m_taskC->exit();
    m_taskC = NULL;
    for (u32 i = 0; i < 0x1D; i++) {
        delete m_procs[i];
        m_procs[i] = NULL;
    }
    for (u32 i = 0; i < 0x1E; i++) {
        m_models[i]->Destroy();
        m_models[i] = NULL;
    }
    for (u32 i = 0; i < 0xD6; i++) {
        delete m_objects[i];
        m_objects[i] = NULL;
    }
    delete m_archiveA4;
    delete m_archiveA8;
    if (m_ruleTask != NULL) {
        m_ruleTask->removeObj();
        m_ruleTask->exit();
        m_ruleTask = NULL;
    }
    return 0;
}

void muMenuMain::start() {
    gfSceneManager::getInstance();
    m_padLock = 5;
    s_global = g_GameGlobal;
    muMenu::start();
    m_exitCode = 0x2A;
    m_camera = CameraController::getInstance();
    m_taskA = NULL;
    m_ruleTask = NULL;
    m_unkAC8 = 0;
    m_archiveA4 = new (Heaps::MenuInstance) gfArchive();
    m_archiveA8 = new (Heaps::MenuInstance) gfArchive();
    fn_1_3AC0();
    m_unkAC0 = lbl_1_bss_1C;
    muMenu::loadMenuSound();
    int layout = gfSceneManager::getInstance()->m_memoryLayout;
    m_startCode = layout;
    m_unk3D0 = getStartValue(layout);
    m_unk3D4 = 0x22;
    if (layout == 0) {
        m_unk3DC = 1;
    } else {
        m_unk3DC = 0;
    }
    switch (m_startCode) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
    case 0xF: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
    case 0x16:
    case 0x18: case 0x19: case 0x1A: case 0x1B:
    case 0x1D: case 0x1E: case 0x1F:
    case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E:
        gmSysSaveTask::create(0x2E);
        break;
    }
}
