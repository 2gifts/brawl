#include <types.h>

// HYPOTHESIS: untyped placeholders for the zero-initialized .bss of this unit, sizes and order from the original layout.
unsigned char lbl_804F9FC0[0x14a0] __attribute__((aligned(8))) = { 0 };
unsigned char lbl_804FB460[0x40] __attribute__((aligned(8))) = { 0 };
// HYPOTHESIS: untyped placeholders for the zero-initialized .sbss of this unit, sizes and order from the original layout.
unsigned char lbl_805A0CA0[0x4] __attribute__((aligned(8))) = { 0 };
unsigned char lbl_805A0CA4[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A0CA8[0x8] __attribute__((aligned(4))) = { 0 };
typedef struct { u32 x, y; } Pair;
Pair lbl_805A0CB0 = { 0, 0 };
unsigned char lbl_805A0CB8[0x4] __attribute__((aligned(4))) = { 0 };
unsigned char lbl_805A0CBC[0x4] __attribute__((aligned(4))) = { 0 };

// TODO: clean up, give variables real names
extern int lbl_8059ED5C;
extern int lbl_8059ED60;

void fn_8022555C(char a, char b) {
    lbl_8059ED5C = a;
    lbl_8059ED60 = b;
}

extern unsigned char lbl_804F9FC0[];

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
void fn_80225570(int idx, float a, float b) {
    unsigned char* p = lbl_804F9FC0 + idx * 0x528;
    *(float*)(p + 0x9c) = a;
    *(float*)(p + 0xa0) = b;
}

// TODO: clean up, give variables real names
// HYPOTHESIS: per-channel KPAD state is 0x528 bytes; 0x520 is a DPD enable flag.
typedef struct { u8 pad[0x520]; u8 f520; u8 pad2[7]; } KPADChanFlags;
void fn_80228138(int arg0) {
    ((KPADChanFlags *)lbl_804F9FC0)[arg0].f520 = 0;
}

// TODO: clean up, give variables real names
void fn_80228154(int arg0) {
    ((KPADChanFlags *)lbl_804F9FC0)[arg0].f520 = 1;
}

// TODO: clean up, give variables real names
/* jj_80228448 */
extern unsigned char lbl_804F9FC0[];

void KPADiControlDpdCallback(int arg0, int arg1) {
    unsigned char *p;
    void (*fn)(int, int);

    p = lbl_804F9FC0 + arg0 * 0x528;
    if (arg1 == 0) {
        if (*(void (**)(int, int))(p + 0x4D8) != 0 && p[0x523] == 0) {
            p[0x523] = 1;
            fn = *(void (**)(int, int))(p + 0x4D8);
            fn(arg0, 1);
            p[0x522] = 0;
        }
    }
    p[0x51F] = 0;
}

/* jj_80225A88 */
extern double sqrt(float);
extern const float lbl_805A39E8;
extern const float lbl_805A39F8;
extern const float lbl_805A3A04;
extern float lbl_8059ED2C;
typedef struct { char pad0[0x54]; float x, y; char pad1[0x448]; float a, b, c; } Object;
// TODO: clean up, give variables real names
void calc_acc_vertical(Object *p) {
    float nx, oy, ox, t, t2;
    float sum = p->a * p->a + p->b * p->b;
    float x = (float)sqrt(sum);
    float y = -p->c;
    float len = (float)sqrt(sum + y * y);
    if (lbl_805A39E8 == len || len >= lbl_805A3A04) return;
    nx = x / len;
    y /= len;
    if (len > lbl_805A39F8) len = lbl_805A3A04 - len;
    ox = p->x;
    t = len * lbl_8059ED2C;
    oy = p->y;
    len *= t;
    nx -= ox;
    t2 = len;
    t2 *= nx;
    x = ox + t2;
    y = oy + len * (y - oy);
    len = (float)sqrt(x * x + y * y);
    if (lbl_805A39E8 != len) {
        p->x = x / len;
        p->y = y / len;
    }
}

/* jj_80227164 */
extern double sqrt(float);
extern const double lbl_805A3A08;
extern const float lbl_805A39E8;

// TODO: clean up, give variables real names
void clamp_stick_circle(float* out, int a, int b, int c, int d) {
    float fa = (float)a;
    float fb = (float)b;
    float fc = (float)c;
    float fd = (float)d;
    float len = (float)sqrt(fa * fa + fb * fb);
    if (len <= fc) {
        out[1] = lbl_805A39E8;
        out[0] = lbl_805A39E8;
    } else if (len >= fd) {
        out[0] = fa / len;
        out[1] = fb / len;
    } else {
        float t = (len - fc) / (fd - fc) / len;
        out[0] = fa * t;
        out[1] = fb * t;
    }
}

/* jj_802267B0 */
extern f32 lbl_8059ED58;

typedef struct Point {
    f32 x;
    f32 y;
    s8 flag8;
    s8 flag9;
    u8 pad[2];
} Point;

typedef struct Obj {
    u8 pad00[0x5E];
    s8 f5E;
    u8 pad5F[0xB0 - 0x5F];
    f32 fB0;
    f32 fB4;
    u8 padB8[0xC4 - 0xB8];
    Point pts[6];
    u8 pad10C[0x490 - 0x10C];
    f32 f490;
    f32 f494;
    f32 f498;
    u8 pad49C[0x4B8 - 0x49C];
    f32 f4B8;
    f32 f4BC;
} Obj;

// TODO: clean up, give variables real names
s32 select_1obj_continue(Obj* obj) {
    Point* outer;
    Point* inner;
    Point* bestA;
    Point* bestB;
    f32 best;
    f32 dx;
    f32 dy;
    f32 d2;
    f32 vx;
    f32 vy;
    f32 fx;
    f32 fy;
    f32 ty;

    best = lbl_8059ED58 * lbl_8059ED58;
    outer = &obj->pts[4];
    do {
        if (outer->flag8 == 0 && outer->flag9 == 0) {
            inner = &obj->pts[0];
            do {
                if (inner->flag8 == 0) {
                    dx = outer->x - inner->x;
                    dy = outer->y - inner->y;
                    d2 = dx * dx + dy * dy;
                    if (d2 < best) {
                        best = d2;
                        bestA = outer;
                        bestB = inner;
                    }
                }
                inner++;
            } while (inner < &obj->pts[4]);
        }
        outer++;
    } while (outer < &obj->pts[6]);

    if (best == lbl_8059ED58 * lbl_8059ED58) {
        return 0;
    }

    *bestA = *bestB;

    vx = obj->fB0 * obj->f4B8 + obj->fB4 * obj->f4BC;
    vy = obj->fB4 * obj->f4B8 - obj->fB0 * obj->f4BC;
    fx = obj->f490 * vx;
    obj->f494 = vx;
    fy = obj->f490 * vy;
    obj->f498 = vy;

    if (bestA == &obj->pts[4]) {
        obj->pts[5].x = bestA->x + fx;
        ty = bestA->y + fy;
        obj->pts[5].flag8 = 0;
        obj->pts[5].flag9 = -1;
        obj->pts[5].y = ty;
    } else {
        obj->pts[4].x = bestA->x - fx;
        ty = bestA->y - fy;
        obj->pts[4].flag8 = 0;
        obj->pts[4].flag9 = -1;
        obj->pts[4].y = ty;
    }

    if ((s8) obj->f5E < 0) {
        return -1;
    }
    return 1;
}

/* jj_80225760 */
#define Obj Obj_jj80225760

typedef struct Obj {
    u32 w0;
    u32 w4;
    u32 w8;
    u8 pad0C[0x60 - 0x0C];
    u32 w60;
    u32 w64;
    u32 w68;
    u8 pad6C[0x4CC - 0x6C];
    u16 h4cc;
    u16 h4ce;
    u16 h4d0;
    u16 h4d2;
    u16 h4d4;
    u16 h4d6;
} Obj;

void calc_button_repeat(Obj *o, u32 arg1, s32 arg2) {
    if (o->w4 != 0 || o->w8 != 0) {
        o->h4cc = 0;
        o->h4ce = o->h4d0;
        if (o->w4 != 0 && o->h4d2 != 0) {
            o->w0 |= 0x80000000;
        }
    } else if (o->w0 != 0) {
        u16 a;
        u16 r8;
        u32 b;
        a = o->h4cc + arg2;
        o->h4cc = a;
        if (a >= 0x9C40) {
            o->h4cc = a - 0x9C40;
        }
        r8 = o->h4cc;
        if (r8 >= o->h4ce) {
            o->w0 |= 0x80000000;
            b = o->h4ce + o->h4d2;
            o->h4ce = b;
            if (r8 >= 0x4E20) {
                o->h4cc = r8 - 0x4E20;
                o->h4ce = (u16)b - 0x4E20;
            }
        }
    }

    if (arg1 != 2) {
        return;
    }

    if (o->w64 != 0 || o->w68 != 0) {
        o->h4d4 = 0;
        o->h4d6 = o->h4d0;
        if (o->w64 != 0 && o->h4d2 != 0) {
            o->w60 |= 0x80000000;
        }
    } else if (o->w60 != 0) {
        u16 a;
        u16 r6;
        u32 b;
        a = o->h4d4 + arg2;
        o->h4d4 = a;
        if (a >= 0x9C40) {
            o->h4d4 = a - 0x9C40;
        }
        r6 = o->h4d4;
        if (r6 >= o->h4d6) {
            o->w60 |= 0x80000000;
            b = o->h4d6 + o->h4d2;
            o->h4d6 = b;
            if (r6 >= 0x4E20) {
                o->h4d4 = r6 - 0x4E20;
                o->h4d6 = (u16)b - 0x4E20;
            }
        }
    }
}
#undef Obj

/* jj_802265FC */
#define Obj Obj_jj802265FC
#define Point Point_jj802265FC
typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct Point {
    f32 x;
    f32 y;
    s8 flag8;
    s8 flag9;
    u8 pad[2];
} Point;

typedef struct Obj {
    u8 pad00[0xB0];
    f32 fB0;
    f32 fB4;
    u8 padB8[0xC4 - 0xB8];
    Point pts[6];
    u8 pad10C[0x4A0 - 0x10C];
    f32 f4A0;
    u8 pad4A4[0x4B8 - 0x4A4];
    f32 f4B8;
    f32 f4BC;
    u8 pad4C0[0x4F4 - 0x4C0];
    f32 f4F4;
    f32 f4F8;
    f32 f4FC;
    f32 f500;
} Obj;

s32 select_1obj_first(Obj* obj) {
    Point* p;
    f32 s[4];
    f32 offX;
    f32 offY;

    p = &obj->pts[0];

    offX = obj->fB0 * obj->f4B8 + obj->fB4 * obj->f4BC;
    offY = obj->fB4 * obj->f4B8 - obj->fB0 * obj->f4BC;
    offX *= obj->f4A0;
    offY *= obj->f4A0;

    do {
        if (p->flag8 == 0) {
            s[2] = p->x - offX;
            s[3] = p->y - offY;
            s[0] = p->x + offX;
            s[1] = p->y + offY;
            if (s[2] <= obj->f4F4 || s[2] >= obj->f4FC || s[3] <= obj->f4F8 || s[3] >= obj->f500) {
                if (s[0] > obj->f4F4 && s[0] < obj->f4FC && s[1] > obj->f4F8 && s[1] < obj->f500) {
                    obj->pts[5] = *p;
                    *(Vec2*)&obj->pts[4].x = *(Vec2*)&s[2];
                    obj->pts[4].flag8 = 0;
                    obj->pts[4].flag9 = -1;
                    return -1;
                }
            } else {
                if (s[0] <= obj->f4F4 || s[0] >= obj->f4FC || s[1] <= obj->f4F8 || s[1] >= obj->f500) {
                    obj->pts[4] = *p;
                    *(Vec2*)&obj->pts[5].x = *(Vec2*)&s[0];
                    obj->pts[5].flag8 = 0;
                    obj->pts[5].flag9 = -1;
                    return -1;
                }
            }
        }
        p++;
    } while (p < &obj->pts[4]);
    return 0;
}
#undef Point
#undef Obj

/* jj_802261EC */
#define Vec2 Vec2_jj802261EC
#pragma fp_contract off
extern float lbl_8059ED40;
extern const float lbl_8059ED48;
extern const float lbl_805A39E8;
extern const float lbl_805A39F8;
typedef struct 
{
  float x;
  float y;
  signed char flag;
  char pad[3];
} Elem;
typedef struct 
{
  float x;
  float y;
} Vec2;
inline static float dot2(const Vec2 *b, const Vec2 *a)
{
  return (a->x * b->x) + (a->y * b->y);
}

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
int select_2obj_first(void *base)
{
  float scale;
  float best = lbl_8059ED48;
  char *new_var;
  float threshold;
  Elem *new_var4[2];
  char *new_var2;
  Elem *outer = (Elem *) (((char *) base) + 0xC4);
  Elem *inner;
  Elem *best_first;
  Elem *best_second;
  char *new_var3;
  threshold = lbl_805A39E8;
  scale = lbl_805A39F8;
  new_var4[0] = (Elem *) (((char *) base) + 0xE8);
  do
  {
    if (outer->flag == 0)
    {
      new_var = (char *) base;
      inner = outer + 1;
      new_var4[1] = (Elem *) (new_var + 0xE8);
      do
      {
        if (inner->flag == 0)
        {
          float dy;
          float dx = inner->x - outer->x;
          dy = inner->y - outer->y;
          {
            float inverse = scale / ((float) sqrt((dx * dx) + (dy * dy)));
            float speed;
            Vec2 projection;
            dx *= inverse;
            new_var = (char *) base;
            dy *= inverse;
            new_var2 = new_var + 0xB4;
            new_var3 = new_var + 0xB4;
            projection.x = ((*((float *) (((char *) base) + 0xB0))) * dx) + ((*((float *) new_var3)) * dy);
            projection.y = ((*((float *) new_var2)) * dx) - ((*((float *) (new_var + 0xB0))) * dy);
            speed = (*((float *) (((char *) base) + 0x510))) * inverse;
            if ((!(speed <= (*((float *) (new_var + 0x514))))) && (!(speed >= lbl_8059ED40)))
            {
              float value = dot2(&projection, (Vec2 *) (new_var + 0x4B8));
              if (value < threshold)
              {
                float magnitude = -value;
                if (magnitude > best)
                {
                  best = magnitude;
                  best_first = inner;
                  best_second = outer;
                }
              }
              else
                if (value > best)
              {
                best = value;
                best_first = outer;
                best_second = inner;
              }
            }
          }
        }
        inner++;
      }
      while (inner <= new_var4[1]);
    }
    outer++;
  }
  while (outer < new_var4[0]);
  if (best == lbl_8059ED48)
  {
    return 0;
  }
  *((Elem *) (((char *) base) + 0xF4)) = *best_first;
  *((Elem *) (new_var + 0x100)) = *best_second;
  return 2;
}
#undef Vec2

/* jj_8022728C */
#define lbl_805A39E8 (*(float*)&lbl_805A39E8)
#define lbl_805A39F8 (*(float*)&lbl_805A39F8)

// TODO: clean up, give variables real names
void clamp_stick_cross(float *out, int x, int y, int min, int max)
{
    float a, b, len;
    if (x < 0) {
        int v = -x;
        if (v <= min)
            out[0] = lbl_805A39E8;
        else if (v >= max)
            out[0] = lbl_805A39F8;
        else
            out[0] = (float)-(x + min) / (float)(max - min);
        out[0] = -out[0];
    } else if (x <= min)
        out[0] = lbl_805A39E8;
    else if (x >= max)
        out[0] = lbl_805A39F8;
    else
        out[0] = (float)(x - min) / (float)(max - min);
    if (y < 0) {
        int v = -y;
        if (v <= min)
            out[1] = lbl_805A39E8;
        else if (v >= max)
            out[1] = lbl_805A39F8;
        else
            out[1] = (float)-(y + min) / (float)(max - min);
        out[1] = -out[1];
    } else if (y <= min)
        out[1] = lbl_805A39E8;
    else if (y >= max)
        out[1] = lbl_805A39F8;
    else
        out[1] = (float)(y - min) / (float)(max - min);
    a = out[0];
    b = out[1];
    if (a * a + b * b > lbl_805A39F8) {
        len = (float)sqrt(a * a + b * b);
        out[0] = out[0] / len;
        out[1] = out[1] / len;
    }
}
#undef lbl_805A39E8
#undef lbl_805A39F8

// TODO: clean up, replace the raw offset accesses with a struct with named fields and give variables real names
typedef struct { u32 x, y, z; } Triple;
extern f32 lbl_8059ED30;
extern u16 lbl_8059ED38;
extern f32 lbl_8059ED3C, lbl_8059ED44;
extern const f32 lbl_805A39E8, lbl_805A39F4, lbl_805A39F8, lbl_805A39FC, lbl_805A3A00;
#pragma opt_unroll_loops off
void reset_kpad(void *arg0) {
    u8 *p = arg0;
    f32 temp_f1 = *(f32 *)(p + 0xA4);
    f32 z = lbl_805A39E8;
    f32 q = lbl_805A3A00;
    f32 n = lbl_805A39FC;
    f32 v = lbl_805A39F8;
    f32 m = lbl_805A39F4;
    f32 temp_f0;
    f32 cb;
    u8 *var_r29, *var_r5;
    *(u8 *)(p + 0x51D) = 0;
    *(f32 *)(p + 0x4F4) = m + lbl_8059ED3C;
    *(f32 *)(p + 0x4FC) = v - lbl_8059ED3C;
    *(f32 *)(p + 0x4F8) = n + lbl_8059ED3C;
    *(f32 *)(p + 0x500) = q - lbl_8059ED3C;
    *(f32 *)(p + 0x504) = v / lbl_8059ED44;
    *(f32 *)(p + 0x508) = m / lbl_8059ED44;
    *(f32 *)(p + 0x50C) = lbl_8059ED30 * lbl_8059ED30;
    *(f32 *)(p + 0x514) = *(f32 *)lbl_805A0CBC;
    cb = *(f32 *)lbl_805A0CB8;
    temp_f0 = cb / temp_f1;
    *(f32 *)(p + 0x510) = cb;
    *(s32 *)(p + 8) = 0;
    *(s32 *)(p + 4) = 0;
    *(s32 *)(p + 0) = 0;
    *(u16 *)(p + 0x4CC) = 0;
    *(u16 *)(p + 0x4CE) = *(u16 *)(p + 0x4D0);
    *(u8 *)(p + 0x5E) = 0;
    *(u8 *)(p + 0x4CA) = 0;
    *(Pair *)(p + 0x28) = lbl_805A0CB0;
    *(f32 *)(p + 0x4B8) = v;
    *(f32 *)(p + 0x4BC) = z;
    *(Pair *)(p + 0x20) = *(Pair *)(p + 0x28);
    *(f32 *)(p + 0x30) = z;
    *(f32 *)(p + 0x4B0) = v;
    *(f32 *)(p + 0x34) = v;
    *(f32 *)(p + 0x4B4) = z;
    *(f32 *)(p + 0x38) = z;
    *(Pair *)(p + 0x3C) = lbl_805A0CB0;
    *(f32 *)(p + 0x14) = z;
    *(f32 *)(p + 0xC) = z;
    *(f32 *)(p + 0x10) = m;
    *(f32 *)(p + 0x44) = z;
    *(f32 *)(p + 0x54) = v;
    *(f32 *)(p + 0x58) = z;
    *(f32 *)(p + 0x48) = temp_f1;
    *(f32 *)(p + 0x50) = z;
    *(f32 *)(p + 0x4C) = z;
    *(f32 *)(p + 0x49C) = temp_f1;
    *(f32 *)(p + 0x4A0) = temp_f0;
    *(f32 *)(p + 0x490) = temp_f0;
    *(s32 *)(p + 0x494) = *(s32 *)(p + 0xB0);
    *(s32 *)(p + 0x498) = *(s32 *)(p + 0xB4);
    *(f32 *)(p + 0x18) = v;
    *(f32 *)(p + 0x1C) = z;
    *(Triple *)(p + 0x4A4) = *(Triple *)(p + 0xC);
    *(Pair *)(p + 0x4C0) = *(Pair *)(p + 0x4B8);
    *(u16 *)(p + 0x4C8) = lbl_8059ED38;
    *(u16 *)(p + 0x10C) = 0;
    var_r29 = p + 0xE8;
    do {
        *(s8 *)(var_r29 + 8) = -1;
        var_r29 -= 0xC;
    } while (var_r29 >= p + 0xC4);
    var_r5 = p + 0x100;
    do {
        *(s8 *)(var_r5 + 8) = -1;
        var_r5 -= 0xC;
    } while (var_r5 >= p + 0xF4);
    *(u8 *)(p + 0x10F) = 0;
    *(u8 *)(p + 0x51E) = 1;
}

/* HYPOTHESIS: stick state and raw sample layouts, from the offsets used */
typedef struct {
    u32 w0, w4, w8;
    Pair a;
    Pair b;
    f32 trigL;
    f32 trigR;
} StickExt;
typedef struct {
    Pair origin;
    f32 f8, fC, f10, f14, f18;
} StickNunchuk;
typedef union {
    StickNunchuk nun;
    StickExt ext;
} StickU;
typedef struct {
    u8 pad0[0x60];
    StickU stick;
    u8 pad84[0x4D0 - 0x84];
    u16 h4D0;
    u8 pad4D2[2];
    u16 h4D4;
    u16 h4D6;
    u8 pad4D8[0x51E - 0x4D8];
    u8 reinit;
} StickChan;
typedef struct {
    u8 pad0[0x28];
    u8 mode;
    u8 pad29[3];
    s16 x2C;
    s16 y2E;
    union {
        struct { s8 x, y; } b;
        s16 x30;
    } u30;
    s16 y32;
    u8 trigL;
    u8 trigR;
    u8 type;
} StickRaw;
extern int lbl_8059ED5C, lbl_8059ED60;
extern int lbl_8059ED64, lbl_8059ED68, lbl_8059ED6C, lbl_8059ED70;

void read_kpad_stick(StickChan* p, StickRaw* in) {
    void (*clamp)(float*, int, int, int, int) = clamp_stick_cross;
    StickU* s = &p->stick;
    u8 mode;
    if (*(int*)lbl_805A0CA8 != 0) {
        clamp = clamp_stick_circle;
    }
    mode = in->mode;
    if (mode == 1 && (u8)(in->type + 253) <= 2) {
        {
            if (p->reinit != 0) {
                p->reinit = 0;
                s->nun.origin = lbl_805A0CB0;
                s->nun.f10 = lbl_805A39E8;
                s->nun.f8 = lbl_805A39E8;
                s->nun.fC = lbl_805A39F4;
                s->nun.f14 = lbl_805A39F8;
                s->nun.f18 = lbl_805A39E8;
            }
            clamp((float*)&s->nun.origin, in->u30.b.x, in->u30.b.y, lbl_8059ED5C, lbl_8059ED60);
        }
    } else if (mode == 2 && (u8)(in->type + 250) <= 2) {
        {
            if (p->reinit != 0) {
                p->reinit = 0;
                s->ext.a = lbl_805A0CB0;
                s->ext.b = lbl_805A0CB0;
                s->ext.trigR = lbl_805A39E8;
                s->ext.trigL = lbl_805A39E8;
                s->ext.w8 = 0;
                s->ext.w4 = 0;
                s->ext.w0 = 0;
                p->h4D4 = 0;
                p->h4D6 = p->h4D0;
            }
            clamp((float*)&s->ext.a, in->x2C, in->y2E, lbl_8059ED64, lbl_8059ED68);
            clamp((float*)&s->ext.b, in->u30.x30, in->y32, lbl_8059ED64, lbl_8059ED68);
            {
            int hi = lbl_8059ED70;
            int lo = lbl_8059ED6C;
            if (in->trigL <= lo) {
                s->ext.trigL = lbl_805A39E8;
            } else if (in->trigL >= hi) {
                s->ext.trigL = lbl_805A39F8;
            } else {
                s->ext.trigL = (f32)(in->trigL - lo) / (f32)(hi - lo);
            }
            }
            {
            int hi = lbl_8059ED70;
            int lo = lbl_8059ED6C;
            if (in->trigR <= lo) {
                s->ext.trigR = lbl_805A39E8;
            } else if (in->trigR >= hi) {
                s->ext.trigR = lbl_805A39F8;
            } else {
                s->ext.trigR = (f32)(in->trigR - lo) / (f32)(hi - lo);
            }
            }
        }
    }
}

/* calc_acc_horizon */
extern float lbl_8059ED34;
extern u16 lbl_8059ED38;
// HYPOTHESIS: layout from the offsets calc_acc_horizon uses
typedef struct {
    u8 pad0[0xA8];
    f32 fA8, fAC;
    u8 padB0[0x4A4 - 0xB0];
    f32 accX, accY;
    u8 pad4AC[0x4B8 - 0x4AC];
    f32 hx, hy;
    f32 hx2, hy2;
    u16 h4C8;
    u8 pad4CA[0x50C - 0x4CA];
    f32 f50C;
} HoriObj;
void calc_acc_horizon(HoriObj *p) {
    f32 len = (f32)sqrt(p->accX * p->accX + p->accY * p->accY);
    f32 vx, vy, x, y, t;
    if (lbl_805A39E8 == len || len >= lbl_805A3A04) return;
    vx = p->accX / len;
    vy = p->accY / len;
    if (len > lbl_805A39F8) len = lbl_805A3A04 - len;
    len *= len * lbl_8059ED2C;
    x = p->hx + len * ((p->fA8 * vx + p->fAC * vy) - p->hx);
    y = p->hy + len * ((p->fAC * vx - p->fA8 * vy) - p->hy);
    t = (f32)sqrt(x * x + y * y);
    if (lbl_805A39E8 == t) return;
    p->hx = x / t;
    p->hy = y / t;
    p->hx2 = p->hx2 + lbl_8059ED34 * (p->hx - p->hx2);
    p->hy2 = p->hy2 + lbl_8059ED34 * (p->hy - p->hy2);
    x = p->hx - p->hx2;
    y = p->hy - p->hy2;
    if (x * x + y * y <= p->f50C) {
        if (p->h4C8 != 0) p->h4C8--;
    } else {
        p->h4C8 = lbl_8059ED38;
    }
}

/* select_2obj_continue */
extern float lbl_8059ED40;
extern float lbl_8059ED4C;
// HYPOTHESIS: layout from the offsets select_2obj_continue uses
typedef struct { f32 x, y; s8 err; u8 pad[3]; } S2Obj;
typedef struct { f32 x, y; } S2Vec;
typedef struct {
    u8 pad0[0xC4];
    S2Obj sample[4];
    S2Obj regular[2];
    u8 pad10C[0x494 - 0x10C];
    f32 f494, f498;
    f32 f49C;
    u8 pad4A0[0x504 - 0x4A0];
    f32 f504, f508, f50C, f510, f514;
} S2Kpad;
s8 select_2obj_continue(S2Kpad *kp) {
    S2Obj *op1, *op2, *rp1, *rp2;
    f32 f1, vs, dx, dy, min = lbl_805A3A04;
    S2Vec nrm;
    s8 rev;
    op1 = kp->sample;
    do {
        if (op1->err == 0) {
            op2 = op1 + 1;
            do {
                if (op2->err == 0) {
                    dx = op2->x - op1->x;
                    dy = op2->y - op1->y;
                    f1 = lbl_805A39F8 / (f32)sqrt(dx * dx + dy * dy);
                    nrm.x = dx * f1;
                    nrm.y = dy * f1;
                    f1 *= kp->f510;
                    if (!(f1 <= kp->f514) && !(f1 >= lbl_8059ED40)) {
                        f1 -= kp->f49C;
                        if (f1 < lbl_805A39E8) f1 *= kp->f508;
                        else f1 *= kp->f504;
                        if (!(f1 >= lbl_805A39F8)) {
                            vs = kp->f494 * nrm.x + kp->f498 * nrm.y;
                            if (vs < lbl_805A39E8) { vs = -vs; rev = 1; }
                            else rev = 0;
                            if (!(vs <= lbl_8059ED4C)) {
                                f1 += (lbl_805A39F8 - vs) / (lbl_805A39F8 - lbl_8059ED4C);
                                if (f1 < min) {
                                    min = f1;
                                    if (rev) { rp1 = op2; rp2 = op1; }
                                    else { rp1 = op1; rp2 = op2; }
                                }
                            }
                        }
                    }
                }
                ++op2;
            } while (op2 <= &kp->sample[3]);
        }
        ++op1;
    } while (op1 < &kp->sample[3]);
    if (lbl_805A3A04 == min) return 0;
    kp->regular[0] = *rp1;
    kp->regular[1] = *rp2;
    return 2;
}

/* KPADiSamplingCallback */
// HYPOTHESIS: WPAD prototypes as this unit calls them.
s32 WPADProbe(s32 chan, s32 *type);
void WPADRead(s32 chan, void *status);
u8 WPADGetDataFormat(s32 chan);
u8 WPADGetSensorBarPosition(void);
BOOL WPADIsDpdEnabled(s32 chan);
s32 WPADControlDpd(s32 chan, u32 command, void (*cb)(int, int));
s32 WPADSetDataFormat(s32 chan, u32 fmt);
extern const f32 lbl_805A3A40;
extern const f32 lbl_805A3A44;
// HYPOTHESIS: per-device-type DPD command and data format, two entries per row.
extern const u8 lbl_8047E234[][2];

// HYPOTHESIS: per-channel layout from the offsets KPADiSamplingCallback uses.
typedef struct {
    u8 pad0[0x36];
    u8 fmt;
    u8 pad37;
} KSRing;
typedef struct {
    u8 pad0[0xB8];
    f32 centerX, centerY;
    f32 dpdScale;
    u8 padC4[0x10E - 0xC4];
    u8 ringIdx;
    u8 ringCount;
    KSRing ring[16];
    u8 pad490[0x4D8 - 0x490];
    void (*controlCb)(s32, s32);
    u8 pad4DC[0x518 - 0x4DC];
    void (*samplingCb)(s32);
    u8 pad51C[0x51F - 0x51C];
    u8 dpdBusy;
    u8 dpdWanted;
    u8 dpdCommand;
    u8 cbBusy;
    u8 cbDone;
    u8 sensorDirty;
    u8 sensorUseBar;
    u8 pad526[2];
} KSKpad;

static inline void KSCalcDpdScale(KSKpad *kp) {
    f32 w = lbl_805A39F8;
    f32 h = lbl_805A3A00;
    f32 len = (f32)sqrt(w * w + h * h);
    if (kp->centerX < lbl_805A39E8) w += kp->centerX;
    else w -= kp->centerX;
    if (kp->centerY < lbl_805A39E8) h += kp->centerY;
    else h -= kp->centerY;
    w = (w < h) ? w : h;
    kp->dpdScale = len / w;
}

void KPADiSamplingCallback(s32 chan) {
    KSKpad *kp = &((KSKpad *)lbl_804F9FC0)[chan];
    s32 type;
    u32 dev;
    u32 idx;
    KSRing *rp;
    const u8 *row;
    u32 cmd;

    if (WPADProbe(chan, &type) != -1) {
        idx = kp->ringIdx;
        if (idx >= 16) idx = 0;
        rp = &kp->ring[idx];
        WPADRead(chan, rp);
        rp->fmt = WPADGetDataFormat(chan);
        kp->ringIdx = idx + 1;
        if (kp->ringCount < 16) kp->ringCount++;

        if (kp->sensorDirty != 0) {
            f32 y;
            if (kp->sensorUseBar != 0) {
                if (WPADGetSensorBarPosition() == 1) y = lbl_805A3A40;
                else y = lbl_805A3A44;
            } else {
                y = lbl_805A39E8;
            }
            kp->centerX = lbl_805A39E8;
            kp->centerY = -y;
            KSCalcDpdScale(kp);
            kp->sensorDirty = 0;
        }

        switch (type) {
        case 0:
        case 0xFB:
        case 0xFC:
        case 0xFF:
            dev = 0;
            break;
        case 1:
            dev = 2;
            break;
        case 2:
            dev = 4;
            break;
        default:
            goto end;
        }
        if (kp->dpdWanted != 0) dev++;
        cmd = WPADIsDpdEnabled(chan) ? kp->dpdCommand : 0;
        row = lbl_8047E234[dev];
        if (cmd != row[0]) {
            if (kp->controlCb != NULL && kp->cbBusy == 0) {
                kp->cbBusy = 1;
                kp->controlCb(chan, 0);
                kp->cbDone = 0;
            }
            if (kp->dpdBusy == 0) {
                kp->dpdBusy = 1;
                if (WPADControlDpd(chan, row[0], KPADiControlDpdCallback) == 0) {
                    kp->dpdCommand = row[0];
                }
            }
        } else {
            cmd = row[1];
            if (rp->fmt != cmd) {
                WPADSetDataFormat(chan, cmd);
            }
        }
    }
end:
    if (kp->samplingCb != NULL) kp->samplingCb(chan);
}
