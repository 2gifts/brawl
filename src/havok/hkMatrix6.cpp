// hkMatrix6.o (main.dol 0x80283EB4-0x80284DB0)
// 6x6 matrix helpers, which is just a 2x2 grid of hkMatrix3 blocks. the solver uses these.
// everything here is checked against the asm
//   0x80283EB4   908  hkMatrix6Sub
//   0x80284240   360  hkMatrix6SetMul
//   0x802843A8   620  hkMatrix6SetMulV
//   0x80284614    92  hkMatrix6SetTranspose
//   0x80284670  1856  hkMatrix6SetInvert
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
static inline void setMul3(hkVector4& out, const hkMatrix3& m, const hkVector4& v) {
    // TODO: clean up (85.4: FPR numbering; the aligned local only switches copy propagation off).
    int dummy __attribute__((aligned(16))) = 0;
    const float* e = &m.m_col0.x;
    out.x = v.x * e[0] + v.y * e[4] + v.z * e[8];
    out.y = v.x * e[1] + v.y * e[5] + v.z * e[9];
    out.z = v.x * e[2] + v.y * e[6] + v.z * e[10];
    out.w = 0.0f;
}

// hkVector8 is basically two hkVector4s back to back, linear first then angular
static inline hkVector4& lin(hkVector8& v) { return *reinterpret_cast<hkVector4*>(&v.m_v[0]); }
static inline hkVector4& ang(hkVector8& v) { return *reinterpret_cast<hkVector4*>(&v.m_v[4]); }
static inline const hkVector4& lin(const hkVector8& v) { return *reinterpret_cast<const hkVector4*>(&v.m_v[0]); }
static inline const hkVector4& ang(const hkVector8& v) { return *reinterpret_cast<const hkVector4*>(&v.m_v[4]); }

// dst += r * src on all four lanes
static inline void addMul4(hkVector4& dst, hkReal r, const hkVector4& src) {
    dst.x += r * src.x;
    dst.y += r * src.y;
    dst.z += r * src.z;
    dst.w += r * src.w;
}

void hkMatrix6::sub(const hkMatrix6& other) {
    subBlock(m_m[0][0], other.m_m[0][0]);
    subBlock(m_m[0][1], other.m_m[0][1]);
    subBlock(m_m[1][0], other.m_m[1][0]);
    subBlock(m_m[1][1], other.m_m[1][1]);
}

// this = a * b, one block at a time: m[i][j] = a[i][0]*b[0][j] + a[i][1]*b[1][j]
void hkMatrix6::setMul(const hkMatrix6& a, const hkMatrix6& b) {
    // TODO: clean up (the aligned local only switches copy propagation off, as in the original).
    int dummy __attribute__((aligned(16))) = 0;
    hkMatrix3 tmp;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            hkMatrix3_setMulMat3Mat3(&tmp, &a.m_m[i][0], &b.m_m[0][j]);
            hkMatrix3_setMulMat3Mat3(&m_m[i][j], &a.m_m[i][1], &b.m_m[1][j]);
            addBlock(m_m[i][j], tmp);
        }
    }
}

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
    // TODO: clean up (95.2: register numbering in the loops; the frame is 0x10 bigger). The aligned local only
    // switches copy propagation off, which keeps the row bases and indices in registers as in the original.
    int dummy __attribute__((aligned(16))) = 0;
    hkMatrix6& out = *this;
    hkMatrix6 in = tmpIn;
    hkMatrix3* in0 = in.m_m[0];
    hkMatrix3* in1 = in.m_m[1];
    hkMatrix3* out0 = out.m_m[0];
    hkMatrix3* out1 = out.m_m[1];

    setIdentity6(out);

    for (int row2 = 0; row2 < 2; row2++) {
        for (int row3 = 0; row3 < 3; row3++) {
            hkReal multiplier = 1.0f / (&cols(in.m_m[row2][row2])[row3].x)[row3];

            cols(in0[row2])[row3].mul4(multiplier);
            cols(in1[row2])[row3].mul4(multiplier);
            cols(out0[row2])[row3].mul4(multiplier);
            cols(out1[row2])[row3].mul4(multiplier);

            for (int col2 = 0; col2 < 2; col2++) {
                for (int col3 = 0; col3 < 3; col3++) {
                    if (col2 != row2 || col3 != row3) {
                        hkReal m = -(&cols(in.m_m[row2][col2])[col3].x)[row3];

                        addMul4(cols(in0[col2])[col3], m, cols(in0[row2])[row3]);
                        addMul4(cols(in1[col2])[col3], m, cols(in1[row2])[row3]);
                        addMul4(cols(out0[col2])[col3], m, cols(out0[row2])[row3]);
                        addMul4(cols(out1[col2])[col3], m, cols(out1[row2])[row3]);
                    }
                }
            }
        }
    }
}

// diagonal blocks transpose in place, the two off-diagonal ones swap places
void hkMatrix6::setTranspose(const hkMatrix6& other) {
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

// 6-vector version: lin = a00*b.lin + a01*b.ang, ang = a10*b.lin + a11*b.ang
void hkMatrix6SetMulV(hkVector8& out, const hkMatrix6& a, const hkVector8& b) {
    hkVector4 tmp[2];

    setMul3(tmp[0], a.m_m[0][0], lin(b));
    setMul3(lin(out), a.m_m[0][1], ang(b));

    setMul3(tmp[1], a.m_m[1][0], lin(b));
    setMul3(ang(out), a.m_m[1][1], ang(b));

    lin(out).add4(tmp[0]);
    ang(out).add4(tmp[1]);
}

void hkMatrix6SetTranspose(hkMatrix6& out, const hkMatrix6& in) {
    out.setTranspose(in);
}

void hkMatrix6SetInvert(hkMatrix6& out, const hkMatrix6& in) {
    out.setInvert(in);
}

}  // extern "C"
