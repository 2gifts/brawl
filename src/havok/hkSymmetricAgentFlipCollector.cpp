// Havok translation unit with the flip collectors of the symmetric agents (main.dol 0x802C8C98-0x802C8E9C).
// HYPOTHESIS: the file name: the unit sits between hkSphereTriangleAgent.o and hkTransformAgent.o in a list in
// alphabetical order; its functions follow the weak functions of the first, its vtables follow that unit's strings.

#include <havok/hkSymmetricAgentFlipCollectors.h>
#include <havok/hkCdBodyPairCollector.h>
#include <havok/hkCdPoint.h>

// The point on the other body: moved along the normal by the distance, the normal reversed.
void hkSymmetricAgentFlipCollector::addCdPoint(const hkCdPoint* point) {
    hkCdPoint flipped;
    const hkCdBody* bodyA = point->m_cdBodyA;
    flipped.m_cdBodyA = point->m_cdBodyB;
    flipped.m_cdBodyB = bodyA;
    hkVector4 distance;
    distance.setAll(point->m_contact.m_normal.w);
    flipped.m_contact.m_position.x = point->m_contact.m_normal.x * distance.x + point->m_contact.m_position.x;
    flipped.m_contact.m_position.y = point->m_contact.m_normal.y * distance.y + point->m_contact.m_position.y;
    flipped.m_contact.m_position.z = point->m_contact.m_normal.z * distance.z + point->m_contact.m_position.z;
    flipped.m_contact.m_position.w = point->m_contact.m_normal.w * distance.w + point->m_contact.m_position.w;
    flipped.m_contact.m_normal.setNeg3(point->m_contact.m_normal);
    unk8->addCdPoint(&flipped);
    unk4 = unk8->m_earlyOutDistance;
}

void hkSymmetricAgentFlipCastCollector::addCdPoint(const hkCdPoint* point) {
    hkCdPoint flipped;
    flipped.m_cdBodyB = point->m_cdBodyA;
    flipped.m_cdBodyA = point->m_cdBodyB;
    flipped.m_contact.m_position.setAddMul4(point->m_contact.m_position, m_path, point->m_contact.m_normal.w);
    flipped.m_contact.m_normal.setNeg4(point->m_contact.m_normal);
    flipped.m_contact.m_normal.w = point->m_contact.m_normal.w;
    m_collector->addCdPoint(&flipped);
    m_earlyOutDistance = m_collector->m_earlyOutDistance;
}

// Shape from https://github.com/jj-link/brawl src/havok/fn_802C8E48.cpp.
void hkSymmetricAgentFlipBodyCollector::addCdBodyPair(void* bodyA, void* bodyB) {
    hkCdBodyPairCollector* collector = (hkCdBodyPairCollector*)unk8;
    collector->addCdBodyPair(*(const hkCdBody*)bodyB, *(const hkCdBody*)bodyA);
    unk4 = ((hkCdBodyPairCollector*)unk8)->m_earlyOut.m_bool;
}
