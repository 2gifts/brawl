#include <gr/gr_hit_circle_observer.h>
#include <gr/gr_hit_circle_subject.h>
#include <nw4r/ut/ut_algorithm.h>
#include <sr/sr_common.h>
#include <types.h>

static inline bool isHit(Vec2f& diff, float radius1, const Vec2f& pos1, float radius0, const Vec2f& pos0) {
    float x = pos0.m_x - pos1.m_x;
    float y = pos0.m_y - pos1.m_y;
    diff.m_x = x;
    diff.m_y = y;
    float xSq = diff.m_x * diff.m_x;
    float ySq = diff.m_y * diff.m_y;
    float lengthSq = xSq + ySq;
    float length;
    if ((float)(double)nw4r::ut::Abs(lengthSq) <= 1.17549435e-38f) {
        length = 0.0f;
    } else {
        length = lengthSq * rsqrtf(lengthSq);
    }
    if (radius0 + radius1 > length) {
        return true;
    }
    return false;
}

// Collects the second team's circles that touch one of the first team's, then notifies their subjects.
void grHitCircleObserverGroup::update() {
    grHitCircleData* circle0;
    grHitCircleData* circle1;
    if (!m_team0.m_isEnable || !m_team1.m_isEnable) {
        return;
    }
    m_team0.m_current = m_team0.m_start;
    u32 count0 = m_team0.m_count;
    u32 count1 = m_team1.m_count;
    for (u32 i = 0; i < count0; i++) {
        circle0 = m_team0.m_current->m_data;
        if (circle0->m_isEnable) {
            m_team1.m_current = m_team1.m_start;
            for (u32 j = 0; j < count1; j++) {
                circle1 = m_team1.m_current->m_data;
                if (circle1->m_isEnable) {
                    Vec2f diff;
                    if (isHit(diff, circle1->m_radius, circle1->getPos(), circle0->m_radius, circle0->getPos())) {
                        if (m_start == NULL) {
                            grHitCircleListNode<grHitCircleData*>* node =
                                new (Heaps::StageInstance) grHitCircleListNode<grHitCircleData*>();
                            m_current = node;
                            m_end = node;
                            m_start = node;
                            node->m_data = circle1;
                        } else {
                            m_end->m_next = new (Heaps::StageInstance) grHitCircleListNode<grHitCircleData*>();
                            m_end->m_next->m_data = circle1;
                            m_end->m_next->m_prev = m_end;
                            m_end = m_end->m_next;
                        }
                        m_count++;
                    }
                }
                m_team1.m_current = m_team1.m_current->m_next;
            }
        }
        m_team0.m_current = m_team0.m_current->m_next;
    }

    m_current = m_start;
    u32 count = m_count;
    for (u32 i = 0; i < count; i++) {
        grHitCircleData* circle = m_current->m_data;
        circle->m_subject->notifyHitCircle(reinterpret_cast<void*>(circle->m_id));
        m_current = m_current->m_next;
    }
    m_current = m_start;
    for (u32 i = 0, num = m_count; i < num; i++) {
        grHitCircleListNode<grHitCircleData*>* node = m_current;
        m_current = node->m_next;
        delete node;
    }
    m_start = NULL;
    m_end = NULL;
    m_current = NULL;
    m_count = 0;
}

void grHitCircleObserverGroup::addHitCircle(const grHitCircleData& data) {
    if (data.m_team == 0) {
        m_team0.addHitCircle(data);
    }
    if (data.m_team == 1) {
        m_team1.addHitCircle(data);
    }
}

void grHitCircleObserverGroup::enableHitCircle(bool isEnable, int team, u32 id) {
    if (team == 0) {
        m_team0.enableHitCircle(isEnable, id);
    }
    if (team == 1) {
        m_team1.enableHitCircle(isEnable, id);
    }
}

void grHitCircleObserverGroup::enableHitCircle(bool isEnable) {
    m_team0.enableHitCircle(isEnable);
    m_team1.enableHitCircle(isEnable);
}

void grHitCircleObserverGroup::setPos(Vec2f* pos, int team, u32 id) {
    if (team == 0) {
        m_team0.setPos(pos, id);
    } else {
        m_team1.setPos(pos, id);
    }
}
