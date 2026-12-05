// Havok translation unit hkGskManifoldUtil.o (main.dol 0x80315780-0x803183A0).
// Not yet decompiled. Functions in address order:
//   0x80315780   396  hkGskManifold_garbageCollect
//   0x8031590C   376  hkGskManifold_removePoint
//   0x80315A84   764  hkGskManifold_verifyAndGetPoints
//   0x80315D80   208  hkGskManifold_convertPointPoint
//   0x80315E50   944  hkGskManifold_convertPointEdge
//   0x80316200  1216  hkGskManifold_convertPointFace
//   0x803166C0   900  hkGskManifold_convertEdgePoint
//   0x80316A44  1172  hkGskManifold_convertEdgeEdge
//   0x80316ED8  1352  hkGskManifold_convertFacePoint
//   0x80317420   548  hkGskManifold_doesPointExistAndResort
//   0x80317644  3272  hkGskManifold_addPoint

#include <havok/hkGskManifoldUtil.h>

void hkGskManifoldUtil::hkGskManifold_cleanup(hkGskManifold* manifold, void* arg) {
    u8* p = (u8*)manifold;
    for (int i = 0; i < manifold->m_countC; i++) {
        if (*(u16*)(p + 6) != 0xFFFF) {
            ((hkGskPointRemover*)arg)->removePoint(*(u16*)(p + 6));
        }
        p += 8;
    }
    manifold->m_countC = 0;
    manifold->m_countA = 0;
    manifold->m_countB = 0;
}

// Marks the vertex ids the points use, keeps only those (both lists are compacted in place, the first list's new
// length is the new offset of the old second list) and rewrites every point's offsets. Draft (99.5%): only the
// remap table base / new count register pair is swapped.
void hkGskManifoldUtil::hkGskManifold_garbageCollect(hkGskManifold* manifold) {
    u8 used[16] = {0};
    hkGskManifoldEntry* entries = manifold->getEntries();
    {
        hkGskManifoldEntry* e = entries;
        for (int i = 0; i < manifold->m_countC; i++) {
            int numVertices = e->unk0 + e->unk1;
            used[e->m_vertexOffsets[0] >> 4] = 1;
            used[e->m_vertexOffsets[1] >> 4] = 1;
            if (numVertices >= 3) {
                used[e->m_vertexOffsets[2] >> 4] = 1;
            }
            if (numVertices == 4) {
                used[e->m_vertexOffsets[3] >> 4] = 1;
            }
            e++;
        }
    }
    int newOffsets[16];
    u16* src = (u16*)&manifold->m_points[manifold->m_countC];
    u16* dst = src;
    int numKept = 0;
    int offset = 0;
    int numVertices = manifold->m_countA + manifold->m_countB;
    for (int k = 0; k < numVertices; k++) {
        newOffsets[k] = offset;
        if (used[k]) {
            dst[numKept] = src[k];
            numKept++;
            offset += 0x10;
        }
    }
    int newCountA = (newOffsets[manifold->m_countA] >> 4) & 0xFF;
    manifold->m_countA = newCountA;
    manifold->m_countB = numKept - newCountA;
    hkGskManifoldEntry* e = entries;
    for (int i = 0; i < manifold->m_countC; i++) {
        e->m_vertexOffsets[0] = newOffsets[e->m_vertexOffsets[0] >> 4];
        e->m_vertexOffsets[1] = newOffsets[e->m_vertexOffsets[1] >> 4];
        e->m_vertexOffsets[2] = newOffsets[e->m_vertexOffsets[2] >> 4];
        e->m_vertexOffsets[3] = newOffsets[e->m_vertexOffsets[3] >> 4];
        e++;
    }
}

// Word copy from lower to higher index (the vertex lists move down over a freed point).
static inline void hkGskManifold_copyWords(const u32* src, u32* dst, int lastIndex) {
    for (int i = lastIndex; i >= 0; i--) {
        *dst++ = *src++;
    }
}

// The last point moves into the freed slot, the vertex id lists move down over the old last point (copied as
// words), then the unused vertex ids are dropped.
void hkGskManifoldUtil::hkGskManifold_removePoint(hkGskManifold* manifold, int index) {
    manifold->m_countC--;
    manifold->m_points[index] = manifold->m_points[manifold->m_countC];
    hkGskManifold_copyWords((const u32*)&manifold->m_points[manifold->m_countC + 1],
                            (u32*)&manifold->m_points[manifold->m_countC],
                            (manifold->m_countA + manifold->m_countB - 1) >> 1);
    hkGskManifold_garbageCollect(manifold);
}

#include <havok/hkGskCache.h>

// The vertex id at byte offset (point vertex offset >> 3) of the id list that follows the point list.
static inline u16 hkGskManifold_vertexId(const hkGskManifold* manifold, int offset) {
    return *(const u16*)((const u8*)manifold + manifold->m_countC * 8 + 4 + (offset >> 3));
}

// Looks for the point of the cache's simplex in the manifold. A found point is moved to the front (returns 1).
// Otherwise a single-vertex point that shares the cache's vertex of a one-vertex body is turned into a zombie
// (dimensions cleared) and 0 is returned.
// TODO: clean up: draft (register numbering of the point pointers differs).
// TODO: clean up (match-only: locals declared up front in this order for the register colouring)
int hkGskManifoldUtil::hkGskManifold_doesPointExistAndResort(hkGskManifold* manifold, const hkGskCache& cache) {
    int dim;
    int dimB;
    int dimA;
    hkGskManifoldEntry* e;
    hkGskManifoldEntry* points;
    int i;
    points = manifold->m_points;
    e = points;
    i = 0;
    for (; i < manifold->m_countC; e++, i++) {
        if (cache.m_dimA != e->unk0) {
            continue;
        }
        if (cache.m_dimB != e->unk1) {
            continue;
        }
        dimA = cache.m_dimA;
        dimB = cache.m_dimB;
        dim = dimA + dimB;
        if (cache.m_vertices[0] != hkGskManifold_vertexId(manifold, e->m_vertexOffsets[0])) {
            continue;
        }
        if (cache.m_vertices[1] != hkGskManifold_vertexId(manifold, e->m_vertexOffsets[1])) {
            continue;
        }
        if (dim > 2 && cache.m_vertices[2] != hkGskManifold_vertexId(manifold, e->m_vertexOffsets[2])) {
            continue;
        }
        if (dim <= 3 || cache.m_vertices[3] == hkGskManifold_vertexId(manifold, e->m_vertexOffsets[3])) {
            goto found;
        }
    }
    if (cache.m_dimA == 1 || cache.m_dimB == 1) {
        for (i = 0; i < manifold->m_countC; i++, points++) {
            if (cache.m_dimA == 1 && points->unk0 == 1 &&
                cache.m_vertices[0] == hkGskManifold_vertexId(manifold, points->m_vertexOffsets[0])) {
                points->unk0 = 0;
                points->unk1 = 0;
                break;
            }
            if (cache.m_dimB == 1 && points->unk1 == 1 &&
                cache.m_vertices[cache.m_dimA] ==
                    hkGskManifold_vertexId(manifold, points->m_vertexOffsets[points->unk0])) {
                points->unk0 = 0;
                points->unk1 = 0;
                break;
            }
        }
    }
    return 0;

found:
    if (i > 0) {
        hkGskManifoldEntry t = manifold->m_points[i];
        manifold->m_points[i] = manifold->m_points[0];
        manifold->m_points[0] = t;
    }
    return 1;
}

#include <havok/hkPredGskAgent3.h>
#include <havok/hkProcessCollisionOutput.h>

// Converts every point from firstPointIndex on into a contact point of the output. A point whose features no
// longer give a contact closer than the work's limit is removed (its contact point id is released through the
// contact manager and the last point takes its slot); the vertex id lists are compacted afterwards.
void hkGskManifold_verifyAndGetPoints(hkGskManifold& manifold, const hkGskManifoldWork& work, int firstPointIndex,
                                      hkProcessCollisionOutput& output, hkContactMgr* contactMgr) {
    int oldNumPoints = manifold.m_countC;
    for (int i = firstPointIndex; i < manifold.m_countC; i++) {
        hkProcessCdPoint* cp = output.m_firstFreeContactPoint;
        hkGskManifoldEntry& point = manifold.m_points[i];
        hkGskManifoldPointContact contact;
        hkResult result;
        switch ((point.unk0 << 2) + point.unk1) {
        case 0:
            result = 1;
            break;
        case 0x5:
            result = work.convertPointPoint(point, contact);
            break;
        case 0x6:
            result = work.convertPointEdge(point, contact);
            break;
        case 0x7:
            result = work.convertPointFace(point, contact);
            break;
        case 0x9:
            result = work.convertEdgePoint(point, contact);
            break;
        case 0xA:
            result = work.convertEdgeEdge(point, contact);
            break;
        case 0xD:
            result = work.convertFacePoint(point, contact);
            break;
        default:
            result = 1;
            break;
        }
        if (result == 0) {
            hkReal dist = work.unk110[1] - contact.m_separatingNormal.dot3(contact.m_separation);
            hkReal distance = -dist - work.unk110[0];
            if (distance < work.unk110[2]) {
                cp->m_contact.m_position.setAddMul4(contact.m_position, contact.m_separatingNormal, dist);
                cp->m_contact.m_normal.x = contact.m_separatingNormal.x;
                cp->m_contact.m_normal.y = contact.m_separatingNormal.y;
                cp->m_contact.m_normal.z = contact.m_separatingNormal.z;
                cp->m_contact.m_normal.w = distance;
                cp->m_contactPointId = point.key;
                output.m_firstFreeContactPoint++;
                continue;
            }
        }
        if (point.key != 0xFFFF) {
            contactMgr->removeContactPoint(point.key);
        }
        manifold.m_countC--;
        point = manifold.m_points[manifold.m_countC];
        i--;
    }
    int numPoints = manifold.m_countC;
    if (oldNumPoints > numPoints) {
        u32* dst = (u32*)&manifold.m_points[numPoints];
        const u32* src = (const u32*)&manifold.m_points[oldNumPoints];
        int n = (manifold.m_countA + manifold.m_countB - 1) >> 1;
        // TODO: clean up: the count-down form gives the target's unguarded x8 unroll.
        if (n >= 0) {
            for (unsigned k = n + 1; k != 0; k--) {
                *dst++ = *src++;
            }
        }
        hkGskManifoldUtil::hkGskManifold_garbageCollect(&manifold);
    }
}

hkResult hkGskManifoldWork::convertPointPoint(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    int offsetA = point.m_vertexOffsets[0];
    int offsetB = point.m_vertexOffsets[1];
    const hkVector4& a = *(const hkVector4*)((const u8*)m_vertices + offsetA);
    const hkVector4& b = *(const hkVector4*)((const u8*)m_vertices + offsetB);
    hkVector4 separation;
    separation.setSub4(a, b);
    if (separation.lengthSquared3() > m_maxDistanceSquared) {
        return 1;
    }
    out.m_separation = separation;
    out.m_separatingNormal = m_separatingNormal;
    out.m_position = a;
    return 0;
}

// TODO: draft. The point/edge pair: the point of the edge closest to vertex A (the edge from the second to the
// third support vertex).
hkResult hkGskManifoldWork::convertPointEdge(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& a = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& b0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& b1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    hkVector4 edge;
    edge.setSub4(b1, b0);
    hkReal edgeLen2 = edge.lengthSquared3();
    hkVector4 toEnd;
    toEnd.setSub4(b1, a);
    hkVector4 fromStart;
    fromStart.setSub4(a, b0);
    hkVector4 cross;
    cross.setCross(edge, toEnd);
    hkVector4 dots;
    dots.set(toEnd.dot3(edge), fromStart.dot3(edge), cross.lengthSquared3(), 0.0f);
    out.m_position = a;
    out.m_separatingNormal = m_separatingNormal;
    int mask = dots.compareLessThanZero4();
    if (dots.w > m_maxDistanceSquared * edgeLen2 || (mask & 0xC)) {
        return 1;
    }
    hkReal t = dots.x / (dots.x + dots.y);
    hkVector4 closest;
    closest.setInterpolate4(b0, b1, t);
    out.m_separation.setSub4(a, closest);
    return 0;
}

// TODO: draft. The point/face pair: vertex A against the triangle of the second to fourth support vertices.
// Fails unless A projects inside the triangle; the normal is flipped to face the separating normal.
hkResult hkGskManifoldWork::convertPointFace(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& a = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& v0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& v1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    const hkVector4& v2 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[3]);
    hkVector4 e0;
    e0.setSub4(v2, v1);
    hkVector4 e1;
    e1.setSub4(v0, v2);
    hkVector4 e2;
    e2.setSub4(v1, v0);
    hkVector4 normal;
    normal.setCross(e0, e1);
    out.m_position = a;
    out.m_separation.setSub4(a, v0);
    normal.normalize3();
    hkVector4 dots;
    hkVector4 d1;
    d1.setSub4(a, v1);
    hkVector4 d2;
    d2.setSub4(a, v2);
    hkVector4 d0;
    d0.setSub4(a, v0);
    hkVector4 c0;
    c0.setCross(d1, e0);
    hkVector4 c1;
    c1.setCross(d2, e1);
    hkVector4 c2;
    c2.setCross(d0, e2);
    dots.set(c0.dot3(normal), c1.dot3(normal), c2.dot3(normal), m_separatingNormal.dot3(normal));
    out.m_separatingNormal = normal;
    int mask = dots.compareLessThanZero4();
    if (mask & 1) {
        out.m_separatingNormal.setNeg4(normal);
    }
    return (mask & 0xE) ^ 0xE;
}

// TODO: draft. The edge/point pair: the point of edge A (first to second support vertex) closest to vertex B.
hkResult hkGskManifoldWork::convertEdgePoint(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& a0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& a1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& b = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    hkVector4 edge;
    edge.setSub4(a1, a0);
    hkReal edgeLen2 = edge.lengthSquared3();
    hkVector4 toEnd;
    toEnd.setSub4(a1, b);
    hkVector4 fromStart;
    fromStart.setSub4(b, a0);
    hkVector4 cross;
    cross.setCross(edge, toEnd);
    hkVector4 dots;
    dots.set(toEnd.dot3(edge), fromStart.dot3(edge), cross.lengthSquared3(), 0.0f);
    out.m_separatingNormal = m_separatingNormal;
    int mask = dots.compareLessThanZero4();
    if (dots.w > m_maxDistanceSquared * edgeLen2 || (mask & 0xC)) {
        return 1;
    }
    hkReal t = dots.x / (dots.x + dots.y);
    out.m_position.setInterpolate4(a0, a1, t);
    out.m_separation.setSub4(out.m_position, b);
    return 0;
}

// TODO: draft. The edge/edge pair: edge A (first to second support vertex) against edge B (third to fourth); the
// closest points of the two segments. Fails unless the closest points lie inside both edges.
hkResult hkGskManifoldWork::convertEdgeEdge(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& a0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& a1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& b0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    const hkVector4& b1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[3]);
    hkVector4 edgeA;
    edgeA.setSub4(a1, a0);
    hkVector4 edgeB;
    edgeB.setSub4(b1, b0);
    hkVector4 d0;
    d0.setSub4(a0, b0);
    hkVector4 d1;
    d1.setSub4(a1, b1);
    hkVector4 normal;
    normal.setCross(edgeA, edgeB);
    hkVector4 crossA;
    crossA.setCross(edgeA, normal);
    hkVector4 crossB;
    crossB.setCross(edgeB, normal);
    out.m_separatingNormal = m_separatingNormal;
    hkVector4 dots;
    dots.set(d0.dot3(crossB), d0.dot3(crossA), d1.dot3(crossB), d1.dot3(crossA));
    int mask = dots.compareLessThanZero4();
    if (mask != 0xC && mask != 3) {
        return 1;
    }
    hkReal ta = dots.x / (dots.x - dots.z);
    hkReal tb = dots.y / (dots.y - dots.w);
    out.m_position.setInterpolate4(a0, a1, ta);
    hkVector4 closestB;
    closestB.setInterpolate4(b0, b1, tb);
    out.m_separation.setSub4(out.m_position, closestB);
    return 0;
}

// TODO: draft. The face/point pair: the triangle of the first three support vertices against vertex B; the
// position is B moved onto the triangle's plane.
hkResult hkGskManifoldWork::convertFacePoint(hkGskManifoldEntry& point, hkGskManifoldPointContact& out) const {
    const hkVector4& v0 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[0]);
    const hkVector4& v1 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[1]);
    const hkVector4& v2 = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[2]);
    const hkVector4& b = *(const hkVector4*)((const u8*)m_vertices + point.m_vertexOffsets[3]);
    hkVector4 e0;
    e0.setSub4(v2, v1);
    hkVector4 e1;
    e1.setSub4(v0, v2);
    hkVector4 e2;
    e2.setSub4(v1, v0);
    hkVector4 normal;
    normal.setCross(e0, e1);
    out.m_position = b;
    out.m_separation.setSub4(v0, b);
    normal.normalize3();
    hkVector4 dots;
    hkVector4 d1;
    d1.setSub4(b, v1);
    hkVector4 d2;
    d2.setSub4(b, v2);
    hkVector4 d0;
    d0.setSub4(b, v0);
    hkVector4 c0;
    c0.setCross(d1, e0);
    hkVector4 c1;
    c1.setCross(d2, e1);
    hkVector4 c2;
    c2.setCross(d0, e2);
    dots.set(c0.dot3(normal), c1.dot3(normal), c2.dot3(normal), m_separatingNormal.dot3(normal));
    hkReal dist = out.m_separation.dot3(normal);
    out.m_position.setAddMul4(b, normal, dist);
    out.m_separatingNormal = normal;
    int mask = dots.compareLessThanZero4();
    if (mask & 1) {
        out.m_separatingNormal.setNeg4(normal);
    }
    return (mask & 0xE) ^ 0xE;
}
