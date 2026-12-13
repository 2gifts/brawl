#pragma once

// The GSK agent utilities shared by the agent3 GSK agents (out of line in hkPredGskAgent3.o) and hkGskfAgent (which
// inlines them).

#include <havok/hkPredGskAgent3.h>
#include <havok/hkGskManifoldUtil.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkAgent1nTrack.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkProcessCollisionOutput.h>
#include <havok/hkConvexShape.h>
#include <havok/hkGskCache.h>
#include <havok/hkVector4Util.h>

// Havok's hkVector4Util::transformPoints (in place here): out[i] = t * in[i] through a copy of the transform.
static inline void hkGskManifold_transformPoints(const hkTransform& t, hkVector4* v, int n) {
    hkTransform unaliased;
    hkVector4Util_copyTransform(unaliased, t);
    for (int i = 0; i < n; i++) {
        hkReal z = v[i].z;
        hkReal y = v[i].y;
        hkReal x = v[i].x;
        v[i].x = unaliased.m_translation.x + (x * unaliased.m_rotation.m_col0.x + y * unaliased.m_rotation.m_col1.x + z * unaliased.m_rotation.m_col2.x);
        v[i].y = unaliased.m_translation.y + (x * unaliased.m_rotation.m_col0.y + y * unaliased.m_rotation.m_col1.y + z * unaliased.m_rotation.m_col2.y);
        v[i].z = unaliased.m_translation.z + (x * unaliased.m_rotation.m_col0.z + y * unaliased.m_rotation.m_col1.z + z * unaliased.m_rotation.m_col2.z);
        v[i].w = 0.0f;
    }
}

// TODO: clean up (draft, 89%): register and scheduling differences around the vertex transforms. The image inlines
// it into hkGskAgentUtil_processCollisionNoTim (hence the larger auto-inline limit).
// Fills the work data of a manifold check: the radii, the tolerance and the largest distance a point pair may have,
// the separating normal, and the manifold's vertices of both bodies in world space.
static inline void hkGskManifold_initInline(const hkGskManifold& manifold, const hkVector4& separatingNormal, const hkCdBody& bodyA,
                        const hkCdBody& bodyB, hkReal tolerance, hkGskManifoldWork& work) {
    const hkConvexShape* shapeA = (const hkConvexShape*)bodyA.getShape();
    const hkConvexShape* shapeB = (const hkConvexShape*)bodyB.getShape();
    work.unk110[2] = tolerance;
    work.unk110[0] = shapeA->m_radius;
    work.unk110[1] = shapeB->m_radius;
    hkReal maxDist = work.unk110[1] + (work.unk110[2] + work.unk110[0]);
    work.m_maxDistanceSquared = maxDist * maxDist;
    work.m_separatingNormal.x = separatingNormal.x;
    work.m_separatingNormal.y = separatingNormal.y;
    work.m_separatingNormal.z = separatingNormal.z;
    work.m_separatingNormal.w = separatingNormal.w;
    int numPoints = manifold.m_countC;
    if (numPoints) {
        const u16* vertexIds = (const u16*)((const u8*)&manifold + 4 + numPoints * 8);
        shapeA->convertVertexIdsToVertices(vertexIds, manifold.m_countA, work.m_vertices);
        hkGskManifold_transformPoints(bodyA.getTransform(), work.m_vertices, manifold.m_countA);
        hkVector4* verticesB = &work.m_vertices[manifold.m_countA];
        shapeB->convertVertexIdsToVertices(vertexIds + manifold.m_countA, manifold.m_countB, verticesB);
        hkGskManifold_transformPoints(bodyB.getTransform(), verticesB, manifold.m_countB);
    }
}

// Input of hkGsk::getClosestPoint (hkGsk.o, under its fn_ label). HYPOTHESIS: the names (as hkGskBaseAgent.cpp).
struct hkGskClosestPointInput {
    const hkTransform* m_aTb;        // 0x00 B in A's space
    const hkTransform* m_transformA; // 0x04
    const hkShape* m_shapeA;         // 0x08
    const hkShape* m_shapeB;         // 0x0C
    hkSimdReal m_tolerance;          // 0x10
};
extern "C" hkResult fn_8031AD90(const hkGskClosestPointInput& input, hkGskCache& cache, const hkVector4& normal,
                                hkVector4& position);
// hkGskManifold_addPoint (hkGskManifoldUtil.o, not decompiled yet). HYPOTHESIS: the parameter types and the names of
// the results (4 added, 5 failed, 6 replaced the last point, otherwise the index of the point it replaced).
extern "C" int fn_80317644(hkGskManifold& manifold, const hkCdBody& bodyA, const hkCdBody& bodyB,
                           const hkProcessCollisionInput& input, hkProcessCollisionOutput& output,
                           const hkGskCache& cache, hkProcessCdPoint* newPoint, hkProcessCdPoint* firstPoint,
                           hkContactMgr* contactMgr, int createId);

// NONMATCHING (draft, 95%): register choice in the inlined manifold init.
// The closest point of the pair from the GSK cache becomes the manifold's first point: the other manifold points are
// verified first, then the new point is added (or a point that exists already is reused) and reported, as a
// potential contact when the output collects them.
static inline void hkGskAgentUtil_processCollisionNoTimInline(const hkAgent3ProcessInput& input, hkAgentEntry* entry, void* agentData,
                                          hkGskCache& gskCache, hkGskManifold& gskManifold,
                                          const hkVector4& separatingNormal, hkProcessCollisionOutput& output) {
    hkGskClosestPointInput gskInput;
    gskInput.m_shapeA = input.m_bodyA->getShape();
    gskInput.m_shapeB = input.m_bodyB->getShape();
    gskInput.m_aTb = &input.m_aTb;
    gskInput.m_transformA = &input.m_bodyA->getTransform();
    gskInput.m_tolerance = input.m_input->getTolerance();
    hkVector4 pointOnB;
    if (fn_8031AD90(gskInput, gskCache, separatingNormal, pointOnB) == HK_FAILURE) {
        if (gskManifold.m_countC) {
            hkGskManifoldUtil::hkGskManifold_cleanup(&gskManifold, input.m_contactMgr);
        }
        return;
    }
    int pointExists = hkGskManifoldUtil::hkGskManifold_doesPointExistAndResort(&gskManifold, gskCache);
    hkProcessCdPoint* resultPointArray = output.m_firstFreeContactPoint;
    if (gskManifold.m_countC > pointExists) {
        hkGskManifoldWork work;
        hkGskManifold_initInline(gskManifold, separatingNormal, *input.m_bodyA, *input.m_bodyB, input.m_input->getTolerance(),
                           work);
        hkGskManifold_verifyAndGetPoints(gskManifold, work, pointExists, output, input.m_contactMgr);
    }
    hkProcessCdPoint* newPoint = output.m_firstFreeContactPoint;
    newPoint->m_contact.m_position = pointOnB;
    newPoint->m_contact.m_normal = separatingNormal;
    if (pointExists) {
        newPoint->m_contactPointId = gskManifold.m_points[0].key;
        output.m_firstFreeContactPoint++;
    } else {
        const hkCollisionQualityInfo& qi = *input.m_input->m_collisionQualityInfo;
        int dim = gskCache.m_dimA + gskCache.m_dimB;
        hkReal createContactRange = (dim == 4) ? qi.unk0[1] : qi.unk0[2];
        if (separatingNormal.w < createContactRange) {
            int status = fn_80317644(gskManifold, *input.m_bodyA, *input.m_bodyB, *input.m_input, output, gskCache,
                                     newPoint, resultPointArray, input.m_contactMgr, 1);
            if (status == 4) {
                if (newPoint->m_contactPointId != 0xFFFF) {
                    output.m_firstFreeContactPoint++;
                } else {
                    if (output.m_potentialContacts && entry) {
                        if (input.m_contactMgr->reserveContactPoints(1) != HK_SUCCESS) {
                            goto REMOVE_POINT;
                        }
                        hkProcessCollisionData::ContactRef& ref =
                            *(output.m_potentialContacts->m_firstFreePotentialContact++);
                        ref.m_contactPoint = newPoint;
                        ref.m_agentEntry = entry;
                        ref.m_agentData = agentData;
                    } else {
                        u16 id = input.m_contactMgr->addContactPoint(*input.m_bodyA, *input.m_bodyB, *input.m_input,
                                                                     output, &gskCache, newPoint->m_contact);
                        newPoint->m_contactPointId = id;
                        if (id == 0xFFFF) {
                        REMOVE_POINT:
                            hkGskManifoldUtil::hkGskManifold_removePoint(&gskManifold, 0);
                            newPoint = resultPointArray;
                            goto REPRESENTATIVE;
                        }
                        gskManifold.m_points[0].key = newPoint->m_contactPointId;
                    }
                    output.m_firstFreeContactPoint++;
                }
            } else if (status == 5) {
                newPoint = resultPointArray;
            } else if (status == 6) {
                newPoint = resultPointArray;
                output.m_firstFreeContactPoint--;
            } else {
                newPoint = resultPointArray + status;
            }
        }
    }
REPRESENTATIVE:
    if (output.m_potentialContacts && newPoint < output.m_firstFreeContactPoint) {
        *(output.m_potentialContacts->m_firstFreeRepresentativeContact++) = newPoint;
    }
}
