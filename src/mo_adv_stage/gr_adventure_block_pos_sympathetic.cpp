#define MT_VEC3F_MUL_INLINE // BYTES: Vec3f operator* is inline in this unit
#define MT_VEC3F_OPERATOR_SUB_FRESH_REGS // BYTES: operator- of the clipping sphere takes its own fresh registers
#define MT_VEC3F_OPERATOR_MUL_FRESH_REGS // BYTES: operator* of the clipping sphere takes its own fresh registers
#include <mt/mt_vector.h>
#include <sora_adv_stage/gr_adventure_block_sympathetic_manager.h>
#include <sora_adv_stage/gr_adventure_gimmick_id.h>
#include <sora_adv_stage/gr_gimmick_block_sympathetic.h>
#include <st/st_trigger.h>
#include <cm/cm_camera_controller.h>
#include <gf/gf_archive.h>
#include <gf/gf_camera.h>
#include <gf/gf_camera_controller.h>
#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_data.h>
#include <nw4r/g3d/g3d_resmdl.h>
#include <st/stage.h>

grAdventureBlockSympatheticManager* grAdventureBlockSympatheticManager::create(s16 mdlIndex, const char* taskName) {
    grAdventureBlockSympatheticManager* gimmick = new (Heaps::StageInstance) grAdventureBlockSympatheticManager(taskName);
    gimmick->setMdlIndex(mdlIndex);
    return gimmick;
}

// One block per model node but the root: each block is attached under the group, numbered from 1, given the group's
// gimmick record and collision, and appended to the group's list.
// MATCH-ONLY: the loop sits in a file-level inline helper because, written as the member body itself, MWCC numbers the
// saved registers differently (this, archive and the block swap r25-r27); createBlock is a one-call wrapper of it.
static inline void createBlocks(grAdventureBlockSympatheticManager* manager, gfArchive* archive) {
    nw4r::g3d::ResMdl resMdl = manager->m_sceneModels[0]->m_resMdl;
    grGimmickBlockSympathetic* block;
    u32 i;
    u32 blockNum = resMdl.GetResNodeNumEntries() - 1;
    i = 0;
    while (i < blockNum) {
        block = grGimmickBlockSympathetic::create(manager->m_data->unk29, "grGimmickBlockSympathetic");
        block->m_connectedTask = manager;
        gfTask* last = manager->m_attachedTask;
        if (last == NULL) {
            manager->m_attachedTask = block;
        } else {
            while (last->m_nextTask != NULL) {
                last = last->m_nextTask;
            }
            last->m_nextTask = block;
        }
        block->setGimmickData(manager->m_data);
        block->unk150 = i + 1;
        block->startup(archive, 0, static_cast<gfSceneRoot::LayerType>(0));
        if (manager->m_data->unk2D != 0xFF) {
            grCollData* collData = new (Heaps::StageInstance) grCollData;
            g_Stage->testCollDataInit(archive, collData, manager->m_data->unk2D);
            grCollision::create(g_Stage, collData, block, 1);
            delete collData;
        }
        if (manager->m_head == NULL) {
            grAdventureBlockSympatheticManager::Node* node = new (Heaps::StageInstance) grAdventureBlockSympatheticManager::Node;
            manager->m_cursor = node;
            manager->m_tail = node;
            manager->m_head = node;
            node->m_block = block;
        } else {
            grAdventureBlockSympatheticManager::Node* node = new (Heaps::StageInstance) grAdventureBlockSympatheticManager::Node;
            manager->m_tail->m_next = node;
            manager->m_tail->m_next->m_block = block;
            manager->m_tail->m_next->m_prev = manager->m_tail;
            manager->m_tail = manager->m_tail->m_next;
        }
        manager->m_count++;
        i++;
    }
}

void grAdventureBlockSympatheticManager::createBlock(gfArchive* archive) {
    createBlocks(this, archive);
}

void grAdventureBlockSympatheticManager::startup(gfArchive* data, u32 unk1, gfSceneRoot::LayerType layerType) {
    grGimmick::startup(data, unk1, layerType);
    m_data = static_cast<Data*>(m_gimmickData);
    createBlock(data);

    grGimmickBlockSympathetic* block;
    u32 count;
    u32 i = 0;
    nw4r::g3d::ResMdl mdl = m_sceneModels[0]->m_resMdl;
    Node* head = m_head;
    count = m_count;
    m_cursor = head;
    for (; i < count; i++) {
        block = m_cursor->m_block;
        nw4r::g3d::ResNode node = mdl.GetResNode(static_cast<int>(block->unk150));
        Vec3f pos;
        pos.m_x = node->m_translation.m_x;
        pos.m_y = node->m_translation.m_y;
        pos.m_z = node->m_translation.m_z;
        float radius = m_data->unk44;
        u8 kind = m_data->unk40;
        block->setPos(&pos);
        block->updateCallback(0);
        block->updateG3dProcCalcWorld();
        Vec2f xy;
        xy.m_x = pos.m_x;
        xy.m_y = pos.m_y;
        block->m_hitCircle = addHitCircle(&xy, kind, 1, radius);
        m_cursor = m_cursor->m_next;
    }
    if (m_data->unk48.m_triggerId != 0) {
        g_stTriggerMng->createTrigger(Gimmick::Area_None, &m_data->unk48);
    }
    createInvalidCameraClippingSphere();
}

void grAdventureBlockSympatheticManager::setInitializeFlag() {
    if (m_data->unk48.m_triggerId != 0 && g_stTriggerMng->getTriggerFlag(&m_data->unk48, true) == true) {
        u32 count = m_count;
        m_cursor = m_head;
        for (u32 i = 0; i < count; i++) {
            m_cursor->m_block->setValid(0);
            m_cursor = m_cursor->m_next;
        }
    }
}

void grAdventureBlockSympatheticManager::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
}

void grAdventureBlockSympatheticManager::notifyHitCircle(void* circle) {
    u32 count = m_count;
    m_cursor = m_head;
    for (u32 i = 0; i < count; i++) {
        grGimmickBlockSympathetic* block = m_cursor->m_block;
        if (circle == block->m_hitCircle) {
            block->requestBreak();
            enableHitCircle(0, 1, circle);
            break;
        }
        m_cursor = m_cursor->m_next;
    }
}

// Out of the camera's view the blocks turn transparent (setting kept in m_transparencySettings); back in view they turn
// opaque again.
void grAdventureBlockSympatheticManager::invalidatedByCameraClipping() {
    gfCameraController* controller = CameraController::getInstance()->m_currentController;
    if (controller != NULL && controller->getCameraManager() != NULL) {
        float x, y, z, radius;
        radius = unkF8;
        z = m_clipSphereCenter.m_z;
        y = m_clipSphereCenter.m_y;
        x = m_clipSphereCenter.m_x;
        gfCamera::ClipSphere sphere;
        sphere.center.m_x = x;
        sphere.center.m_y = y;
        sphere.center.m_z = z;
        sphere.radius = radius;
        if (!controller->getCameraManager()->getCamera(0)->isClipIn(&sphere)) {
            if (getTransparencyFlag()) {
                u32 count = m_count;
                m_cursor = m_head;
                for (u32 i = 0; i < count; i++) {
                    m_cursor->m_block->setTransparency(0, m_transparencySettings);
                    m_cursor = m_cursor->m_next;
                }
                setTransparencyFlag(0);
            }
        } else if (!getTransparencyFlag()) {
            u32 count = m_count;
            m_cursor = m_head;
            for (u32 i = 0; i < count; i++) {
                m_cursor->m_block->setTransparency(1, m_transparencySettings);
                m_cursor = m_cursor->m_next;
            }
            setTransparencyFlag(1);
        }
    }
}

// BYTES: Vec3f::length, inline in this unit (the same form as in gr_adventure_block_mng.cpp)
static inline float blockSympatheticLength(Vec3f& v) {
    float lengthSquared = v.m_x * v.m_x + v.m_y * v.m_y + v.m_z * v.m_z;
    // MATCH-ONLY: retain the original fabs double temporary and frsp at conversion
    double absolute = __fabs(lengthSquared);
    float magnitude = absolute;
    if (magnitude <= 1.17549435e-38f) {
        return 0.0f;
    }
    return lengthSquared * rsqrtf(lengthSquared);
}

// The sphere that covers all blocks of the group: the group is no longer clipped by the camera while it is inside.
void grAdventureBlockSympatheticManager::createInvalidCameraClippingSphere() {
    u32 count = m_count;
    m_cursor = m_head;
    Vec3f max(0.0f, 0.0f, 0.0f);
    Vec3f min(0.0f, 0.0f, 0.0f);
    for (u32 i = 0; i < count; i++) {
        Vec3f pos = m_cursor->m_block->getPos();
        if (i == 0) {
            max.m_x = pos.m_x;
            max.m_y = pos.m_y;
            min.m_x = pos.m_x;
            min.m_y = pos.m_y;
        } else {
            if (pos.m_x > max.m_x) {
                max.m_x = pos.m_x;
            }
            if (pos.m_y > max.m_y) {
                max.m_y = pos.m_y;
            }
            if (pos.m_x < min.m_x) {
                min.m_x = pos.m_x;
            }
            if (pos.m_y < min.m_y) {
                min.m_y = pos.m_y;
            }
        }
        m_cursor = m_cursor->m_next;
    }
    Vec3f center(0.0f, 0.0f, 0.0f);
    Vec3f diff = max - min;
    float radius = 0.5f * blockSympatheticLength(diff);
    diff.normalize();
    center = min + diff * radius;
    m_clipSphereCenter = center;
    unkF8 = 50.0f + radius;
}

grAdventureBlockSympatheticManager::~grAdventureBlockSympatheticManager() {
    u32 i;
    u32 count = m_count;
    m_cursor = m_head;
    for (i = 0; i < count; i++) {
        delete m_cursor->m_block;
        m_cursor->m_block = NULL;
        m_cursor = m_cursor->m_next;
    }
    count = m_count;
    m_cursor = m_head;
    for (i = 0; i < count; i++) {
        Node* node = m_cursor;
        m_cursor = node->m_next;
        delete node;
    }
    m_head = NULL;
    m_tail = NULL;
    m_cursor = NULL;
    m_count = 0;
}

grGimmickBlockSympathetic::~grGimmickBlockSympathetic() { }
