#define SO_COLLISION_SEARCH_PART_CLASS
#define MT_VEC3F_IMPLICIT_ASSIGN // the search offset copies move the components as words
#define MT_VEC3F_SCALE_XY_IN_PLACE
#include <so/collision/so_collision_search_part.h>
#include <so/collision/so_collision_shield_part.h>
#include <revolution/gx.h>
#include <types.h>

soCollisionSearchPart::soCollisionSearchPart(soCollision::Category category) : m_status(0), m_targets(6, 0) {
    {
        clTarget& target = m_targets.at(0);
        target.m_0 = 0x20;
    }
    {
        clTarget& target = m_targets.at(1);
        target.m_0 = 1 << category;
    }
}

soCollisionSearchPart::~soCollisionSearchPart() { }

void soCollisionSearchPart::reset() {
    m_status = 0;
}

void soCollisionSearchPart::set(const soCollisionSearchData* data, newCollision* collision) {
    m_data = *data;
    m_status = 1;
    {
        clTarget& target = m_targets.at(0);
        target.m_4 = m_data.m_unk10a;
    }
    {
        clTarget& target = m_targets.at(1);
        target.m_4 = m_data.m_unk10b;
    }
    {
        clTarget& target = m_targets.at(2);
        target.m_4 = m_data.m_unk10c;
    }
    {
        clTarget& target = m_targets.at(3);
        target.m_4 = m_data.m_unk14a;
    }
    {
        clTarget& target = m_targets.at(4);
        target.m_4 = m_data.m_unk14b;
    }
    collision->m_targets = &m_targets;
}

bool soCollisionSearchPart::update(float scale, soModelModule* modelModule, newCollision* collision, Vec3f* startPos, Vec3f* endPos) {
    if (m_status != 0) {
        float size = m_data.m_size;
        if (!m_data.m_unk14e && !m_data.m_unk14c) {
            size *= scale;
        }
        if (startPos != NULL) {
            soCollisionUtil::updateCollision(collision, m_data.m_unk14e, m_status == 1, startPos, endPos, size);
        } else {
            Vec3f offset = m_data.m_offset;
            if (!m_data.m_unk14e && !m_data.m_unk14c) {
                Vec3fScale(&offset, &offset, scale);
            }
            soCollisionUtil::updateCollision(modelModule, collision, m_data.m_unk14e, m_status == 1, m_data.m_node, &offset, NULL, 0,
                                             true, size, 1.0f);
        }
        collision->m_isActive = true;
        m_status = 2;
        return true;
    }
    return false;
}

void soCollisionSearchPart::initPos(float scale, soModelModule* modelModule, newCollision* collision) {
    if (m_status != 0) {
        soCollisionUtil::initCollisionPos(modelModule, collision, m_status == 1, m_data.m_unk14e, m_data.m_node, &m_data.m_offset, m_data.m_size,
                    !m_data.m_unk14c ? scale : 1.0f);
    }
}

void soCollisionSearchPart::debugDisplay(nw4r::math::_MTX34* view, newCollision* collision) {
    if (m_status != 1) {
        GXColor color0 = {0xFF, 0xFF, 0xFF, 0x80};
        GXColor color1 = {0x40, 0x40, 0x40, 0x80};
        collision->display(view, &color0, &color1);
    }
}
