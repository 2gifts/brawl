#define GR_GROUND_SET_MDL_INDEX // BYTES: Ground::setMdlIndex comes first in this unit (gr/ground.h)
#include <ft/ft_manager.h>
#include <mt/mt_vector.h>
#include <memory.h>
#include <string.h>

#include <st_plankton/gr_plankton.h>

grPlankton::grPlankton(const char* taskName) : grYakumono(taskName) {
    m_state = 0;
    m_timer = 0.0f;
    setupMelee();
}

grPlankton::~grPlankton() {
}

grPlanktonBg* grPlanktonBg::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grPlanktonBg* ground = new (Heaps::StageInstance) grPlanktonBg(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grPlanktonBg::grPlanktonBg(const char* taskName) : grPlankton(taskName) {
    m_posLimit = NULL;
    m_posSuimen = NULL;
    m_stateWater = NULL;
}

grPlanktonBg::~grPlanktonBg() {
    clearListAll(&m_list);
}

void grPlanktonBg::processAnim() {
    Ground::processAnim();
    if (m_posLimit != NULL) {
        getNodePosition(&m_posLimit[0], 0, "FrameLocA");
        getNodePosition(&m_posLimit[1], 0, "FrameLocB");
    }
    if (m_posSuimen != NULL) {
        getNodePosition(&m_posSuimen[0], 0, "suimen01");
        getNodePosition(&m_posSuimen[1], 0, "suimen02");
    }
}

void grPlanktonBg::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    if (m_isUpdate) {
        updateArea(deltaFrame);
    }
}

// HYPOTHESIS: the overload of ftManager::enumIncludeEntryId that lists the fighters inside a rectangle with their places (the
// headers only know the one that takes an entry id; this is the same symbol of sora_melee).
extern "C" int enumIncludeEntryId__9ftManagerCFPfPiP5Vec3fi(const ftManager* manager, Rect2D* area, int* ids, Vec3f* positions, int unk);

static inline void setRect(Rect2D& r, float x, float y, float w, float h) {
    float hw = 0.5f * w; float hh = 0.5f * h; r.m_left = x - hw; r.m_right = x + hw; r.m_up = y + hh; r.m_down = y - hh;
}
// Fighters that are in the water make a ripple (the first time) and are remembered for five frames.
void grPlanktonBg::updateArea(float deltaFrame) {
    clearList1(0.0f, &m_list);
    subCountList(deltaFrame, &m_list);
    if (*m_stateWater == 0) {
        int ids[9];
        Vec3f positions[9];
        memset(ids, 0, sizeof(ids));
        memset(positions, 0, sizeof(positions));
        float x = 0.0f;
        float width = m_posLimit[1].m_x - m_posLimit[0].m_x;
        float margin = 32.0f * (width / 128.0f);
        width += 2.0f * margin;
        float height = m_posSuimen[0].m_y - m_posSuimen[1].m_y;
        Rect2D area;
        setRect(area, x, m_posSuimen[0].m_y - height * 0.5f, width, height);
        int found = enumIncludeEntryId__9ftManagerCFPfPiP5Vec3fi(g_ftManager, &area, ids, positions, 1);
        if (found > 0) {
            s32 count = found;
            for (int i = 0; i != count; i++) {
                if (isNodeAlready(&m_list, ids[i]) == 1) {
                    grPlanktonListNode* node = getListNode(&m_list, ids[i]);
                    if (node != NULL) {
                        node->m_count = 5.0f;
                    }
                } else if (positions[i].m_z >= -1.0f && positions[i].m_z <= 1.0f) {
                    grPlanktonListNode* node = new (Heaps::StageInstance) grPlanktonListNode;
                    if (node != NULL) {
                        node->m_id = ids[i];
                        node->m_count = 5.0f;
                        m_list.Insert(m_list.GetEndIter(), node);
                        stPlankton* stage = static_cast<stPlankton*>(g_Stage);
                        if (stage == NULL) {
                            break;
                        }
                        stage->makeWave(positions[i].m_x);
                        stage->playSEWater(positions[i].m_x);
                    }
                }
            }
        }
    }
}

bool grPlanktonBg::isNodeAlready(grPlanktonList* list, int id) {
    return getListNode(list, id) != NULL;
}

static inline void countDown(grPlanktonList::Iterator it, float deltaFrame) {
    float previous = it->m_count;
    it->m_count = previous - deltaFrame;
    if (previous - deltaFrame < 0.0f) {
        it->m_count = 0.0f;
    }
}
void grPlanktonBg::subCountList(float deltaFrame, grPlanktonList* list) {
    if (list == NULL) {
        return;
    }
    u32 size = list->GetSize();
    grPlanktonList::Iterator it = list->GetBeginIter();
    for (u32 i = 0; i != size; i++) {
        countDown(it, deltaFrame);
        ++it;
    }
}

void grPlanktonBg::clearList(grPlanktonList* list, int id) {
    if (list != NULL) {
        grPlanktonListNode* node = getListNode(list, id);
        if (node != NULL) {
            list->Erase(node);
            delete node;
        }
    }
}

// Forgets the fighters whose counter is "count" (zero: the counter ran down).
void grPlanktonBg::clearList1(float count, grPlanktonList* list) {
    if (list != NULL) {
        grPlanktonListNode* node;
        u8 index = 0;
        u8 size = list->GetSize();
        while (index != size) {
            node = getListNode1(list, index);
            if (node == NULL) {
                break;
            }
            if (node->m_count == count) {
                list->Erase(node);
                delete node;
                index = 0;
                size = list->GetSize();
            } else {
                index++;
            }
        }
    }
}

void grPlanktonBg::clearListAll(grPlanktonList* list) {
    if (list != NULL) {
        for (u32 i = 0, count = list->GetSize(); i != count; i++) {
            grPlanktonListNode* node = &list->GetFront();
            list->Erase(list->GetBeginIter());
            delete node;
        }
    }
}

grPlanktonListNode* grPlanktonBg::getListNode(grPlanktonList* list, int id) {
    if (list == NULL) {
        return NULL;
    }
    u32 size = list->GetSize();
    grPlanktonList::Iterator it = list->GetBeginIter();
    for (u32 i = 0; i != size; i++, ++it) {
        if (it->m_id == id) {
            return &*it;
        }
    }
    return NULL;
}

grPlanktonListNode* grPlanktonBg::getListNode1(grPlanktonList* list, u8 index) {
    if (list == NULL) {
        return NULL;
    }
    u32 size = list->GetSize();
    grPlanktonList::Iterator it = list->GetBeginIter();
    u8 i = 0;
    for (u32 j = 0; j != size; j++) {
        if (i == index) {
            return &*it;
        }
        ++it;
        i++;
    }
    return NULL;
}
