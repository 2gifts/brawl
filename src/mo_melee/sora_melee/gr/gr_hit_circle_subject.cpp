#include <gr/gr_hit_circle_observer.h>
#include <gr/gr_hit_circle_subject.h>
#include <types.h>

// HYPOTHESIS: the one hit circle observer; stAdventure2 creates and removes it.
grHitCircleObserver* lbl_27_bss_6148;

grHitCircleSubject::~grHitCircleSubject() {
    grHitCircleObserver* observer = lbl_27_bss_6148;
    if (unk5 && observer != NULL) {
        observer->enableHitCircle(false, unk4);
    }
}

// HYPOTHESIS: the parameters follow grHitCircleData: the circle's position, group index, team and radius.
void* grHitCircleSubject::addHitCircle(const Vec2f* pos, u8 groupIndex, int team, float radius) {
    u32 id = 0;
    if (lbl_27_bss_6148 != NULL) {
        grHitCircleData data;
        data.m_subject = this;
        data.m_pos.m_x = pos->m_x;
        data.m_pos.m_y = pos->m_y;
        data.m_radius = radius;
        data.m_groupIndex = groupIndex;
        data.m_team = team;
        id = lbl_27_bss_6148->addHitCircle(&data);
        unk4 = groupIndex;
        unk5 = true;
    }
    return reinterpret_cast<void*>(id);
}

void grHitCircleSubject::enableHitCircle(bool isEnable, int team, void* circle) {
    grHitCircleObserver* observer = lbl_27_bss_6148;
    if (unk5 && observer != NULL) {
        observer->enableHitCircle(isEnable, unk4, team, reinterpret_cast<u32>(circle));
    }
}

void grHitCircleSubject::setHitCirclePos(Vec2f* pos, int team, void* circle) {
    grHitCircleObserver* observer = lbl_27_bss_6148;
    if (unk5 && observer != NULL) {
        observer->setPos(pos, unk4, team, reinterpret_cast<u32>(circle));
    }
}
