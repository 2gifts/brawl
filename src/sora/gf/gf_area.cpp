#include <gf/gf_area.h>
#include <gf/gf_area_manager.h>
#include <mt/mt_coll2d.h>
#include <types.h>

int lbl_8059C428 = 1;
gfAreaEventReciverNull lbl_8059FF88;
nw4r::ut::Color lbl_8059FF8C(0x80, 0x80, 0x80, 0x60);

gfArea::gfArea(const Vec2f& pos, bool isRegist)
    : m_0x0(0), m_0x4(0), m_checkTargetGroup(-1), m_checkTargetLocalGroup(0), m_isDrawFill(true), m_unk1C_6(true),
      m_isNoDraw(false), m_isRegist(false), m_group(Group_None), m_pos(pos), m_eventReciver(&lbl_8059FF88), m_ownerId(-1) {
    m_debugColor.r = 0x80;
    m_debugColor.g = 0xC0;
    m_debugColor.b = 0x40;
    m_debugColor.a = 0x80;
    m_teamId = m_id = lbl_8059C428++;
    m_aabBox.m_unk1 = -10.0f;
    m_aabBox.m_unk2 = -10.0f;
    m_aabBox.m_unk3 = 10.0f;
    m_aabBox.m_unk4 = 10.0f;
    if (isRegist == true) {
        regist();
    }
}

gfArea::~gfArea() {
    unRegist();
}

void gfArea::regist() {
    if (!m_isRegist) {
        lbl_8059FF90->registArea(this);
        m_isRegist = true;
    }
}

void gfArea::unRegist() {
    if (m_isRegist == true) {
        lbl_8059FF90->removeArea(this);
        m_isRegist = false;
    }
}

void gfArea::setEventReciver(gfAreaEventReciver* reciver) {
    m_eventReciver = reciver;
}

void gfArea::test(gfArea* other) {
    bool isHit;
    bool isOtherHit;
    if (m_teamId != other->m_teamId) {
        isHit = ((1 << other->m_group) & m_checkTargetGroup) != 0;
        isOtherHit = ((1 << m_group) & other->m_checkTargetGroup) != 0;
    } else {
        isHit = ((1 << other->m_group) & m_checkTargetLocalGroup) != 0;
        isOtherHit = ((1 << m_group) & other->m_checkTargetLocalGroup) != 0;
    }
    if (isHit || isOtherHit) {
        if (m_aabBox.checkIntersect1(other->m_aabBox) && testIntersectShape(other)) {
            if (isHit) {
                notifyIntersect(other);
            }
            if (isOtherHit) {
                other->notifyIntersect(this);
            }
        }
    }
}

bool gfArea::testIntersect(gfArea* other) {
    bool result = false;
    if (m_aabBox.checkIntersect1(other->m_aabBox) && testIntersectShape(other)) {
        result = true;
    }
    return result;
}

bool gfArea::testIntersectShape(const gfArea* other) const {
    return true;
}

void gfArea::notifyIntersect(gfArea* other) {
    m_eventReciver->reciveEvent(this, other);
}

void gfArea::debugDrawImp() {
    if (!m_isNoDraw) {
        m_aabBox.draw(m_debugColor, 1.0f, false);
    }
}

// Widens the corners of a box (min, max) so that it contains the point.
// BYTES: ps_sub + ps_sel; MWCC has no paired-single intrinsics, see mt/mt_ps_minmax.h.
static inline void widenBox(register const Vec2f* point, register Vec2f* min, register Vec2f* max) {
    register float diffMax, pointPair, diffMin, minPair, maxPair;
    // clang-format off
    asm {
        psq_l minPair, 0(min), 0, 0
        psq_l maxPair, 0(max), 0, 0
        psq_l pointPair, 0(point), 0, 0
        ps_sub diffMin, pointPair, minPair
        ps_sub diffMax, pointPair, maxPair
        ps_sel minPair, diffMin, minPair, pointPair
        ps_sel maxPair, diffMax, pointPair, maxPair
        psq_st minPair, 0(min), 0, 0
        psq_st maxPair, 0(max), 0, 0
    }
    // clang-format on
}

// The box around the four corners at the area's position.
void gfAreaRectangle::update() {
    Vec2f min;
    Vec2f max;
    Vec2f pos = m_pos;
    min = pos + m_vertices[0];
    max = pos + m_vertices[0];
    for (int i = 1; i < 4; i++) {
        Vec2f vertex = pos + m_vertices[i];
        widenBox(&vertex, &min, &max);
    }
    m_aabBox.m_unk1 = min.m_x;
    m_aabBox.m_unk2 = min.m_y;
    m_aabBox.m_unk3 = max.m_x;
    m_aabBox.m_unk4 = max.m_y;
}

void gfAreaRectangle::setShape(const Vec2f& center, const Vec2f& size) {
    m_isNoDraw = true;
    m_vertices[0] = Vec2f(center.m_x - size.m_x * 0.5f, center.m_y - size.m_y * 0.5f);
    m_vertices[1] = Vec2f(center.m_x + size.m_x * 0.5f, center.m_y - size.m_y * 0.5f);
    m_vertices[2] = Vec2f(center.m_x + size.m_x * 0.5f, center.m_y + size.m_y * 0.5f);
    m_vertices[3] = Vec2f(center.m_x - size.m_x * 0.5f, center.m_y + size.m_y * 0.5f);
}

bool gfAreaRectangle::testIntersectShape(const gfArea* other) const {
    bool result = false;
    switch (other->m_shapeType) {
    case Shape_Rectangle:
        result = true;
        break;
    case Shape_Circle: {
        const gfAreaCircle* circle = static_cast<const gfAreaCircle*>(other);
        clCircle2D shape;
        shape = circle->m_circle;
        shape.m_centerPos += circle->m_pos;
        result = m_aabBox.checkIntersect2(shape);
        break;
    }
    }
    return result;
}

bool gfAreaRectangle::testIncludePos(Vec2f* pos) const {
    return m_aabBox.checkInclude(*pos);
}

void gfAreaRectangle::debugDrawImp() {
    if (!m_isNoDraw) {
        // MATCH-ONLY: read the fill flag separately after testing visibility.
        const gfAreaRectangle* const& rectangle = this;
        if (rectangle->m_isDrawFill) {
            m_aabBox.draw(m_debugColor, 1.0f, true);
        } else {
            // BYTES: the original passes the colour as the word of ToU32 (lwz/stw), not as four byte copies.
            union { u32 rgba; GXColor color; } outline;
            outline.rgba = lbl_8059FF8C.ToU32();
            m_aabBox.draw(outline.color, 1.0f, false);
        }
    }
}

void gfAreaCircle::update() {
    clCircle2D shape;
    shape = m_circle;
    shape.m_centerPos.m_x = shape.m_centerPos.m_x + m_pos.m_x;
    shape.m_centerPos.m_y = shape.m_centerPos.m_y + m_pos.m_y;
    shape.getAABBox(m_aabBox);
}

void gfAreaCircle::setShape(const Vec2f& center, float radius) {
    m_circle.m_centerPos = center;
    m_circle.m_radius = radius;
    m_isNoDraw = true;
}

bool gfAreaCircle::testIntersectShape(const gfArea* other) const {
    bool result = false;
    Vec2f pos = m_pos;
    clCircle2D shape;
    shape = m_circle;
    shape.m_centerPos += pos;
    switch (other->m_shapeType) {
    case Shape_Rectangle:
        result = dynamic_cast<const gfAreaRectangle*>(other)->m_aabBox.checkIntersect2(shape);
        break;
    case Shape_Circle: {
        const gfAreaCircle* circle = static_cast<const gfAreaCircle*>(other);
        clCircle2D otherShape;
        otherShape = circle->m_circle;
        otherShape.m_centerPos += circle->m_pos;
        result = shape.checkIntersect1(otherShape);
        break;
    }
    case Shape_Triangle: {
        const gfAreaTriangle* triangle = static_cast<const gfAreaTriangle*>(other);
        clTriangle2D otherShape = triangle->m_triangle;
        otherShape.m_vertices[0] += triangle->m_pos;
        otherShape.m_vertices[1] += triangle->m_pos;
        otherShape.m_vertices[2] += triangle->m_pos;
        result = shape.checkIntersect2(otherShape);
        break;
    }
    }
    return result;
}

bool gfAreaCircle::testIncludePos(Vec2f* pos) const {
    bool result = false;
    if (m_aabBox.checkInclude(*pos)) {
        clCircle2D shape;
        shape.m_centerPos.m_x = m_circle.m_centerPos.m_x + m_pos.m_x;
        shape.m_centerPos.m_y = m_circle.m_centerPos.m_y + m_pos.m_y;
        shape.m_radius = m_circle.m_radius;
        result = shape.checkInclude(*pos);
    }
    return result;
}

void gfAreaCircle::debugDrawImp() {
    clCircle2D shape;
    shape.m_centerPos.m_x = m_circle.m_centerPos.m_x + m_pos.m_x;
    shape.m_centerPos.m_y = m_circle.m_centerPos.m_y + m_pos.m_y;
    shape.m_radius = m_circle.m_radius;
    if (m_isDrawFill) {
        shape.draw(m_debugColor, 1.0f, true);
    } else {
        union { u32 rgba; GXColor color; } outline;
        outline.rgba = lbl_8059FF8C.ToU32();
        shape.draw(outline.color, 1.0f, false);
    }
}

void gfAreaTriangle::update() {
    clTriangle2D shape = m_triangle;
    shape.m_vertices[0].m_x = shape.m_vertices[0].m_x + m_pos.m_x;
    shape.m_vertices[0].m_y = shape.m_vertices[0].m_y + m_pos.m_y;
    shape.m_vertices[1].m_x = shape.m_vertices[1].m_x + m_pos.m_x;
    shape.m_vertices[1].m_y = shape.m_vertices[1].m_y + m_pos.m_y;
    shape.m_vertices[2].m_x = shape.m_vertices[2].m_x + m_pos.m_x;
    shape.m_vertices[2].m_y = shape.m_vertices[2].m_y + m_pos.m_y;
    shape.getAABBox(m_aabBox);
}

bool gfAreaTriangle::testIntersectShape(const gfArea* other) const {
    bool result = false;
    clTriangle2D shape = m_triangle;
    shape.m_vertices[0] += m_pos;
    shape.m_vertices[1] += m_pos;
    shape.m_vertices[2] += m_pos;
    switch (other->m_shapeType) {
    case Shape_Rectangle:
        result = shape.checkIntersect(dynamic_cast<const gfAreaRectangle*>(other)->m_aabBox);
        break;
    case Shape_Circle: {
        const gfAreaCircle* circle = static_cast<const gfAreaCircle*>(other);
        clCircle2D otherShape;
        otherShape = circle->m_circle;
        otherShape.m_centerPos += circle->m_pos;
        result = shape.checkIntersect1(otherShape);
        break;
    }
    case Shape_Triangle: {
        const gfAreaTriangle* triangle = static_cast<const gfAreaTriangle*>(other);
        clTriangle2D otherShape = triangle->m_triangle;
        shape.m_vertices[0] += triangle->m_pos;
        shape.m_vertices[1] += triangle->m_pos;
        shape.m_vertices[2] += triangle->m_pos;
        result = shape.checkIntersect2(otherShape);
        break;
    }
    }
    return result;
}

bool gfAreaTriangle::testIncludePos(Vec2f* pos) const {
    if (m_aabBox.checkInclude(*pos)) {
        clTriangle2D shape = m_triangle;
        shape.m_vertices[0].m_x = shape.m_vertices[0].m_x + m_pos.m_x;
        shape.m_vertices[0].m_y = shape.m_vertices[0].m_y + m_pos.m_y;
        shape.m_vertices[1].m_x = shape.m_vertices[1].m_x + m_pos.m_x;
        shape.m_vertices[1].m_y = shape.m_vertices[1].m_y + m_pos.m_y;
        shape.m_vertices[2].m_x = shape.m_vertices[2].m_x + m_pos.m_x;
        shape.m_vertices[2].m_y = shape.m_vertices[2].m_y + m_pos.m_y;
    }
    return false;
}

void gfAreaTriangle::debugDrawImp() {
    clTriangle2D shape = m_triangle;
    shape.m_vertices[0].m_x = shape.m_vertices[0].m_x + m_pos.m_x;
    shape.m_vertices[0].m_y = shape.m_vertices[0].m_y + m_pos.m_y;
    shape.m_vertices[1].m_x = shape.m_vertices[1].m_x + m_pos.m_x;
    shape.m_vertices[1].m_y = shape.m_vertices[1].m_y + m_pos.m_y;
    shape.m_vertices[2].m_x = shape.m_vertices[2].m_x + m_pos.m_x;
    shape.m_vertices[2].m_y = shape.m_vertices[2].m_y + m_pos.m_y;
    if (m_isDrawFill) {
        shape.draw(m_debugColor, 1.0f, true);
    } else {
        union { u32 rgba; GXColor color; } outline;
        outline.rgba = lbl_8059FF8C.ToU32();
        shape.draw(outline.color, 1.0f, false);
    }
}
