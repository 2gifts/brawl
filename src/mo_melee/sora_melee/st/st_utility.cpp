#include <gr/collision/gr_collision.h>
#include <gr/collision/gr_collision_raycheck.h>
#include <mt/mt_coll2d.h>
#include <st/st_utility.h>
#include <types.h>

// TODO: clean up - the two raycheck members are called through their main.dol stand-in names (grCollisionRaycheck::raycheck and
// ::raycheck1 sit at 0x80138348 and 0x8013848C, which have no names in the symbol map), and the ray is a local view with the same
// layout as clRay2D (its constructor stays out of line in the header; here the original inlines it).
struct stRayView {
    Vec2f m_pos;
    Vec2f m_vec;
    stRayView(const Vec2f& pos, const Vec2f& vec) : m_pos(pos), m_vec(vec) { }
};
extern "C" {
bool raycheck__19grCollisionRaycheckFPC7clRay2D(grCollisionRaycheck* check, stRayView* ray);
bool fn_8013848C(grCollisionRaycheck* check, stRayView* ray, grCollision* collision);
}

// Builds the ray from a start and a vector (planar part only) and casts it, against one collision or against all enabled ones.
static inline bool castRay(grCollisionRaycheck& check, Vec3f* pos, Vec3f* dir, bool unk41, grCollision* collision, bool unk40, u8 targetMask) {
    Vec2f vec;
    vec.m_x = dir->m_x;
    vec.m_y = dir->m_y;
    Vec2f start;
    start.m_x = pos->m_x;
    start.m_y = pos->m_y;
    stRayView ray(start, vec);
    check.m_unk12 = targetMask;
    check.m_unk40 = unk40;
    check.m_unk41 = unk41;
    if (collision != NULL) {
        return fn_8013848C(&check, &ray, collision);
    }
    return raycheck__19grCollisionRaycheckFPC7clRay2D(&check, &ray);
}

bool stRayCheck(Vec3f* pos, Vec3f* dir, bool unk41, grCollision* collision, bool unk40, u8 targetMask) {
    grCollisionRaycheck check;
    return castRay(check, pos, dir, unk41, collision, unk40, targetMask);
}

bool stRayCheck(Vec3f* pos, Vec3f* dir, Vec3f* outHitPos, Vec3f* outCollNormalVec, bool unk41, grCollision* collision, bool unk40, u8 targetMask) {
    grCollisionRaycheck check;
    bool hit = castRay(check, pos, dir, unk41, collision, unk40, targetMask);
    if (hit) {
        float outHitPosY = check.m_hitPos.m_y;
        float outHitPosX = check.m_hitPos.m_x;
        outHitPos->m_x = outHitPosX;
        outHitPos->m_y = outHitPosY;
        outHitPos->m_z = 0.0f;
        float outCollNormalVecY = check.m_hitNormal.m_y;
        float outCollNormalVecX = check.m_hitNormal.m_x;
        outCollNormalVec->m_x = outCollNormalVecX;
        outCollNormalVec->m_y = outCollNormalVecY;
        outCollNormalVec->m_z = 0.0f;
    }
    return hit;
}

bool stRayCheck(Vec3f* pos, Vec3f* dir, int* lineId, Vec3f* outHitPos, Vec3f* outCollNormalVec, bool unk41, bool unk40, u8 targetMask) {
    grCollisionRaycheck check;
    bool hit = castRay(check, pos, dir, unk41, NULL, unk40, targetMask);
    if (hit) {
        *lineId = check.m_unk3C;
        float outHitPosY = check.m_hitPos.m_y;
        float outHitPosX = check.m_hitPos.m_x;
        outHitPos->m_x = outHitPosX;
        outHitPos->m_y = outHitPosY;
        outHitPos->m_z = 0.0f;
        float outCollNormalVecY = check.m_hitNormal.m_y;
        float outCollNormalVecX = check.m_hitNormal.m_x;
        outCollNormalVec->m_x = outCollNormalVecX;
        outCollNormalVec->m_y = outCollNormalVecY;
        outCollNormalVec->m_z = 0.0f;
    }
    return hit;
}
