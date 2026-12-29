#include <sora_adv_stage/gr_adventure_background.h>
#include <st/stage.h>

grAdventure2* grAdventure2::create(int mdlIndex, const char* taskName) {
    grAdventure2* ground = new (Heaps::StageInstance) grAdventure2(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
    }
    return ground;
}

grAdventure2::~grAdventure2() {
    for (u32 i = 0; i < 4; i++) {
        if (m_backGrounds[i] != NULL) {
            delete m_backGrounds[i];
            m_backGrounds[i] = NULL;
        }
    }
}

void grAdventure2::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
}

bool grAdventure2::setNode() {
    m_backGrounds[0] = new (Heaps::StageInstance) grAdventureBackGround(0, "enkei1");
    m_backGrounds[1] = new (Heaps::StageInstance) grAdventureBackGround(1, "enkei2");
    m_backGrounds[2] = new (Heaps::StageInstance) grAdventureBackGround(2, "enkei3");
    m_backGrounds[3] = new (Heaps::StageInstance) grAdventureBackGround(3, "enkei4");
    u32 modelCount = getModelCount();
    for (u32 i = 0; i < 4; i++) {
        for (u32 j = 0; j < modelCount; j++) {
            if (m_backGrounds[i]->setBackGround(m_sceneModels[j])) {
                break;
            }
        }
    }
    return true;
}

void grAdventure2::renderPre() {
    Ground::renderPre();
    float deltaFrame = g_stGameFrame.m_frameDelta;
    for (u32 i = 0; i < 4; i++) {
        if (m_backGrounds[i] != NULL) {
            m_backGrounds[i]->update(deltaFrame);
        }
    }
}
