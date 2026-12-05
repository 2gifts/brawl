// Havok translation unit hkTriangleUtil.o (main.dol 0x802D7260-0x802D7578).
// Functions in address order:
//   0x802D7260   792  isDegenerate

#include <havok/hkBase.h>
#include <havok/hkVector4.h>

struct hkTriangleUtil {
    static hkBool isDegenerate(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkReal tolerance);
};

// TODO: clean up: draft (99.8); the cross products are spelled out with reordered declarations (match-only);
// the z lane of normalA and its squared length still swap registers.
// A triangle is degenerate when the normal from either corner is too short, or when two edges are parallel.
hkBool hkTriangleUtil::isDegenerate(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkReal tolerance) {
    hkVector4 ab;
    ab.setSub4(a, b);
    hkVector4 ac;
    ac.setSub4(a, c);
    hkVector4 normalA;
    {
        hkReal cy, cx, cz;
        cx = ab.y * ac.z - ab.z * ac.y;
        cy = ab.z * ac.x - ab.x * ac.z;
        cz = ab.x * ac.y - ab.y * ac.x;
        normalA.set(cx, cy, cz, 0.0f);
    }
    hkVector4 ba;
    ba.setSub4(b, a);
    hkVector4 bc;
    bc.setSub4(b, c);
    hkVector4 normalB;
    {
        hkReal cz, cy, cx;
        cx = ba.y * bc.z - ba.z * bc.y;
        cy = ba.z * bc.x - ba.x * bc.z;
        cz = ba.x * bc.y - ba.y * bc.x;
        normalB.set(cx, cy, cz, 0.0f);
    }
    if (normalA.lengthSquared3() < tolerance || normalB.lengthSquared3() < tolerance) {
        return true;
    }
    hkVector4 e0;
    e0.setSub4(a, b);
    hkVector4 e1;
    e1.setSub4(c, b);
    hkReal len0 = e0.lengthSquared3();
    hkReal len1 = e1.lengthSquared3();
    hkReal d = e1.dot3(e0);
    hkReal p = len0 * len1;
    hkReal q = d * d;
    if (p - q == 0.0f) {
        return true;
    }
    return false;
}
