#include <havok/hkArray.h>
#include <havok/hkVector4.h>

// The visibility walk, boundary expansion and triangle data routines use the same faces and edges.
// Adapted from jj-link/brawl fn_80320008, fn_803201D8, fn_80320288 and fn_80320AB8.
// Polytope of the expanding polytope penetration search (hkGskCache's calculatePenetrationDepth keeps one on its
// stack). HYPOTHESIS: the names.
namespace hkPolytopeExpansion {
#pragma fp_contract on
struct Face;
struct Edge;
struct Vertex {
    hkVector4 m_point;   // 0x00
    hkVector4 m_vertexA; // 0x10
    hkVector4 m_vertexB; // 0x20
    Edge* m_boundaryEdge; // 0x30
};
struct Edge {
    Vertex* m_vertex;   // 0x00
    Edge* m_next;       // 0x04 next edge of the same face
    Edge* m_neighbour;  // 0x08 the same edge in the adjacent face
    Face* m_face;       // 0x0C
};
struct Face {
    hkVector4 m_normal; // 0x00
    hkReal m_distance;  // 0x10
    Edge m_edges[3];    // 0x14
    int m_state;        // 0x44
};
struct Polytope {
    hkReal m_min;           // 0x00
    hkReal m_max;           // 0x04
    int m_numVertices;      // 0x08
    int m_numFreeFaces;     // 0x0C
    int m_numFaces;         // 0x10
    u8 unk14[0x20 - 0x14];
    Vertex m_vertices[55];  // 0x20
    Face* m_freeFaces[100]; // 0xDE0
    Face m_faces[100];      // 0xF70
};

extern "C" int fn_80320008(Polytope* ctx, Face* node, const hkVector4* point, int* count, Edge** output);

// hkWingedEdge::findVisibilityBoundaryEdges: classifies the start triangle against the point of view and walks
// the visible region (findVisibleTriangles) when the start triangle is visible.
extern "C" int fn_8031FEFC(Polytope* ctx, Face* node, const hkVector4* point, int* count, Edge** output) {
    *output = 0;
    *count = 0;
    ctx->m_min = 1.0e-7f;
    ctx->m_max = 3.40282e38f;
    int state = 1;
    hkVector4 delta __attribute__((aligned(16)));
    const hkVector4* p = &node->m_edges[0].m_vertex->m_point;
    delta.x = point->x - p->x;
    delta.y = point->y - p->y;
    delta.z = point->z - p->z;
    delta.w = point->w - p->w;
    float d = node->m_normal.z * delta.z + (node->m_normal.x * delta.x + node->m_normal.y * delta.y);
    if (d > ctx->m_min) {
        if (d < ctx->m_max) ctx->m_max = d;
    } else {
        if (1.0e-7f + d > ctx->m_min) ctx->m_min = 1.0e-7f + d;
        state = 2;
    }
    if (ctx->m_min >= ctx->m_max) state = 4;
    node->m_state = state;
    if (state == 1) {
        state = fn_80320008(ctx, node, point, count, output);
    } else {
        state = 2;
    }
    return state;
}

extern "C" int fn_80320008(Polytope* ctx, Face* node, const hkVector4* point, int* count, Edge** output) {
    float epsilon = 1.0e-7f;
    int result = 0;
    int i = 0;

    for (; i < 3; ++i) {
        Edge* link = node->m_edges[i].m_neighbour;
        Face* child = link->m_face;
        if (child->m_state == 0) {
            hkVector4 delta __attribute__((aligned(16)));
            const hkVector4* p = &child->m_edges[0].m_vertex->m_point;
            int state = 1;
            delta.x = point->x - p->x;
            delta.y = point->y - p->y;
            delta.z = point->z - p->z;
            delta.w = point->w - p->w;
            float d = child->m_normal.z * delta.z + (child->m_normal.x * delta.x + child->m_normal.y * delta.y);
            if (d > ctx->m_min) {
                if (d < ctx->m_max) ctx->m_max = d;
            } else {
                if (epsilon + d > ctx->m_min) ctx->m_min = epsilon + d;
                state = 2;
            }
            if (ctx->m_min >= ctx->m_max) state = 4;
            child->m_state = state;
            if (state == 1) {
                result = fn_80320008(ctx, child, point, count, output);
                if (result == 2) break;
            } else if (child->m_state == 4) {
                result = 2;
                break;
            }
        }
        if (child->m_state == 2) {
            link->m_vertex->m_boundaryEdge = link;
            ++*count;
            *output = link;
        }
    }
    node->m_distance = 3.40282e38f;
    ctx->m_freeFaces[ctx->m_numFreeFaces++] = node;
    return result;
}

// BYTES: this array wraps stack storage. The function has the normal cleanup but no
// exception cleanup entry for an hkInplaceArray destructor.
struct FaceArray : hkArrayBase {
    void pushBackUnchecked(Face* face) { ((Face**)m_data)[m_size++] = face; }
    Face* operator[](int i) const { return ((Face**)m_data)[i]; }
};

extern "C" void fn_80320288(Polytope* polytope, FaceArray& faces, int count) __attribute__((never_inline));
extern "C" int fn_80320500(Polytope* polytope, FaceArray& faces, int numFaces, Edge* startEdge, Vertex*& vertex);

extern "C" int fn_803201D8(Polytope* polytope, int count, Edge* startEdge, Vertex* vertex) {
    Face* storage[100];
    FaceArray faces;
    faces.m_data = storage;
    faces.m_size = 0;
    faces.m_capacityAndFlags = hkArrayBase::DONT_DEALLOCATE_FLAG | 100;
    fn_80320288(polytope, faces, count);
    int result = fn_80320500(polytope, faces, count, startEdge, vertex);
    if (faces.mustDeallocate()) {
        hkThreadMemory::s_instance->deallocateChunk(faces.m_data, faces.m_capacityAndFlags * sizeof(Face*), 0x15);
    }
    return result;
}

// Reuse the faces retired during the visibility walk before taking new ones.
extern "C" void fn_80320288(Polytope* polytope, FaceArray& faces, int count) {
    int i = polytope->m_numFreeFaces - 1;
    for (; count != 0 && i >= 0; --count) {
        faces.pushBackUnchecked(polytope->m_freeFaces[i]);
        --i;
        --polytope->m_numFreeFaces;
    }
    for (int i = 0; i < count; ++i) {
        faces.pushBackUnchecked(&polytope->m_faces[polytope->m_numFaces++]);
    }
}

extern "C" void fn_80320AB8(Face* face);

// Per edge of the four faces: the byte offsets of its start vertex, of the adjacent face and of the matching edge
// within that face. HYPOTHESIS: the original spells them with sizeof; the values are the image's.
static const int s_tetrahedronEdges[12][3] = {
    {0x00, 0xA0, 0x20}, {0x80, 0xF0, 0x00}, {0x40, 0x50, 0x00}, {0x00, 0x00, 0x20},
    {0x40, 0xF0, 0x20}, {0xC0, 0xA0, 0x00}, {0x00, 0x50, 0x20}, {0xC0, 0xF0, 0x10},
    {0x80, 0x00, 0x00}, {0x40, 0x00, 0x10}, {0x80, 0xA0, 0x10}, {0xC0, 0x50, 0x10},
};

// The reciprocal square root with the estimate held as a double (frsqrte and frsp in separate registers).
static inline hkReal sqrtInverseD(hkReal x) {
    if (x <= 0.0f) {
        u32 bits = 0x7f800000;
        return *(hkReal*)&bits;
    }
    double e = __frsqrte(x);
    hkReal r = (hkReal)e;
    return (0.5f * r) * -(r * (x * r) - 3.0f);
}
// calculateTriangleData with a check: the face plane through its three vertices, HK_FAILURE for a degenerate
// triangle. HYPOTHESIS: an inline of the original (fn_80320AB8 is the unchecked out-of-line form).
static inline hkResult calculateTriangleDataChecked(Face* face) {
    hkVector4 e1;
    e1.setSub4(face->m_edges[0].m_vertex->m_point, face->m_edges[1].m_vertex->m_point);
    hkVector4 e2;
    e2.setSub4(face->m_edges[1].m_vertex->m_point, face->m_edges[2].m_vertex->m_point);
    hkReal nz, ny, nx;
    nx = e1.y * e2.z - e1.z * e2.y;
    ny = e1.z * e2.x - e1.x * e2.z;
    nz = e1.x * e2.y - e1.y * e2.x;
    hkReal lenSq = nx * nx + ny * ny + nz * nz;
    face->m_normal.x = nx;
    face->m_normal.y = ny;
    face->m_normal.z = nz;
    face->m_normal.w = 0.0f;
    if (0.0f == lenSq) {
        return HK_FAILURE;
    }
    {
        hkReal lenSq = face->m_normal.lengthSquared3();
        hkReal zero = 0.0f;
        hkReal inv;
        if (lenSq != zero) {
            inv = sqrtInverseD(lenSq);
        } else {
            inv = zero;
        }
        hkVector4& n = face->m_normal;
        n.x *= inv;
        n.y *= inv;
        n.z *= inv;
        n.w *= inv;
    }
    face->m_distance = face->m_normal.dot3(face->m_edges[0].m_vertex->m_point);
    return HK_SUCCESS;
}

// fn_80320500 (map name initializePolytopeExpansion): closes the boundary loop that starts at startEdge with the new
// faces (one per boundary edge, each a triangle of the edge and the new vertex), links them to their neighbours and
// computes their planes. The boundary edges are chained through the vertices' m_boundaryEdge (cleared on the way). Returns 2
// when the loop is too short or not closed or a triangle is degenerate, 0 otherwise.
extern "C" int fn_80320500(Polytope* polytope, FaceArray& faces, int numFaces, Edge* startEdge,
                           Vertex*& vertex) {
    Edge* edge = startEdge;
    for (int i = 0; i < faces.getSize(); i++) {
        if (edge == 0) {
            return 2;
        }
        Face* face = faces[i];
        Face* nextFace;
        if (i + 1 < faces.getSize()) {
            nextFace = faces[i + 1];
        } else {
            nextFace = faces[0];
        }
        face->m_edges[0].m_face = face;
        face->m_edges[0].m_next = &face->m_edges[1];
        face->m_edges[1].m_face = face;
        face->m_edges[1].m_next = &face->m_edges[2];
        face->m_edges[2].m_face = face;
        face->m_edges[2].m_next = &face->m_edges[0];
        face->m_edges[0].m_vertex = edge->m_next->m_vertex;
        face->m_edges[1].m_vertex = edge->m_vertex;
        face->m_edges[2].m_vertex = vertex;
        edge->m_neighbour = &face->m_edges[0];
        face->m_edges[0].m_neighbour = edge;
        nextFace->m_edges[1].m_neighbour = &face->m_edges[2];
        face->m_edges[2].m_neighbour = &nextFace->m_edges[1];
        if (calculateTriangleDataChecked(face) == HK_FAILURE) {
            return 2;
        }
        Edge* next = edge->m_next;
        edge = next->m_vertex->m_boundaryEdge;
        next->m_vertex->m_boundaryEdge = 0;
    }
    for (int i = 0; i < polytope->m_numFaces; i++) {
        polytope->m_faces[i].m_state = 0;
    }
    for (int i = 0; i < polytope->m_numVertices; i++) {
        polytope->m_vertices[i].m_boundaryEdge = 0;
    }
    if (startEdge != edge) {
        return 2;
    }
    return 0;
}

// fn_80320840 (map name addTetrahedron): links the four triangles of the start tetrahedron (vertices 0-3), computes
// their planes and flips the winding when vertex 0 lies on the outside of the last face.
// TODO: clean up: fn_ names and the raw offset table. The hkSimdReal dot switches constant propagation off, which gives
// the target's four-way unrolled edge loop; the neighbour byte pointer stepped twice keeps the face and edge offsets
// apart as in the target.
extern "C" void fn_80320840(Polytope* polytope) {
    // MATCH-ONLY: the locals are declared up front in the order that gives the target's registers.
    Vertex* v0;
    Vertex* v1;
    u8* f;
    int vertexOffset;
    int faceOffset;
    Vertex* vertex;
    int edgeOffset;
    Edge* neighbour;
    const int* table;
    Face* end;
    Face* face;
    int i;
    int numFaces;
    Edge* e;
    Face* current;
    numFaces = 4;
    polytope->m_numFaces = numFaces;
    table = &s_tetrahedronEdges[0][0];
    end = polytope->m_faces + numFaces;
    for (face = polytope->m_faces; face != end; face++) {
        face->m_state = 0;
        face->m_edges[0].m_next = &face->m_edges[1];
        face->m_edges[1].m_next = &face->m_edges[2];
        face->m_edges[2].m_next = &face->m_edges[0];
        for (e = face->m_edges; e < face->m_edges + 3; e++) {
            vertexOffset = table[0];
            faceOffset = table[1];
            edgeOffset = table[2];
            e->m_face = face;
            vertex = (Vertex*)((u8*)polytope->m_vertices + vertexOffset);
            e->m_vertex = vertex;
            f = (u8*)polytope->m_faces + faceOffset;
            f += edgeOffset;
            neighbour = (Edge*)f;
            neighbour = ((Face*)neighbour)->m_edges;
            e->m_neighbour = neighbour;
            table += 3;
        }
    }
    fn_80320AB8(&polytope->m_faces[3]);
    hkVector4 d;
    d.setSub4(polytope->m_vertices[0].m_point, polytope->m_vertices[1].m_point);
    hkSimdReal dot = d.dot3(polytope->m_faces[3].m_normal);
    if (dot > 0.0f) {
        v1 = &polytope->m_vertices[1];
        v0 = &polytope->m_vertices[0];
        polytope->m_faces[2].m_edges[0].m_vertex = v1;
        polytope->m_faces[1].m_edges[0].m_vertex = v1;
        polytope->m_faces[0].m_edges[0].m_vertex = v1;
        polytope->m_faces[3].m_edges[0].m_vertex = v0;
        polytope->m_faces[1].m_edges[1].m_vertex = v0;
        polytope->m_faces[0].m_edges[2].m_vertex = v0;
    }
    current = polytope->m_faces;
    for (i = 3; i >= 0; i--) {
        fn_80320AB8(current);
        current++;
    }
}

extern "C" void fn_80320AB8(Face* face) {
    hkVector4 e1 __attribute__((aligned(16))), e2 __attribute__((aligned(16)));
    e1.setSub4(face->m_edges[0].m_vertex->m_point, face->m_edges[1].m_vertex->m_point);
    e2.setSub4(face->m_edges[1].m_vertex->m_point, face->m_edges[2].m_vertex->m_point);
    float nz, ny, nx;
    nx = e1.y * e2.z - e1.z * e2.y;
    ny = e1.z * e2.x - e1.x * e2.z;
    nz = e1.x * e2.y - e1.y * e2.x;
    float l = nx * nx + ny * ny + nz * nz;
    float r = 0.0f;
    face->m_normal.x = nx;
    face->m_normal.y = ny;
    face->m_normal.z = nz;
    face->m_normal.w = r;
    if (l != r) {
        if (l <= r) {
            union { int i; float f; } u;
            u.i = 0x7f800000;
            r = u.f;
        } else {
            double d = __frsqrte(l);
            float e = (float)d;
            r = 0.5f * e * (3.0f - e * (l * e));
        }
    }
    face->m_normal.x *= r;
    face->m_normal.y *= r;
    face->m_normal.z *= r;
    face->m_normal.w *= r;
    face->m_distance = face->m_normal.dot3(face->m_edges[0].m_vertex->m_point);
}

// fn_80320C44 (map name findTriangleNearestOrigin): clears the face and vertex marks, then walks from the given face
// across every edge whose outward edge plane the origin lies behind (within -1e-10 of the squared edge length) to the
// neighbouring face, as long as that face is not much farther away (90% of the start face's distance when that one is
// positive). Stops at a face with no such edge or at a face already visited.
extern "C" Face* fn_80320C44(Polytope* polytope, Face* start) {
    for (int i = 0; i < polytope->m_numFaces; i++) {
        polytope->m_faces[i].m_state = 0;
    }
    for (int i = 0; i < polytope->m_numVertices; i++) {
        polytope->m_vertices[i].m_boundaryEdge = 0;
    }
    Face* face = start;
    Edge* from = 0;
    hkBool done = false;
    hkBool visited = false;
    while (!(done || visited)) {
        face->m_state = 3;
        int i;
        for (i = 0; i < 3; i++) {
            if (&face->m_edges[i] == from) {
                continue;
            }
            Vertex* va = face->m_edges[i].m_vertex;
            Vertex* vb = face->m_edges[i].m_next->m_vertex;
            hkVector4 d;
            d.setSub4(vb->m_point, va->m_point);
            hkReal lenSq = d.lengthSquared3();
            hkVector4 c;
            hkReal cz, cy, cx; // declared in reverse for the register order
            cx = d.y * face->m_normal.z - d.z * face->m_normal.y;
            cy = d.z * face->m_normal.x - d.x * face->m_normal.z;
            cz = d.x * face->m_normal.y - d.y * face->m_normal.x;
            c.set(cx, cy, cz, 0.0f);
            hkReal dist = c.dot3(va->m_point);
            if (dist * (hkReal)fabs(dist) < -(1.0e-5f * 1.0e-5f) * lenSq) {
                Face* next = face->m_edges[i].m_neighbour->m_face;
                if (start->m_distance > 0.0f && next->m_distance < 0.9f * start->m_distance) {
                    continue;
                }
                from = face->m_edges[i].m_neighbour;
                visited = next->m_state == 3;
                face = next;
                break;
            }
        }
        done = i == 3;
    }
    return face;
}
// fn_80320E7C (map name find2ClosestMultiTriangles): over all pairs of faces of two polytopes (the second one without
// its first face) that both lie within the best distance so far and whose normals are less than 120 degrees apart,
// finds the pair whose two planes combine to the point nearest the origin. Writes the combined normal (normalized)
// with the distance in w, and the two faces.
extern "C" void fn_80320E7C(Polytope* polytopeA, Polytope* polytopeB, hkVector4& out, Face** faceAOut,
                            Face** faceBOut) {
    hkReal best = 3.40282e38f;
    hkReal weights[2];
    for (int i = polytopeA->m_numFaces - 1; i >= 0; i--) {
        Face* faceA = &polytopeA->m_faces[i];
        if (faceA->m_distance * faceA->m_distance > best) {
            continue;
        }
        for (int j = polytopeB->m_numFaces - 1; j >= 1; j--) {
            Face* faceB = &polytopeB->m_faces[j];
            hkReal dB = faceB->m_distance;
            hkReal distSq = dB * dB;
            if (distSq > best) {
                continue;
            }
            hkReal c = faceA->m_normal.dot3(faceB->m_normal);
            if (c < -0.5f) {
                continue;
            }
            hkReal dA = faceA->m_distance;
            hkReal eA = dA - dB * c;
            hkReal eB = dB - dA * c;
            hkReal a;
            hkReal b;
            if (eA > 1.192092896e-07f) {
                if (eB > 1.192092896e-07f) {
                    hkReal x;
                    hkReal y;
                    if (eA > eB) {
                        hkReal r = eB / eA;
                        a = 1.0f / (r * c + 1.0f);
                        x = dA / (c * r + 1.0f);
                        b = r * a;
                        y = r * x;
                    } else {
                        hkReal r = eA / eB;
                        b = 1.0f / (r * c + 1.0f);
                        y = dB / (c * r + 1.0f);
                        a = r * b;
                        x = r * y;
                    }
                    x += y * c;
                    distSq = x * x + y * (y * (1.0f - c * c));
                } else if (dB > 0.0f) {
                    b = 0.0f;
                    a = 1.0f;
                    distSq = dA * dA;
                } else {
                    a = 0.5f;
                    b = a;
                    distSq = -c * c;
                }
            } else if (dA > 1.192092896e-07f) {
                a = 0.0f;
                b = 1.0f;
            } else {
                a = 0.5f;
                b = a;
                distSq = -c * c;
            }
            if (distSq < best) {
                *faceAOut = faceA;
                best = distSq;
                weights[0] = a;
                weights[1] = b;
                *faceBOut = faceB;
            }
        }
    }
    out.setMul4(weights[0], (*faceAOut)->m_normal);
    out.addMul4(weights[1], (*faceBOut)->m_normal);
    {
        hkReal lenSq = out.lengthSquared3();
        hkReal inv = 0.0f;
        if (lenSq != inv) {
            inv = hkVector4_sqrtInverse(lenSq);
        }
        out.mul4(inv);
    }
    hkReal d = (0.0f > best) ? 0.0f : best;
    out.w = 1.0f / sqrtInverseD(d);
}
} // namespace hkPolytopeExpansion
