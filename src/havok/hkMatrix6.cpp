// hkMatrix6.o (main.dol 0x80283EB4-0x80284DB0)
// 6x6 matrix helpers, which is just a 2x2 grid of hkMatrix3 blocks. the solver uses these.
// everything here is checked against the asm
//   0x80283EB4   908  hkMatrix6Sub
//   0x80284240   360  hkMatrix6SetMul
//   0x802843A8   620  hkMatrix6SetMulV
//   0x80284614    92  hkMatrix6SetTranspose
//   0x80284670     4  hkMatrix6SetInvert
//   0x80284674  1852  hkMatrix6::setInvert
#include <havok/hkMatrix6.h>

// each hkMatrix3 is 3 columns of 4 floats, so treat a block as 3 hkVector4s
static inline hkVector4* cols(hkMatrix3& m) { return &m.m_col0; }
static inline const hkVector4* cols(const hkMatrix3& m) { return &m.m_col0; }

// a -= b, all 12 floats (yes the w lanes too, the asm does them)
static inline void subBlock(hkMatrix3& a, const hkMatrix3& b) {
    cols(a)[0].sub4(cols(b)[0]);
    cols(a)[1].sub4(cols(b)[1]);
    cols(a)[2].sub4(cols(b)[2]);
}

// a += b, same deal
static inline void addBlock(hkMatrix3& a, const hkMatrix3& b) {
    cols(a)[0].add4(cols(b)[0]);
    cols(a)[1].add4(cols(b)[1]);
    cols(a)[2].add4(cols(b)[2]);
}

// out = m * v on xyz, w gets zeroed (the asm stores a 0.0f constant there)
// BYTES: the vector lanes are hkSimdReal (copy propagation stays off) and the matrix is read through (row).
static inline void setMul3(hkVector4& out, const hkMatrix3& m, const hkVector4& v) {
    hkSimdReal v0 = v.x;
    hkSimdReal v1 = v.y;
    hkSimdReal v2 = v.z;
    out.x = v0 * m.m_col0(0) + v1 * m.m_col1(0) + v2 * m.m_col2(0);
    out.y = v0 * m.m_col0(1) + v1 * m.m_col1(1) + v2 * m.m_col2(1);
    out.z = v0 * m.m_col0(2) + v1 * m.m_col1(2) + v2 * m.m_col2(2);
    out.w = 0.0f;
}

// hkVector8 is basically two hkVector4s back to back, linear first then angular
static inline hkVector4& lin(hkVector8& v) { return *reinterpret_cast<hkVector4*>(&v.m_v[0]); }
static inline hkVector4& ang(hkVector8& v) { return *reinterpret_cast<hkVector4*>(&v.m_v[4]); }
static inline const hkVector4& lin(const hkVector8& v) { return *reinterpret_cast<const hkVector4*>(&v.m_v[0]); }
static inline const hkVector4& ang(const hkVector8& v) { return *reinterpret_cast<const hkVector4*>(&v.m_v[4]); }

// 6-vector product: lin = a00*b.lin + a01*b.ang, ang = a10*b.lin + a11*b.ang
// HYPOTHESIS: an inline (Havok's hkVector8::_setMul6) that hkMatrix6SetMulV only wraps.
static inline void setMul6(hkVector8& out, const hkMatrix6& a, const hkVector8& b) {
    hkVector4 tmp[2];

    setMul3(tmp[0], a.m_m[0][0], lin(b));
    setMul3(lin(out), a.m_m[0][1], ang(b));

    setMul3(tmp[1], a.m_m[1][0], lin(b));
    setMul3(ang(out), a.m_m[1][1], ang(b));

    lin(out).add4(tmp[0]);
    ang(out).add4(tmp[1]);
}

// dst += r * src on all four lanes
static inline void addMul4(hkVector4& dst, hkReal r, const hkVector4& src) {
    dst.x += r * src.x;
    dst.y += r * src.y;
    dst.z += r * src.z;
    dst.w += r * src.w;
}

inline void hkMatrix6::sub(const hkMatrix6& other) {
    subBlock(m_m[0][0], other.m_m[0][0]);
    subBlock(m_m[0][1], other.m_m[0][1]);
    subBlock(m_m[1][0], other.m_m[1][0]);
    subBlock(m_m[1][1], other.m_m[1][1]);
}

// this = a * b, one block at a time: m[i][j] = a[i][0]*b[0][j] + a[i][1]*b[1][j]
inline void hkMatrix6::setMul(const hkMatrix6& a, const hkMatrix6& b) {
    // BYTES: aligning the matrix temporary keeps the block additions in the original register order.
    hkMatrix3 tmp __attribute__((aligned(16)));
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            hkMatrix3_setMulMat3Mat3(&tmp, &a.m_m[i][0], &b.m_m[0][j]);
            hkMatrix3_setMulMat3Mat3(&m_m[i][j], &a.m_m[i][1], &b.m_m[1][j]);
            addBlock(m_m[i][j], tmp);
        }
    }
}

// diagonal blocks transpose in place, the two off-diagonal ones swap places
inline void hkMatrix6::setTranspose(const hkMatrix6& other) {
    m_m[0][0].setTranspose(other.m_m[0][0]);
    m_m[0][1].setTranspose(other.m_m[1][0]);
    m_m[1][0].setTranspose(other.m_m[0][1]);
    m_m[1][1].setTranspose(other.m_m[1][1]);
}

extern "C" {

#pragma push
#pragma opt_propagation off
void hkMatrix6Sub(hkMatrix6& out, const hkMatrix6& b) {
    out.sub(b);
}
#pragma pop

void hkMatrix6SetMul(hkMatrix6& out, const hkMatrix6& a, const hkMatrix6& b) {
    out.setMul(a, b);
}

void hkMatrix6SetMulV(hkVector8& out, const hkMatrix6& a, const hkVector8& b) {
    setMul6(out, a, b);
}

void hkMatrix6SetTranspose(hkMatrix6& out, const hkMatrix6& in) {
    out.setTranspose(in);
}

void hkMatrix6SetInvert(hkMatrix6& out, const hkMatrix6& in) {
    out.setInvert(in);
}

}  // extern "C"

// gauss-jordan on the columns: scale a column so its diagonal is 1, then use it to wipe that row out
// of every other column. do the same moves on the identity and you end up with the inverse.
// there is no check for a zero diagonal in the asm, so none here
// the identity, block by block (the zero temporaries of the four blocks sit on the stack in this order)
static inline void setIdentity6(hkMatrix6& m) {
    m.m_m[0][0].setIdentity();
    m.m_m[0][1].setZero();
    m.m_m[1][0].setZero();
    m.m_m[1][1].setIdentity();
}

void hkMatrix6::setInvert(const hkMatrix6& tmpIn) {
    // The source is worked on in an aligned copy. HYPOTHESIS: the named reference to the argument.
    hkMatrix6& out = *this;
    const hkMatrix6& src = tmpIn;
    hkMatrix6 in __attribute__((aligned(16))) = src;

    setIdentity6(out);

    for (int row2 = 0; row2 < 2; row2++) {
        for (int row3 = 0; row3 < 3; row3++) {
            hkReal multiplier = 1.0f / in.m_m[row2][row2].getColumn(row3)(row3);

            in.m_m[0][row2].getColumn(row3).mul4(multiplier);
            in.m_m[1][row2].getColumn(row3).mul4(multiplier);
            out.m_m[0][row2].getColumn(row3).mul4(multiplier);
            out.m_m[1][row2].getColumn(row3).mul4(multiplier);

            for (int col2 = 0; col2 < 2; col2++) {
                for (int col3 = 0; col3 < 3; col3++) {
                    if (col2 != row2 || col3 != row3) {
                        hkReal m = -in.m_m[row2][col2].getColumn(col3)(row3);

                        addMul4(in.m_m[0][col2].getColumn(col3), m, in.m_m[0][row2].getColumn(row3));
                        addMul4(in.m_m[1][col2].getColumn(col3), m, in.m_m[1][row2].getColumn(row3));
                        addMul4(out.m_m[0][col2].getColumn(col3), m, out.m_m[0][row2].getColumn(row3));
                        addMul4(out.m_m[1][col2].getColumn(col3), m, out.m_m[1][row2].getColumn(row3));
                    }
                }
            }
        }
    }
}
