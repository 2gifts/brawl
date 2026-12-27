#include <ft/ft_manager.h>
#include <mt/mt_vector.h>
#include <revolution/OS/OSError.h>
#include <st/st_event_rule_grow_up.h>
#include <st/stage.h>
#include <types.h>

// HYPOTHESIS: three constant vectors set up in the static initializer (the scale pairs the grow-up rule switches between).
static Vec3f s_growUpScaleA(2.0f, 2.0f, 0.5f);
static Vec3f s_growUpScaleB(1.0f, 1.0f, 1.0f);
static Vec3f s_growUpScaleC(0.5f, 0.5f, 2.0f);

// What the coroutine hands out: the initial value, then one for every place it waits at.
#pragma explicit_zero_data on
static u32 s_yieldStart = 0;
#pragma explicit_zero_data reset
static u32 s_yield1 = 1;
static u32 s_yield2 = 1;
static u32 s_yield3 = 1;
static u32 s_yield4 = 1;

stEventRuleGrowUp::stEventRuleGrowUp(int param) : stEventRule(1), m_param(param), m_value(s_yieldStart), m_count(0) {
    m_value = s_yieldStart;
    m_count = 0;
    unk8 = 0;
}

stEventRuleGrowUp::~stEventRuleGrowUp() {
}

// A coroutine, called every frame: it follows the event state that the stage reports (0, 1, 2, 0...) and resizes the
// fighters of event 40 at every change. m_count is the __LINE__ of the original source that it goes on at. The messages
// are Shift-JIS ("growth starts", "second growth starts", "going back starts").
bool stEventRuleGrowUp::chechEventRule() {
    int entryId;
    switch (m_count) {
    case 0:
        m_value = s_yield1;
        m_count = 52;
        goto waitFirst;
    yieldFirst:
        if (g_Stage != NULL) {
            g_Stage->isEventEnd(0, &unk8, &unkC);
        }
        m_value = s_yield2;
        m_count = 61;
        break;
    case 52:
    case 61:
    waitFirst:
        if (unk8 == 0) {
            goto yieldFirst;
        }
        OSReport("stEventRuleGrowUp::chechEventRule() \x90\xac\x92\xb7\x8a\x4a\x8e\x6e\n");
        if (m_param == 40) {
            entryId = g_ftManager->getEntryId(0);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Status, Fighter::Scaling::Type_None);
            }
            entryId = g_ftManager->getEntryId(2);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Status, Fighter::Scaling::Type_None);
            }
            entryId = g_ftManager->getEntryId(3);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Status, Fighter::Scaling::Type_None);
            }
        }
        goto waitSecond;
    yieldSecond:
        if (g_Stage != NULL) {
            g_Stage->isEventEnd(0, &unk8, &unkC);
        }
        m_value = s_yield3;
        m_count = 79;
        break;
    case 79:
    waitSecond:
        if (unk8 == 1) {
            goto yieldSecond;
        }
        OSReport("stEventRuleGrowUp::chechEventRule() \x91\xe6\x93\xf1\x8e\x9f\x90\xac\x92\xb7\x8a\x4a\x8e\x6e\n");
        if (m_param == 40) {
            entryId = g_ftManager->getEntryId(0);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Thunder, Fighter::Scaling::Type_Big);
            }
            entryId = g_ftManager->getEntryId(2);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Kinoko, Fighter::Scaling::Type_Small);
            }
            entryId = g_ftManager->getEntryId(3);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Kinoko, Fighter::Scaling::Type_Small);
            }
        }
        if (m_param == 38) {
            entryId = g_ftManager->getEntryId(1);
            if (entryId != -1) {
                g_ftManager->setFighterOperationCpuType(entryId, 28);
            }
        }
        goto waitThird;
    yieldThird:
        if (g_Stage != NULL) {
            g_Stage->isEventEnd(0, &unk8, &unkC);
        }
        m_value = s_yield4;
        m_count = 106;
        break;
    case 106:
    waitThird:
        if (unk8 == 2) {
            goto yieldThird;
        }
        OSReport("stEventRuleGrowUp::chechEventRule() \x82\xe0\x82\xc7\x82\xc1\x82\xbf\x82\xe1\x82\xa4\x82\xe6\x8a\x4a\x8e\x6e\n");
        if (m_param == 40) {
            entryId = g_ftManager->getEntryId(0);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Kinoko, Fighter::Scaling::Type_Small);
            }
            entryId = g_ftManager->getEntryId(2);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Thunder, Fighter::Scaling::Type_Big);
            }
            entryId = g_ftManager->getEntryId(3);
            if (g_ftManager->isValidEntryId(entryId)) {
                g_ftManager->setInfiniteScaling(entryId, Fighter::Scaling::Kind_Thunder, Fighter::Scaling::Type_Big);
            }
        }
        goto waitFirst;
    }
    return false;
}
