// Havok translation unit hkTriangleUtil.o (main.dol 0x802D7260-0x802D7578).
// Functions in address order:
//   0x802D7260   792  isDegenerate

#include <havok/hkBase.h>
#include <havok/hkVector4.h>

struct hkTriangleUtil {
    static hkBool isDegenerate(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkReal tolerance);
};

// Draft (about 50%): register allocation differs (the target saves f15 too).
// A triangle is degenerate when the normal from either corner is too short, or when two edges are parallel.
hkBool hkTriangleUtil::isDegenerate(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkReal tolerance) {
    hkVector4 ab;
    ab.setSub4(a, b);
    hkVector4 ac;
    ac.setSub4(a, c);
    hkVector4 normalA;
    normalA.setCross(ab, ac);
    hkVector4 ba;
    ba.setSub4(b, a);
    hkVector4 bc;
    bc.setSub4(b, c);
    hkVector4 normalB;
    normalB.setCross(ba, bc);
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
