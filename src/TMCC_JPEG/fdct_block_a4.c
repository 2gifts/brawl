#include <TMCC_JPEG/tmcc_jpeg_encoder.h>
#include <string.h>

// BYTES: original emits out-of-line local calls and stmw/lmw prologues
#pragma auto_inline off
#pragma use_lmw_stmw on

void fn_8026BBF0(s8* src, int* dst, int stride) {
    int tmp[64];
    int i;
    int s0;
    int z2;
    int t0;
    int t11;
    int* s;
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    int t6;
    int t7;
    int z3;
    int t10;
    int t12;
    int t13;
    int s1;
    int s2;
    int z1;
    u8* in;
    int z4;
    int z11;
    int z13;
    int* out;
    int* d;

    in = (u8*)src;
    out = tmp;
    for (i = 0; i < 8; i++) {
        t0 = in[0] + in[7];
        t7 = in[0] - in[7];
        t1 = in[1] + in[6];
        t6 = in[1] - in[6];
        t2 = in[2] + in[5];
        t5 = in[2] - in[5];
        t3 = in[3] + in[4];
        t4 = in[3] - in[4];
        s0 = t4 + t5;
        t10 = t0 + t3;
        s1 = t5 + t6;
        t11 = t1 + t2;
        t12 = t1 - t2;
        t13 = t0 - t3;
        z1 = ((t13 + t12) * 0x2D41) >> 14;
        out[0] = t10 + t11 - 1024;
        out[32] = t10 - t11;
        out[16] = t13 + z1;
        out[48] = t13 - z1;
        s2 = t6 + t7;
        z2 = (s0 * 0x3B21 - s2 * 0x187E) >> 14;
        z4 = (s2 * 0x3B21 + s0 * 0x187E) >> 14;
        z3 = (s1 * 0x2D41) >> 14;
        z11 = t7 + z3;
        z13 = t7 - z3;
        out[8] = z11 + z4;
        out[56] = z11 - z4;
        out[24] = z13 - z2;
        out[40] = z13 + z2;
        in += stride;
        out++;
    }

    s = tmp;
    d = dst;
    for (i = 0; i < 8; i++) {
        t0 = s[0] + s[7];
        t7 = s[0] - s[7];
        t1 = s[1] + s[6];
        t6 = s[1] - s[6];
        t2 = s[2] + s[5];
        t5 = s[2] - s[5];
        t12 = t1 - t2;
        t3 = s[3] + s[4];
        t13 = t0 - t3;
        t4 = s[3] - s[4];
        s2 = t6 + t7;
        s1 = t5 + t6;
        s0 = t4 + t5;
        t10 = t0 + t3;
        t11 = t1 + t2;
        z1 = ((t13 + t12) * 0x2D41) >> 14;
        d[0] = t10 + t11;
        d[32] = t10 - t11;
        d[16] = t13 + z1;
        d[48] = t13 - z1;
        z2 = (s0 * 0x22A3 + (s0 - s2) * 0x187E) >> 14;
        z4 = (s2 * 0x539F + (s0 - s2) * 0x187E) >> 14;
        z3 = (s1 * 0x2D41) >> 14;
        z11 = t7 + z3;
        z13 = t7 - z3;
        d[40] = z13 + z2;
        d[24] = z13 - z2;
        d[8] = z11 + z4;
        d[56] = z11 - z4;
        s += 8;
        d++;
    }
}

void fn_8026BDE8(s8* src, int* dst, int stride) {
    int tmp[64];
    int i;
    int s0;
    int z2;
    int t0;
    int t10;
    int* s;
    int t1;
    int t2;
    int t3;
    int t4;
    int t12;
    int t6;
    int t7;
    int z3;
    int t11;
    int t5;
    int t13;
    int s1;
    int s2;
    int z1;
    s8* in;
    int z4;
    int z11;
    int z13;
    int* d;
    int* out;

    in = src;
    out = tmp;
    for (i = 0; i < 8; i++) {
        t0 = in[0] + in[7];
        t7 = in[0] - in[7];
        t1 = in[1] + in[6];
        t6 = in[1] - in[6];
        t2 = in[2] + in[5];
        t5 = in[2] - in[5];
        t3 = in[3] + in[4];
        t4 = in[3] - in[4];
        s0 = t4 + t5;
        t10 = t0 + t3;
        s1 = t5 + t6;
        t11 = t1 + t2;
        t12 = t1 - t2;
        t13 = t0 - t3;
        z1 = ((t13 + t12) * 0x2D41) >> 14;
        out[0] = t10 + t11;
        out[32] = t10 - t11;
        out[16] = t13 + z1;
        out[48] = t13 - z1;
        s2 = t6 + t7;
        z2 = (s0 * 0x3B21 - s2 * 0x187E) >> 14;
        z4 = (s2 * 0x3B21 + s0 * 0x187E) >> 14;
        z3 = (s1 * 0x2D41) >> 14;
        z11 = t7 + z3;
        z13 = t7 - z3;
        out[8] = z11 + z4;
        out[56] = z11 - z4;
        out[24] = z13 - z2;
        out[40] = z13 + z2;
        in += stride;
        out++;
    }

    s = tmp;
    d = dst;
    for (i = 0; i < 8; i++) {
        t0 = s[0] + s[7];
        t7 = s[0] - s[7];
        t1 = s[1] + s[6];
        t6 = s[1] - s[6];
        t2 = s[2] + s[5];
        t5 = s[2] - s[5];
        t12 = t1 - t2;
        t3 = s[3] + s[4];
        t13 = t0 - t3;
        t4 = s[3] - s[4];
        s2 = t6 + t7;
        s1 = t5 + t6;
        s0 = t4 + t5;
        t10 = t0 + t3;
        t11 = t1 + t2;
        z1 = ((t13 + t12) * 0x2D41) >> 14;
        d[0] = t10 + t11;
        d[32] = t10 - t11;
        d[16] = t13 + z1;
        d[48] = t13 - z1;
        z2 = (s0 * 0x22A3 + (s0 - s2) * 0x187E) >> 14;
        z4 = (s2 * 0x539F + (s0 - s2) * 0x187E) >> 14;
        z3 = (s1 * 0x2D41) >> 14;
        z11 = t7 + z3;
        z13 = t7 - z3;
        d[40] = z13 + z2;
        d[24] = z13 - z2;
        d[8] = z11 + z4;
        d[56] = z11 - z4;
        s += 8;
        d++;
    }
}
