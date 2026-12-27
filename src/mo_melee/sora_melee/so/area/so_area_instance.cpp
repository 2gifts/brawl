#define SO_AREA_INSTANCE_UNIT
#define MT_VEC2F_SET_INLINE
// The class comes before the area classes: the original writes its vtable behind their RTTI.
#include <so/area/so_area_instance.h>

#include <gf/gf_area.h>
#include <memory.h>
#include <mt/mt_coll2d.h>
#include <mt/mt_matrix.h>
#include <nw4r/math/math_arithmetic.h>
#include <so/area/so_area_module_impl.h>
#include <so/so_module_accesser.h>
#include <st/st_area_manager.h>
#include <types.h>

void getScalingFactor(const Matrix* matrix, Vec3f* scale); // main binary, name unknown

soAreaInstance::soAreaInstance() : m_data(NULL), m_area(NULL), m_enableFrame(-1), m_isEnable(0), m_isCreated(0), m_isWindSet(0), m_isCenterX0(0) { }

soAreaInstance::~soAreaInstance() {
    destroy();
}

// HYPOTHESIS: an inline helper of the original; its argument order comes from the load order in init.
static inline void setAreaTarget(soAreaInstance* self, soAreaData* data, u8 category, int targetGroup, u8 group) {
    self->m_area->m_category = category;
    int targetLocalGroup = data->m_0x8;
    self->m_area->m_group = group;
    self->m_area->m_checkTargetGroup = targetGroup;
    self->m_area->m_checkTargetLocalGroup = targetLocalGroup;
}

void soAreaInstance::init(const Vec2f& pos, u8 category, soAreaData* data, HeapType heap, gfAreaEventReciver& reciver) {
    switch (data->m_shapeType) {
    case Shape_Rectangle:
    case Shape_Rectangle_Ref_Ground_Rhombus:
    case Shape_Rectangle_Ref_Ground_Rhombus_Upper:
    case Shape_Rectangle_Ref_Ground_Rhombus_Lower:
        m_area = new (heap) gfAreaRectangle(pos, false, 1.0f, 1.0f);
        break;
    case Shape_Circle:
    case 5:
        m_area = new (heap) gfAreaCircle(pos, false, 1.0f);
        break;
    }
    setAreaTarget(this, data, category, data->m_0x4, data->m_group);
    m_area->setEventReciver(&reciver);
    m_area->m_isDrawFill = false;
    m_data = data;
    m_isCreated = true;
}

void soAreaInstance::destroy() {
    if (m_area != NULL) {
        if (m_isWindSet == true) {
            stAreaManager::getInstance()->erase(m_area->m_id);
            m_isWindSet = false;
        }
        delete m_area;
        m_area = NULL;
    }
}

void soAreaInstance::setOwnerId(int ownerId) {
    m_area->m_ownerId = ownerId;
}

void soAreaInstance::reset(soModuleAccesser* moduleAccesser) {
    Vec3f pos = moduleAccesser->getPostureModule().getPos();
    m_offsetPos.set(m_data->m_offsetPos.m_x, m_data->m_offsetPos.m_y);
    m_range.set(m_data->m_range.m_x, m_data->m_range.m_y);
    m_shapeType = m_data->m_shapeType;
    m_area->setPos(pos.m_x, pos.m_y);
    switch (m_shapeType) {
    case Shape_Rectangle:
    {
        gfAreaRectangle* area = dynamic_cast<gfAreaRectangle*>(m_area);
        if (area == NULL) {
            return;
        }
        area->setShape(m_offsetPos, m_range);
        break;
    }
    case Shape_Circle:
    {
        gfAreaCircle* area = dynamic_cast<gfAreaCircle*>(m_area);
        if (area == NULL) {
            return;
        }
        area->setShape(m_offsetPos, m_range.m_x);
        break;
    }
    }
    if (m_data->m_shapeFlag.m_mask & soAreaData::SHAPE_MASK_RESET_DISABLE) {
        m_area->m_isDrawFill = false;
        m_isEnable = false;
    } else {
        m_area->m_isDrawFill = true;
        m_isEnable = true;
    }
    m_enableFrame = -1;
}

void soAreaInstance::update(soModuleAccesser* moduleAccesser, bool isRegist) {
    if (m_enableFrame >= 0) {
        m_enableFrame--;
        if (m_enableFrame < 0) {
            m_area->m_isDrawFill = false;
            m_isEnable = false;
            m_enableFrame = -1;
            return;
        }
    }
    const u16 flags = m_data->m_shapeFlag.m_mask;
    if (!(flags & soAreaData::SHAPE_MASK_FIXED)) {
        int isFollowNode = flags & soAreaData::SHAPE_MASK_FOLLOW_NODE;
        Vec3f pos;
        if (isFollowNode) {
            pos = moduleAccesser->getModelModule().getNodeGlobalPosition(m_data->m_nodeIndex, false);
        } else {
            pos = moduleAccesser->getPostureModule().getPos();
        }
        m_area->setPos(pos.m_x, pos.m_y);
        switch (m_shapeType) {
        case Shape_Rectangle: {
            Vec2f offset(m_offsetPos.m_x, m_offsetPos.m_y);
            Vec2f range = m_range;
            if (m_isCenterX0 == true) {
                offset.m_x = 0.0f;
            } else if (flags & soAreaData::SHAPE_MASK_LR) {
                offset.m_x *= moduleAccesser->getPostureModule().getLr();
            }
            if (flags & soAreaData::SHAPE_MASK_APPLY_OFFSET_ROT) {
                if (isFollowNode) {
                    Vec3f nodeOffset(offset, 0.0f);
                    nodeOffset = moduleAccesser->getModelModule().getNodeGlobalPosition(m_data->m_nodeIndex, &nodeOffset, false, false);
                    offset.set(nodeOffset.m_x - pos.m_x, nodeOffset.m_y - pos.m_y);
                } else {
                    Vec3f rot = moduleAccesser->getPostureModule().getRot(0);
                    offset.rot(0.017453292f * rot.m_x, &offset);
                }
            }
            if (!(flags & soAreaData::SHAPE_MASK_IGNORE_SCALE)) {
                if (isFollowNode) {
                    nw4r::math::MTX34 nodeMtx;
                    Vec3f nodeScale;
                    moduleAccesser->getModelModule().getNodeGlobalMtx(m_data->m_nodeIndex, static_cast<Matrix*>(&nodeMtx), false);
                    getScalingFactor(static_cast<Matrix*>(&nodeMtx), &nodeScale);
                    if (nodeScale.m_x != 1.0f) {
                        range *= nodeScale.m_x;
                        offset *= nodeScale.m_x;
                    }
                } else {
                    float scale = moduleAccesser->getPostureModule().getScale();
                    if (scale != 1.0f) {
                        range *= scale;
                        offset *= scale;
                    }
                }
            }
            dynamic_cast<gfAreaRectangle*>(m_area)->setShape(offset, range);
            break;
        }
        case Shape_Circle: {
            Vec2f offset(m_offsetPos.m_x, m_offsetPos.m_y);
            float radius = m_range.m_x;
            if (m_isCenterX0 == true) {
                offset.m_x = 0.0f;
            } else if (flags & soAreaData::SHAPE_MASK_LR) {
                offset.m_x *= moduleAccesser->getPostureModule().getLr();
            }
            if (flags & soAreaData::SHAPE_MASK_APPLY_OFFSET_ROT) {
                if (isFollowNode) {
                    Vec3f nodeOffset(offset, 0.0f);
                    nodeOffset = moduleAccesser->getModelModule().getNodeGlobalPosition(m_data->m_nodeIndex, &nodeOffset, false, false);
                    offset.set(nodeOffset.m_x - pos.m_x, nodeOffset.m_y - pos.m_y);
                } else {
                    Vec3f rot = moduleAccesser->getPostureModule().getRot(0);
                    offset.rot(0.017453292f * rot.m_x, &offset);
                }
            }
            if (!(flags & soAreaData::SHAPE_MASK_IGNORE_SCALE)) {
                if (isFollowNode) {
                    nw4r::math::MTX34 nodeMtx;
                    Vec3f nodeScale;
                    moduleAccesser->getModelModule().getNodeGlobalMtx(m_data->m_nodeIndex, static_cast<Matrix*>(&nodeMtx), false);
                    getScalingFactor(static_cast<Matrix*>(&nodeMtx), &nodeScale);
                    if (nodeScale.m_x != 1.0f) {
                        radius *= nodeScale.m_x;
                        offset *= nodeScale.m_x;
                    }
                } else {
                    float scale = moduleAccesser->getPostureModule().getScale();
                    if (scale != 1.0f) {
                        radius *= scale;
                        offset *= scale;
                    }
                }
            }
            dynamic_cast<gfAreaCircle*>(m_area)->setShape(offset, radius);
            break;
        }
        case Shape_Rectangle_Ref_Ground_Rhombus:
        case Shape_Rectangle_Ref_Ground_Rhombus_Upper:
        case Shape_Rectangle_Ref_Ground_Rhombus_Lower: {
            clRhombus2D prevRhombus;
            clRhombus2D rhombus;
            moduleAccesser->getGroundModule().getRhombus(&prevRhombus, &rhombus, 0);
            Vec2f range;
            Vec2f center;
            if (m_shapeType == Shape_Rectangle_Ref_Ground_Rhombus) {
                range.set(m_data->m_range.m_x + (rhombus.m_rightPos.m_x - rhombus.m_leftPos.m_x), m_data->m_range.m_y + (rhombus.m_upPos.m_y - rhombus.m_downPos.m_y));
                center.set(0.5f * (rhombus.m_rightPos.m_x + rhombus.m_leftPos.m_x) - pos.m_x, 0.5f * (rhombus.m_upPos.m_y + rhombus.m_downPos.m_y) - pos.m_y);
            } else if (m_shapeType == Shape_Rectangle_Ref_Ground_Rhombus_Upper) {
                range.set(m_data->m_range.m_x + (rhombus.m_rightPos.m_x - rhombus.m_leftPos.m_x), m_data->m_range.m_y + (rhombus.m_upPos.m_y - rhombus.m_leftPos.m_y));
                center.set(0.5f * (rhombus.m_rightPos.m_x + rhombus.m_leftPos.m_x) - pos.m_x, rhombus.m_leftPos.m_y + 0.5f * range.m_y - pos.m_y);
            } else if (m_shapeType == Shape_Rectangle_Ref_Ground_Rhombus_Lower) {
                range.set(m_data->m_range.m_x + (rhombus.m_rightPos.m_x - rhombus.m_leftPos.m_x), m_data->m_range.m_y + (rhombus.m_leftPos.m_y - rhombus.m_downPos.m_y));
                center.set(0.5f * (rhombus.m_rightPos.m_x + rhombus.m_leftPos.m_x) - pos.m_x, rhombus.m_leftPos.m_y - 0.5f * range.m_y - pos.m_y);
            }
            dynamic_cast<gfAreaRectangle*>(m_area)->setShape(center, range);
            break;
        }
        }
    }
    if (isRegist && m_isEnable) {
        if (!m_area->m_isRegist) {
            m_area->regist();
        }
        m_area->m_isDrawFill = true;
    } else {
        m_area->m_isDrawFill = false;
    }
}

void soAreaInstance::deactivate() {
    if (m_area->m_isRegist == true) {
        m_area->unRegist();
    }
}

bool soAreaInstance::isFlags(u16 mask) {
    return (m_data->m_shapeFlag.m_mask & mask) != 0;
}

u8 soAreaInstance::getGroup() {
    return m_data->m_group;
}

u32 soAreaInstance::getId() {
    if (m_isCreated) {
        return m_area->m_id;
    }
    return 0;
}

void soAreaInstance::enable(bool isEnable, int frame) {
    if (isEnable) {
        m_area->m_isDrawFill = true;
    } else {
        m_area->m_isDrawFill = false;
    }
    m_isEnable = isEnable;
    m_enableFrame = frame;
}

void soAreaInstance::setWhole(bool isWhole) {
    if (!isWhole) {
        m_area->m_isDrawFill = false;
    }
}

void soAreaInstance::setCheckTargetGroup(int group) {
    m_area->m_checkTargetGroup = group;
}

void soAreaInstance::setCheckTargetLocalGroup(int group) {
    m_area->m_checkTargetLocalGroup = group;
}

void soAreaInstance::setTeamId(u32 teamId) {
    m_area->m_teamId = teamId;
}

u32 soAreaInstance::getTeamId() {
    return m_area->m_teamId;
}

void soAreaInstance::setShape(const Vec2f& center, const Vec2f& size) {
    dynamic_cast<gfAreaRectangle&>(*m_area).setShape(center, size);
    m_offsetPos = center;
    m_range = size;
}

void soAreaInstance::setShape(const Vec2f& center, float radius) {
    dynamic_cast<gfAreaCircle&>(*m_area).setShape(center, radius);
    m_offsetPos = center;
    m_range.m_x = radius;
}

void soAreaInstance::setShapeType(ShapeType shapeType) {
    m_shapeType = shapeType;
}

void soAreaInstance::setWind(const stMovementData& data) {
    stMovementAreaInfoData info;
    info.m_areaId = m_area->m_id;
    info.m_data = data;
    stAreaManager::getInstance()->setWind(&info);
    m_isWindSet = true;
}

void soAreaInstance::unsetWind() {
    if (m_isWindSet == true) {
        stAreaManager::getInstance()->erase(m_area->m_id);
        m_isWindSet = false;
    }
}
