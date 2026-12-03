#include <mt/mt_matrix.h>
#include <revolution/GX/GXTypes.h>
#include <snd/snd_system.h>
#include <sora_adv_stage/gr_adventure_mine.h>

extern "C" const char lbl_40_data_6380[];

grAdventureMine* grAdventureMine::create(int mdlIndex, const char* taskName) {
    grAdventureMine* mine = new (Heaps::StageInstance) grAdventureMine(taskName);
    if (mine != NULL) {
        mine->setMdlIndex(mdlIndex);
    }
    return mine;
}

void grAdventureMine::processUpdate() {
    if (m_isUpdate) {
        grGimmick::processUpdate();
    }
}

grAdventureMine::~grAdventureMine() { }

void grAdventureMine::update(float deltaFrame) {
    grGimmick::updateCallback(0);
    m_isUpdate = false;
}

void grAdventureMine::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmickBlock::startup(data, unk1 | 0x108, layerType);
    setCalcuCallbackRoot(8);
    setSoundEffect(0, 0x2279, Vec2f(0.0f, 0.0f));
    setEffect(0, 0x1030022, lbl_40_data_6380, Vec2f(0.0f, 0.0f), 1.0f);
    grGimmick::changeNodeAnim(0, 0);
}

void grAdventureMine::callBreak() {
    Matrix matrix(true);
    getMatrix(&matrix);
    Vec3f pos = matrix.getTranslation();
    startGimmickSE(0);
    startGimmickEffect(0);
}

// MATCH-ONLY: the zero lookup statics of the material functions are in .data.
#pragma explicit_zero_data on

void grAdventureMine::callWarning() {
    if (!m_isWarning) {
        GXColor tevColor = {0xFF, 0x38, 0x7C, 0xFF};
        GXColor color = {0xFF, 0x29, 0x5E, 0xFF};
        {
            static u32 s_tevId = 1;
            static u32 s_tevModel = 0;
            setMaterialTevColor(&s_tevId, "MineBody01", reinterpret_cast<u32*>(&tevColor), &s_tevModel);
        }
        {
            static u32 s_colorId = 0;
            static u32 s_colorModel = 0;
            setMaterialColor(&s_colorId, "MineGliw01", reinterpret_cast<u32*>(&color), &s_colorModel);
        }
        g_sndSystem->playSE(static_cast<SndID>(0x2278), -1, 0, 0, -1);
        m_isWarning = true;
    }
}

void grAdventureMine::callCancelWarning() {
    if (m_isWarning == 1) {
        GXColor tevColor = {0xAC, 0xFF, 0x3B, 0xFF};
        GXColor color = {0x7E, 0xFF, 0x28, 0xFF};
        {
            static u32 s_tevId = 1;
            static u32 s_tevModel = 0;
            setMaterialTevColor(&s_tevId, "MineBody01", reinterpret_cast<u32*>(&tevColor), &s_tevModel);
        }
        {
            static u32 s_colorId = 0;
            static u32 s_colorModel = 0;
            setMaterialColor(&s_colorId, "MineGliw01", reinterpret_cast<u32*>(&color), &s_colorModel);
        }
        m_isWarning = false;
    }
}
