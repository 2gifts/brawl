// BYTES: the original colours the paired singles of getPosPellet's `end - start` and `start + dir` with every half in its
// own register variable.
#define MT_VEC3F_SUB_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS
#define MT_VEC3F_ADD_FRESH_REGS_OPERAND_ORDER
#include <cl/cl_inline.h>
#include <gr/gr_calc_world_callback.h>
#include <memory.h>
#include <types.h>

#include <st_earth/gr_earth.h>

grEarthStump* grEarthStump::create(int mdlIndex, const char* tgtNodeName, const char* taskName) {
    grEarthStump* ground = new (Heaps::StageInstance) grEarthStump(taskName);
    if (ground != NULL) {
        ground->setMdlIndex(mdlIndex);
        ground->setTgtNode(tgtNodeName);
    }
    return ground;
}

grEarthStump::~grEarthStump() {
}

// The places of the nodes of the stump are given to the stage (the pellets that fall on the stump use them).
void grEarthStump::processAnim() {
    Ground::processAnim();
    if (m_posGimmickWork != NULL) {
        getNodePosition(&m_posGimmickWork[2], 0, 1);
        m_posGimmickWork[2].m_x += 15.0f;
        getNodePosition(&m_posGimmickWork[1], 0, 2);
        getNodePosition(&m_posGimmickWork[0], 0, 3);
    }
}

void grEarthStump::update(float deltaFrame) {
    grGimmick::update(deltaFrame);
    updateJoint(deltaFrame);
    updatePellet(deltaFrame);
}

// The joint of the collision that belongs to the stump is looked for once.
static inline u16 jointNumL(grCollision* c) { return c->m_jointLen; }
void grEarthStump::updateJoint(float deltaFrame) {
    if (m_joint == NULL) {
        grCollision* collision = m_collision;
        if (collision != NULL) {
            u16 count = jointNumL(collision);
            u32 index = 0;
            while (index != count) {
                grCollisionJoint* joint = collision->getJoint(index);
                if (joint == NULL) {
                    return;
                }
                if (reinterpret_cast<Ground*>(joint->m_ground) == this && joint->_0x4E == 0) {
                    u32 nodeIndex = joint->m_nodeIndex;
                    if (nodeIndex == getNodeIndex(0, "stageKirikabu")) {
                        m_joint = joint;
                        break;
                    }
                }
                index++;
            }
        }
    }
}

// The pellets that lie on the stump (the leaf 3) follow the line between the two nodes of it.
void grEarthStump::updatePellet(float deltaFrame) {
    stEarthData* data = static_cast<stEarthData*>(getStageData());
    if (data != NULL) {
        u32 i;
        u8 count = data->maxPellets;
        for (i = 0; i != count; i++) {
            if (m_pelletData[i].m_leaf == 3) {
                getPosPellet(m_pelletData[i].unk24, &m_pelletData[i].m_pos);
            }
        }
    }
}

// The place on the stump where the pellet lies: a line from the first to the second node of the stump, and the pellet is on it
// by the rate (0 - 1).
void grEarthStump::getPosPellet(float rate, Vec3f* pos) {
    if (pos != NULL) {
        pos->m_x = 0.0f;
        pos->m_y = 0.0f;
        pos->m_z = 0.0f;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        Vec3f nodes[2];
        getNodePosition(&nodes[0], 0, "taibokuPelletP1");
        getNodePosition(&nodes[1], 0, "taibokuPelletP2");
        Vec3f dir;
        dir = nodes[1] - nodes[0];
        float length = rate * clLength(dir);
        dir.normalize();
        dir.m_x *= length;
        dir.m_y *= length;
        dir.m_z *= length;
        *pos = nodes[0] + dir;
        pos->m_z = pos->m_z - 10.0f;
    }
}

void grEarthStump::setAILowPriority(u8 flag) {
    if (m_joint == NULL) {
        return;
    }
    m_joint->m_0x55_3 = flag & 1;
}

// TODO: clean up - the material is a one byte field of grCollisionLine (0x11); declare it as a u8 member of the shared
// header (as its own byte, not part of the 24 bit bitfield word) and drop this view.
struct scMaterialView {
    u8 m_unk0[0x11];
    u8 m_material : 8;
};

void grEarthStump::setCollisionAttr(u8 material) {
    if (m_joint != NULL) {
        u32 i;
        u16 count = *reinterpret_cast<u16*>(reinterpret_cast<u8*>(m_joint) + 2);
        for (i = 0; i != count; i++) {
            grCollisionLine* line = m_joint->getLine(i);
            if (line != NULL) {
                reinterpret_cast<scMaterialView*>(line)->m_material = material;
            }
        }
    }
}
