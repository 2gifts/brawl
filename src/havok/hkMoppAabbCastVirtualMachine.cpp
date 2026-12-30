// Havok translation unit hkMoppAabbCastVirtualMachine.o (main.dol 0x8031FEFC-0x803227F4).
// Not yet decompiled. Functions in address order:
//   0x8031FEFC   268  findVisibilityBoundaryEdges
//   0x80320008   464  findVisibleTriangles
//   0x803201D8   176  patchInBoundaryToPointOfViewExpansion
//   0x80320288   632  allocateTriangles
//   0x80320500   832  initializePolytopeExpansion
//   0x80320840   632  addTetrahedron
//   0x80320AB8   396  calculateTriangleData
//   0x80320C44   568  findTriangleNearestOrigin
//   0x80320E7C   768  find2ClosestMultiTriangles
//   0x8032117C  5140  queryRayOnTree
//   0x80322590   600  aabbCast
//   0x803227E8    12  __sinit_\hkMoppAabbCastVirtualMachine_cpp

#include <havok/hkBase.h>

// Unnamed static flag (lbl_805A0F28); initialised through hkBool(bool) so the TU gets a __sinit.
// HYPOTHESIS: a debug/config switch of the unit; nothing in the written code reads it yet.
static hkBool s_hkMoppAabbCastVirtualMachine_unk(false);

// fn_80320AB8: body from https://github.com/jj-link/brawl src/havok/fn_80320AB8.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_80320AB8 {
#pragma fp_contract on

extern "C" float lbl_805A4750;
extern "C" float lbl_805A4754;
extern "C" float lbl_805A4758;

struct V4 { float x, y, z, w; } __attribute__((aligned(16)));

struct Plane {
    float x, y, z, w;
    float d;
    V4* a;
    char pad18[0xC];
    V4* b;
    char pad28[0xC];
    V4* c;
};

// TODO: cleanup (shape from jj-link/brawl fn_80320AB8)
extern "C" void fn_80320AB8(Plane* p) {
    V4* a = p->a;
    V4* b = p->b;
    V4* c = p->c;
    V4 e1, e2;
    e1.x = a->x - b->x; e1.y = a->y - b->y; e1.z = a->z - b->z; e1.w = a->w - b->w;
    e2.x = b->x - c->x; e2.y = b->y - c->y; e2.z = b->z - c->z; e2.w = b->w - c->w;
    float nz, ny, nx;
    nx = e1.y * e2.z - e1.z * e2.y;
    ny = e1.z * e2.x - e1.x * e2.z;
    nz = e1.x * e2.y - e1.y * e2.x;
    float l = nx * nx + ny * ny + nz * nz;
    float r = lbl_805A4750;
    p->x = nx;
    p->y = ny;
    p->z = nz;
    p->w = r;
    if (l != r) {
        if (l <= r) {
            union { int i; float f; } u;
            u.i = 0x7f800000;
            r = u.f;
        } else {
            double d = __frsqrte(l);
            float e = (float)d;
            r = lbl_805A4754 * e * (lbl_805A4758 - e * (l * e));
        }
    }
    p->x *= r;
    p->y *= r;
    p->z *= r;
    p->w *= r;
    V4* q = p->a;
    p->d = p->x * q->x + p->y * q->y + p->z * q->z;
}
} // namespace jj_fn_80320AB8

// fn_80320008: body from https://github.com/jj-link/brawl src/havok/fn_80320008.cpp (namespaced; labels as in our symbols).
#include <types.h>
namespace jj_fn_80320008 {
#pragma fp_contract on
extern "C" const float lbl_805A4748;
extern "C" const float lbl_805A474C;
struct Vec4 { float x, y, z, w; } __attribute__((aligned(16)));
struct Node;
struct Link;
struct Owner { char pad[0x30]; Link* link; };
struct Link { Owner* owner; char pad[8]; Node* node; };
struct Node {
    float x, y, z;
    char pad0[4];
    float distance;
    Vec4* point;
    char pad1[0x2c];
    int state;
};
struct Context {
    float min, max;
    char pad[4];
    int count;
    char pad2[0xdd0];
    Node* nodes[1];
};
extern "C" int fn_80320008(Context* ctx, Node* node, const Vec4* point, int* count, Link** output);

// hkWingedEdge::findVisibilityBoundaryEdges: classifies the start triangle against the point of view and walks
// the visible region (findVisibleTriangles) when the start triangle is visible.
// TODO: clean up (raw views of the winged-edge context/triangle, shares the jj shapes above).
// MATCH-ONLY: the aligned dummy switches copy propagation off so the result goes through `state` (mr r0, r3).
extern "C" int fn_8031FEFC(Context* ctx, Node* node, const Vec4* point, int* count, Link** output) {
    int dummy __attribute__((aligned(16))) = 0;
    *output = 0;
    *count = 0;
    ctx->min = lbl_805A4748;
    ctx->max = lbl_805A474C;
    int state = 1;
    Vec4 delta;
    Vec4* p = node->point;
    delta.x = point->x - p->x;
    delta.y = point->y - p->y;
    delta.z = point->z - p->z;
    delta.w = point->w - p->w;
    float d = node->z * delta.z + (node->x * delta.x + node->y * delta.y);
    if (d > ctx->min) {
        if (d < ctx->max) ctx->max = d;
    } else {
        if (lbl_805A4748 + d > ctx->min) ctx->min = lbl_805A4748 + d;
        state = 2;
    }
    if (ctx->min >= ctx->max) state = 4;
    node->state = state;
    if (state == 1) {
        state = fn_80320008(ctx, node, point, count, output);
    } else {
        state = 2;
    }
    return state;
}

// TODO: cleanup (shape from jj-link/brawl fn_80320008)
extern "C" int fn_80320008(Context* ctx, Node* node, const Vec4* point, int* count, Link** output) {
    float epsilon = lbl_805A4748;
    int result = 0;
    int i = 0;

    for (; i < 3; ++i) {
        Link* link = *(Link**)((char*)node + (i << 4) + 0x1c);
        Node* child = link->node;
        if (child->state == 0) {
            Vec4 delta;
            Vec4* p = child->point;
            int state = 1;
            delta.x = point->x - p->x;
            delta.y = point->y - p->y;
            delta.z = point->z - p->z;
            delta.w = point->w - p->w;
            float d = child->z * delta.z + (child->x * delta.x + child->y * delta.y);
            if (d > ctx->min) {
                if (d < ctx->max) ctx->max = d;
            } else {
                if (epsilon + d > ctx->min) ctx->min = epsilon + d;
                state = 2;
            }
            if (ctx->min >= ctx->max) state = 4;
            child->state = state;
            if (state == 1) {
                result = fn_80320008(ctx, child, point, count, output);
                if (result == 2) break;
            } else if (child->state == 4) {
                result = 2;
                break;
            }
        }
        if (child->state == 2) {
            link->owner->link = link;
            ++*count;
            *output = link;
        }
    }
    node->distance = lbl_805A474C;
    ctx->nodes[ctx->count++] = node;
    return result;
}
} // namespace jj_fn_80320008

// fn_803201D8: body from https://github.com/jj-link/brawl src/havok/fn_803201D8.cpp (namespaced; memory singletons rebound to our names).
#include <types.h>
#include <havok/hkMemory.h>
#include <havok/hkThreadMemory.h>
#include <havok/hkArray.h>
namespace jj_fn_803201D8 {
extern "C" {
void fn_80320288(int, void*, int, int);
}

struct V {
    void* p; int n; unsigned int c;
    bool isOwned() const { return (c & 0x80000000) == 0; }
    void dealloc() { hkThreadMemory::s_instance->deallocateChunk(p, c * 4, 0x15); }
};
} // namespace jj_fn_803201D8
namespace hkPolytopeExpansion {
struct Polytope;
struct Face;
struct Edge;
struct Vertex;
} // namespace hkPolytopeExpansion
extern "C" int fn_80320500(hkPolytopeExpansion::Polytope* polytope, hkArray<hkPolytopeExpansion::Face*>& faces,
                           int numFaces, hkPolytopeExpansion::Edge* startEdge, hkPolytopeExpansion::Vertex*& vertex);
namespace jj_fn_803201D8 {

// TODO: cleanup (shape from jj-link/brawl fn_803201D8)
extern "C" int fn_803201D8(int a0, int a1, int a2, int a3) {
    int sp8 = a3;
    char buf[0x190];
    V v;
    v.p = buf; v.n = 0; v.c = 0x80000064;
    fn_80320288(a0, &v, a1, a3);
    int r = fn_80320500((hkPolytopeExpansion::Polytope*)a0, *(hkArray<hkPolytopeExpansion::Face*>*)&v, a1,
                        (hkPolytopeExpansion::Edge*)a2, *(hkPolytopeExpansion::Vertex**)&sp8);
    if (v.isOwned()) v.dealloc();
    return r;
}
} // namespace jj_fn_803201D8

// TODO: cleanup (shape from jj-link/brawl fn_80320288)
// fn_80320288: body from https://github.com/jj-link/brawl src/havok/fn_80320288.cpp (namespaced; callees rebound to our C++ names).
#include <types.h>
namespace jj_fn_80320288 {
struct Item { char data[0x50]; };
struct Pool {
    char pad[0xc];
    int freeCount;
    int usedCount;
    char pad2[0xdcc];
    Item* freeItems[100];
    Item items[1];
};
struct Array { Item** data; int size; };
extern "C" void fn_80320288(Pool* pool, Array* out, int count) {
    int i = pool->freeCount - 1;
    for (; count != 0 && i >= 0; --count) {
        out->data[out->size++] = pool->freeItems[i];
        --i;
        --pool->freeCount;
    }
    for (int i = 0; i < count; ++i) {
        out->data[out->size++] = &pool->items[pool->usedCount++];
    }
}
} // namespace jj_fn_80320288

#include <havok/hkVector4.h>

// Polytope of the expanding polytope penetration search (hkGskCache's calculatePenetrationDepth keeps one on its
// stack). HYPOTHESIS: the names.
namespace hkPolytopeExpansion {
#pragma fp_contract on
struct Face;
struct Vertex {
    hkVector4 m_point;   // 0x00
    hkVector4 m_vertexA; // 0x10
    hkVector4 m_vertexB; // 0x20
    int unk30;           // 0x30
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
    int unk44;          // 0x44
};
struct Polytope {
    u8 unk0[0x8];
    int m_numVertices;      // 0x08
    int unkC;               // 0x0C
    int m_numFaces;         // 0x10
    u8 unk14[0x20 - 0x14];
    Vertex m_vertices[55];  // 0x20
    u8 unkDE0[0xF70 - 0xDE0];
    Face m_faces[100];      // 0xF70
};
extern "C" void fn_80320AB8(Face* face);

// Per edge of the four faces: the byte offsets of its start vertex, of the adjacent face and of the matching edge
// within that face. HYPOTHESIS: the original spells them with sizeof; the values are the image's.
static const int s_tetrahedronEdges[12][3] = {
    {0x00, 0xA0, 0x20}, {0x80, 0xF0, 0x00}, {0x40, 0x50, 0x00}, {0x00, 0x00, 0x20},
    {0x40, 0xF0, 0x20}, {0xC0, 0xA0, 0x00}, {0x00, 0x50, 0x20}, {0xC0, 0xF0, 0x10},
    {0x80, 0x00, 0x00}, {0x40, 0x00, 0x10}, {0x80, 0xA0, 0x10}, {0xC0, 0x50, 0x10},
};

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
        face->unk44 = 0;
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
// fn_80320C44 (map name findTriangleNearestOrigin): clears the face and vertex marks, then walks from the given face
// across every edge whose outward edge plane the origin lies behind (within -1e-10 of the squared edge length) to the
// neighbouring face, as long as that face is not much farther away (90% of the start face's distance when that one is
// positive). Stops at a face with no such edge or at a face already visited.
// TODO: clean up: fn_ names and the raw polytope layout.
extern "C" Face* fn_80320C44(Polytope* polytope, Face* start) {
    for (int i = 0; i < polytope->m_numFaces; i++) {
        polytope->m_faces[i].unk44 = 0;
    }
    for (int i = 0; i < polytope->m_numVertices; i++) {
        polytope->m_vertices[i].unk30 = 0;
    }
    Face* face = start;
    Edge* from = 0;
    hkBool done = false;
    hkBool visited = false;
    while (!(done || visited)) {
        face->unk44 = 3;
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
            if (dist * (hkReal)fabs(dist) < -1e-10f * lenSq) {
                Face* next = face->m_edges[i].m_neighbour->m_face;
                if (start->m_distance > 0.0f && next->m_distance < 0.9f * start->m_distance) {
                    continue;
                }
                from = face->m_edges[i].m_neighbour;
                visited = next->unk44 == 3;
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
// TODO: clean up: fn_ names and the raw polytope layout.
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
// computes their planes. The boundary edges are chained through the vertices' unk30 (cleared on the way). Returns 2
// when the loop is too short or not closed or a triangle is degenerate, 0 otherwise.
// TODO: clean up: fn_ names and the raw polytope layout.
extern "C" int fn_80320500(Polytope* polytope, hkArray<Face*>& faces, int numFaces, Edge* startEdge,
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
        edge = (Edge*)next->m_vertex->unk30;
        next->m_vertex->unk30 = 0;
    }
    for (int i = 0; i < polytope->m_numFaces; i++) {
        polytope->m_faces[i].unk44 = 0;
    }
    for (int i = 0; i < polytope->m_numVertices; i++) {
        polytope->m_vertices[i].unk30 = 0;
    }
    if (startEdge != edge) {
        return 2;
    }
    return 0;
}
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

#include <havok/hkMoppBvTreeShape.h>
#include <havok/hkCdBody.h>
#include <havok/hkMoppAabbCastVirtualMachine.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeCollection.h>
#include <havok/hkCdPoint.h>
#include <havok/hkIostream.h>
#include <havok/hkError.h>
extern "C" bool fn_8029F0C8(int product);
namespace hkMoppAabbCast {
#pragma fp_contract on
// The tree query handed to fn_8032117C (map name queryRayOnTree). HYPOTHESIS: the names.
struct AabbCastQuery {
    hkVector4 m_offset;      // 0x00
    hkVector4 m_extents;     // 0x10
    hkReal m_extentSum;      // 0x20
    int unk24;               // 0x24
    hkReal m_scale;          // 0x28
    int unk2C;               // 0x2C
    int unk30;               // 0x30
};
// QRFN-BEGIN
typedef void (*AabbCastLinearCastFunc)(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, void*,
                                       void*);

// The cast of the shape against one terminal of the tree (inlined into fn_8032117C; HYPOTHESIS: a member of the
// machine in the original).
static inline void AabbCastVirtualMachine_addHit(AabbCastVirtualMachine* vm, u32 key) {
    const AabbCastInput* input = vm->m_input;
    const hkShapeCollection* collection = ((const hkBvTreeShape*)input->m_moppBody->m_shape)->getShapeCollection();
    if (input->m_collisionInput->m_filter->isCollisionEnabled(*input->m_collisionInput, *input->m_castBody,
                                                               *input->m_moppBody, *collection, key)) {
        hkShapeContainer::ShapeBuffer buffer;
        const hkShape* child = collection->getChildShape(key, buffer);
        hkCdBody body(vm->m_input->m_moppBody);
        body.m_shape = (hkShape*)child;
        body.m_shapeKey = key;
        int type = child->getType();
        ((AabbCastLinearCastFunc)vm->m_input->m_collisionInput->m_dispatcher->getLinearCastFunc(vm->m_castObjectType,
                                                                                           type))(
            *vm->m_input->m_castBody, body, *vm->m_input->m_collisionInput, vm->m_castCollector, vm->m_startCollector);
        vm->m_earlyOutHitFraction = ((hkCdPointCollector*)vm->m_castCollector)->m_earlyOutDistance;
    }
}

// fn_8032117C (map name queryRayOnTree): walks the MOPP code with the cast ray (two points in the code's integer
// space, clipped in place) and casts the shape against every terminal the swept box reaches; one side of a split
// that the ray crosses is walked recursively, the other in the loop.
// TODO: clean up: fn_ name, raw layouts of the machine and query (unk30 is the first word of the property array: the
// property commands index past it), statement orders that only follow the target's schedule (the split cases and the
// multi-byte terminal ids), the `end` references (they keep &ray[1] as a base as in the target).
extern "C" void fn_8032117C(AabbCastVirtualMachine* vm, const AabbCastQuery* query, const u8* PC, hkVector4* ray) {
    AabbCastQuery stackQuery;
    hkReal leftHi;
    hkReal rightLo;
    hkReal r1;
    hkReal r0;
    int axis;
    unsigned int offsetRight;
    // The left child's offset of a split; also holds the jump offsets and the terminal id.
    unsigned int offset;
    unsigned int part;
    for (;;) {
        unsigned int command = *PC;
        axis = 999;
        switch (command) {
        case 0x13: {
            leftHi = (hkReal)(int)(PC[1] * 2);
            rightLo = (hkReal)(int)(PC[2] * 2);
            hkReal ext = 2.0f * (query->m_extents(1) + query->m_extents(2));
            r0 = ray[0](1) + ray[0](2);
            r1 = ray[1](1) + ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x14: {
            leftHi = (hkReal)(int)(PC[1] * 2 - 255);
            rightLo = (hkReal)(int)(PC[2] * 2 - 255);
            hkReal ext = 2.0f * (query->m_extents(1) + query->m_extents(2));
            r0 = ray[0](1) - ray[0](2);
            r1 = ray[1](1) - ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x15: {
            leftHi = (hkReal)(int)(PC[1] * 2);
            rightLo = (hkReal)(int)(PC[2] * 2);
            hkReal ext = 2.0f * (query->m_extents(0) + query->m_extents(2));
            r0 = ray[0](0) + ray[0](2);
            r1 = ray[1](0) + ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x16: {
            leftHi = (hkReal)(int)(PC[1] * 2 - 255);
            rightLo = (hkReal)(int)(PC[2] * 2 - 255);
            hkReal ext = 2.0f * (query->m_extents(0) + query->m_extents(2));
            r0 = ray[0](0) - ray[0](2);
            r1 = ray[1](0) - ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x17: {
            leftHi = (hkReal)(int)(PC[1] * 2);
            rightLo = (hkReal)(int)(PC[2] * 2);
            hkReal ext = 2.0f * (query->m_extents(0) + query->m_extents(1));
            r0 = ray[0](0) + ray[0](1);
            r1 = ray[1](0) + ray[1](1);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x18: {
            leftHi = (hkReal)(int)(PC[1] * 2 - 255);
            rightLo = (hkReal)(int)(PC[2] * 2 - 255);
            hkReal ext = 2.0f * (query->m_extents(0) + query->m_extents(1));
            r0 = ray[0](0) - ray[0](1);
            r1 = ray[1](0) - ray[1](1);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x19: {
            leftHi = (hkReal)(int)(PC[1] * 3);
            rightLo = (hkReal)(int)(PC[2] * 3);
            hkReal ext = query->m_extentSum;
            r0 = ray[0](0) + ray[0](1) + ray[0](2);
            r1 = ray[1](0) + ray[1](1) + ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x1A: {
            leftHi = (hkReal)(int)(PC[1] * 3 - 255);
            rightLo = (hkReal)(int)(PC[2] * 3 - 255);
            hkReal ext = query->m_extentSum;
            r0 = ray[0](0) + ray[0](1) - ray[0](2);
            r1 = ray[1](0) + ray[1](1) - ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x1B: {
            leftHi = (hkReal)(int)(PC[1] * 3 - 255);
            rightLo = (hkReal)(int)(PC[2] * 3 - 255);
            hkReal ext = query->m_extentSum;
            r0 = ray[0](0) - ray[0](1) + ray[0](2);
            r1 = ray[1](0) - ray[1](1) + ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x1C: {
            leftHi = (hkReal)(int)(PC[1] * 3 - 510);
            rightLo = (hkReal)(int)(PC[2] * 3 - 510);
            hkReal ext = query->m_extentSum;
            r0 = ray[0](0) - ray[0](1) - ray[0](2);
            r1 = ray[1](0) - ray[1](1) - ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x20:
        case 0x21:
        case 0x22: {
            axis = command - 0x20;
            unsigned int v = PC[1];
            offsetRight = PC[2];
            hkReal ext = query->m_extents(axis);
            offset = 0;
            rightLo = (hkReal)v;
            r0 = ray[0](axis);
            PC += 3;
            const hkVector4& end = ray[1];
            r1 = end(axis);
            leftHi = 1.0f + rightLo;
            rightLo -= ext;
            leftHi += ext;
            goto split;
        }
        case 0x23:
        case 0x24:
        case 0x25: {
            axis = command - 0x23;
            leftHi = (hkReal)(unsigned int)PC[1];
            rightLo = (hkReal)(unsigned int)PC[2];
            rightLo -= query->m_extents(axis);
            leftHi += query->m_extents(axis);
            r0 = ray[0](axis);
            const hkVector4& end = ray[1];
            r1 = end(axis);
            offset = (PC[3] << 8) + PC[4];
            offsetRight = (PC[5] << 8) + PC[6];
            PC += 7;
            goto split;
        }
        case 0x10:
        case 0x11:
        case 0x12: {
            axis = command - 0x10;
            leftHi = (hkReal)(unsigned int)PC[1];
            rightLo = (hkReal)(unsigned int)PC[2];
            hkReal ext = query->m_extents(axis);
            r0 = ray[0](axis);
            const hkVector4& end = ray[1];
            r1 = end(axis);
            leftHi += ext;
            rightLo -= ext;
        }
        split4:
            offsetRight = PC[3];
            offset = 0;
            PC += 4;
        split:
            if (r1 < rightLo && r0 < rightLo) {
                PC += offset;
                continue;
            }
            PC += offsetRight;
            if (r0 > leftHi && r1 > leftHi) {
                continue;
            }
            {
                hkReal d0Hi = r0 - leftHi;
                hkReal d0Lo = r0 - rightLo;
                hkReal d1Hi = r1 - leftHi;
                hkReal d1Lo = r1 - rightLo;
                struct Ray {
                    hkVector4 m_p[2];
                    Ray() {}
                } r;
                r.m_p[0] = ray[0];
                r.m_p[1] = ray[1];
                if (d0Hi < d1Hi) {
                    if (d0Hi * d1Hi < 0.0f) {
                        hkReal t = d0Hi / (d0Hi - d1Hi);
                        r.m_p[1].setInterpolate4(ray[0], ray[1], t);
                    }
                    fn_8032117C(vm, query, PC - offsetRight + offset, r.m_p);
                    if (d0Lo * d1Lo < 0.0f) {
                        hkReal t = d0Lo / (d0Lo - d1Lo);
                        ray[0].setInterpolate4(ray[0], ray[1], t);
                    }
                    if (vm->m_earlyOutHitFraction < vm->m_hitFraction) {
                        hkReal f = vm->m_earlyOutHitFraction;
                        vm->m_hitFraction = f;
                        hkVector4 p;
                        p.setInterpolate4(vm->m_input->m_from, vm->m_input->m_to, f);
                        ray[1].setSub4(p, vm->m_code->m_info);
                        ray[1].mul4(query->m_scale);
                        ray[1].sub4(query->m_offset);
                        if (axis < 3) {
                            const hkVector4& end = ray[1];
                            if (end(axis) < rightLo) {
                                return;
                            }
                            continue;
                        }
                    }
                } else {
                    if (d0Lo * d1Lo < 0.0f) {
                        hkReal t = d0Lo / (d0Lo - d1Lo);
                        r.m_p[1].setInterpolate4(ray[0], ray[1], t);
                    }
                    fn_8032117C(vm, query, PC, r.m_p);
                    if (d0Hi * d1Hi < 0.0f) {
                        hkReal t = d0Hi / (d0Hi - d1Hi);
                        ray[0].setInterpolate4(ray[0], ray[1], t);
                    }
                    if (vm->m_earlyOutHitFraction < vm->m_hitFraction) {
                        hkReal f = vm->m_earlyOutHitFraction;
                        vm->m_hitFraction = f;
                        hkVector4 p;
                        p.setInterpolate4(vm->m_input->m_from, vm->m_input->m_to, f);
                        ray[1].setSub4(p, vm->m_code->m_info);
                        ray[1].mul4(query->m_scale);
                        ray[1].sub4(query->m_offset);
                        if (axis < 3) {
                            const hkVector4& end = ray[1];
                            if (end(axis) > leftHi) {
                                return;
                            }
                        }
                    }
                    PC = PC - offsetRight + offset;
                }
            }
            continue;
        case 0x29:
        case 0x2A:
        case 0x2B: {
            axis = command - 0x29;
            int lo = (PC[1] << 16) + (PC[2] << 8) + PC[3];
            int hi = (PC[4] << 16) + (PC[5] << 8) + PC[6];
            PC += 7;
            rightLo = vm->m_ItoFScale * (hkReal)lo;
            leftHi = vm->m_ItoFScale * (hkReal)hi;
            rightLo *= query->m_scale;
            leftHi *= query->m_scale;
            rightLo -= query->m_offset(axis);
            leftHi -= query->m_offset(axis);
            rightLo -= query->m_extents(axis);
            leftHi += query->m_extents(axis);
            goto doubleCut;
        }
        case 0x26:
        case 0x27:
        case 0x28: {
            axis = command - 0x26;
            rightLo = (hkReal)(unsigned int)PC[1];
            leftHi = (hkReal)(unsigned int)PC[2];
            PC += 3;
            rightLo -= query->m_extents(axis);
            leftHi += query->m_extents(axis);
        }
        doubleCut: {
            r0 = ray[0](axis);
            r1 = ray[1](axis);
            hkVector4* end;
            int i;
            if (r0 < r1) {
                if (r1 < rightLo) {
                    return;
                }
                if (r0 > leftHi) {
                    return;
                }
                i = 0;
            } else {
                if (r0 < rightLo) {
                    return;
                }
                if (r1 > leftHi) {
                    return;
                }
                i = 1;
            }
            hkReal da = r0 - leftHi;
            hkReal db = r1 - leftHi;
            hkVector4 ray0 = ray[0];
            hkVector4 ray1 = ray[1];
            if (da * db < 0.0f) {
                hkReal t = da / (da - db);
                end = &ray[1 - i];
                end->setInterpolate4(ray0, ray1, t);
            }
            hkReal ea = r0 - rightLo;
            hkReal eb = r1 - rightLo;
            if (ea * eb < 0.0f) {
                hkReal t = ea / (ea - eb);
                ray[i].setInterpolate4(ray0, ray1, t);
            }
            continue;
        }
        case 0x05:
            offset = PC[1];
            PC += 2;
            PC += offset;
            continue;
        case 0x06: {
            part = PC[1];
            offset = PC[2];
            PC += 3;
            part <<= 8;
            PC = part + (PC + offset);
            continue;
        }
        case 0x07: {
            part = PC[1];
            unsigned int mid = PC[2];
            offset = PC[3];
            PC += 4;
            part <<= 16;
            mid <<= 8;
            part = offset + part;
            PC = part + (PC + mid);
            continue;
        }
        case 0x01:
        case 0x02:
        case 0x03:
        case 0x04: {
            int shift = command;
            hkVector4 origin;
            origin.set((hkReal)(unsigned int)PC[1], (hkReal)(unsigned int)PC[2], (hkReal)(unsigned int)PC[3], 0.0f);
            hkReal scale = (hkReal)(1 << shift);
            hkVector4 scale4;
            scale4.setAll(scale);
            ray[0].sub4(origin);
            ray[1].sub4(origin);
            ray[0].setMul4(ray[0], scale4);
            ray[1].setMul4(ray[1], scale4);
            stackQuery.m_offset.setAdd4(query->m_offset, origin);
            stackQuery.m_offset.setMul4(stackQuery.m_offset, scale4);
            stackQuery.unk24 = query->unk24 + shift;
            stackQuery.m_scale = query->m_scale * scale;
            stackQuery.m_extents.setMul4(scale, query->m_extents);
            stackQuery.m_extentSum = query->m_extentSum * scale;
            stackQuery.unk30 = query->unk30;
            stackQuery.unk2C = query->unk2C;
            query = &stackQuery;
            PC += 4;
            continue;
        }
        case 0x50:
            offset = PC[1];
            goto terminal;
        case 0x51:
            offset = PC[2];
            part = PC[1];
            part <<= 8;
            offset += part;
            goto terminal;
        case 0x52:
            offset = PC[1];
            offset <<= 16;
            part = PC[2];
            part <<= 8;
            part += PC[3];
            offset += part;
            goto terminal;
        case 0x53:
            offset = PC[1];
            offset <<= 24;
            part = PC[2];
            part <<= 16;
            offset += part;
            offset += PC[4];
            part = PC[3];
            part <<= 8;
            offset += part;
            goto terminal;
        case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
            offset = command - 0x30;
        terminal:
            offset += query->unk2C;
            AabbCastVirtualMachine_addHit(vm, offset);
            return;
        case 0x09: {
            unsigned int v = PC[1];
            if (query != &stackQuery) {
                stackQuery = *query;
                query = &stackQuery;
            }
            PC += 2;
            stackQuery.unk2C += v;
            continue;
        }
        case 0x0A: {
            unsigned int v = (PC[1] << 8) + PC[2];
            if (query != &stackQuery) {
                stackQuery = *query;
                query = &stackQuery;
            }
            PC += 3;
            stackQuery.unk2C += v;
            continue;
        }
        case 0x0B: {
            unsigned int v = (PC[1] << 24) + (PC[2] << 16) + (PC[3] << 8) + PC[4];
            if (query != &stackQuery) {
                stackQuery = *query;
                query = &stackQuery;
            }
            stackQuery.unk2C = v;
            PC += 5;
            continue;
        }
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
            (&stackQuery.unk30)[command - 0x60] = PC[1];
            PC += 2;
        propertyCopy: {
            int property = stackQuery.unk30;
            if (query != &stackQuery) {
                stackQuery = *query;
                query = &stackQuery;
            }
            stackQuery.unk30 = property;
            continue;
        }
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
            (&stackQuery.unk30)[command - 0x64] = (PC[1] << 8) + PC[2];
            PC += 3;
            goto propertyCopy;
        case 0x68:
        case 0x69:
        case 0x6A:
        case 0x6B:
            (&stackQuery.unk30)[command - 0x68] = (PC[1] << 24) + (PC[2] << 16) + (PC[3] << 8) + PC[4];
            PC += 5;
            goto propertyCopy;
        default: {
            char buf[0x200];
            hkOstream os(buf, 0x200, hkBool(true));
            os << "Unknown command - This mopp data has been corrupted (check for memory trashing), or an "
                  "hkMoppBvTreeShape has been pointed at invalid mopp data.\n";
            hkError::getInstance().message(3, 0x1298FEDD, buf, "hkMoppAabbCastVirtualMachine.cpp", 455);
            continue;
        }
        case 0x00:
            return;
        }
    }
}
// QRFN-END

// fn_80322590 (map name aabbCast): checks the product key once, records the cast, then queries the MOPP tree with
// the ray from the cast's start to its end and the half extents, both in the code's integer space.
// TODO: clean up: fn_ names and the raw layouts of the machine, its input and the query; the castBody and w locals
// are match-only.
extern "C" void fn_80322590(AabbCastVirtualMachine* vm, const AabbCastInput& input, void* castCollector,
                            void* startCollector) {
    if (!(bool)s_hkMoppAabbCastVirtualMachine_unk) {
        s_hkMoppAabbCastVirtualMachine_unk = fn_8029F0C8(4);
        if (!(bool)s_hkMoppAabbCastVirtualMachine_unk) {
            return;
        }
    }
    vm->m_input = &input;
    const hkCdBody* castBody = input.m_castBody;
    vm->m_code = ((const hkMoppBvTreeShape*)input.m_moppBody->m_shape)->getMoppCode();
    vm->m_castCollector = castCollector;
    vm->m_startCollector = startCollector;
    vm->m_castObjectType = castBody->m_shape->getType();
    vm->m_earlyOutHitFraction = 1.0f;
    vm->m_hitFraction = 1.0f;
    const u8* code = (const u8*)vm->m_code->m_data.m_data;
    struct Ray {
        hkVector4 m_p[2];
        Ray() {}
    } r;
    AabbCastQuery query;
    query.m_offset.setZero4();
    hkReal w = vm->m_code->m_info.w;
    vm->m_ItoFScale = 1.0f / w;
    hkSimdReal scale = vm->m_code->m_info.w / 65536.0f;
    query.m_scale = scale;
    query.m_extents.setMul4(scale, input.m_halfExtents);
    hkReal sum = input.m_halfExtents.x + input.m_halfExtents.y + input.m_halfExtents.z;
    // MATCH-ONLY: the factor bound to a reference keeps the operand order of the multiply.
    const hkReal& three = 3.0f;
    query.m_extentSum = sum * three;
    r.m_p[0].setSub4(input.m_from, vm->m_code->m_info);
    r.m_p[1].setSub4(input.m_to, vm->m_code->m_info);
    r.m_p[0].mul4(scale);
    r.m_p[1].mul4(scale);
    query.unk2C = 0;
    query.unk24 = 0;
    query.unk30 = 0;
    fn_8032117C(vm, &query, code, r.m_p);
}
} // namespace hkMoppAabbCast
