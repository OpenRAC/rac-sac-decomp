/* DEBUGDRAW_DrawBox__FPC8MATRIX43PC4VEC3Ui -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a debug box given by a transform and the half size of the box. The corners and the aligned
 * matrix are computed and the colour is unpacked, but nothing is drawn: the retail code computes
 * these values, with the unset w of the corners and of the matrix rows, and never reads the results.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

typedef struct MATRIX43 { float m[4][3]; } MATRIX43;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct ApeRGBA { unsigned char c[4]; } ApeRGBA;
extern void SetARGB__7ApeRGBAUi(ApeRGBA *color, unsigned int argb);
typedef unsigned int quad __attribute__((mode(TI)));

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    quad r0 = *(const quad *)&src->r[0];
    quad r1 = *(const quad *)&src->r[1];
    quad r2 = *(const quad *)&src->r[2];
    quad r3 = *(const quad *)&src->r[3];

    *(quad *)&dst->r[0] = r0;
    *(quad *)&dst->r[1] = r1;
    *(quad *)&dst->r[2] = r2;
    *(quad *)&dst->r[3] = r3;
}

static __inline__ void SetVec(AVec3 *out, const VEC3 *in)
{
    AVec3 v;

    v.x = in->x;
    v.y = in->y;
    v.z = in->z;
    EeVuStore(out, EeVuLoad(&v));
}

static __inline__ void Negate(AVec3 *out, const AVec3 *a)
{
    AVec3 v;

    EeVuStore(&v, EeVuNeg(EeVuLoad(a)));
    EeVuStore(out, EeVuLoad(&v));
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const float *row)
{
    AVec3_Set(v, row[0], row[1], row[2]);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->r[i];
}

static __inline__ void AMtx_FromMatrix43(AMtx *out, const MATRIX43 *m)
{
    AMtx t;

    AVec3_FromRow(Row(&t, 0), m->m[0]);
    AVec3_FromRow(Row(&t, 1), m->m[1]);
    AVec3_FromRow(Row(&t, 2), m->m[2]);
    AVec3_FromRow(Row(&t, 3), m->m[3]);
    CopyMatrix(out, &t);
}

typedef struct ApeAABox {
    AVec3 min;
    AVec3 max;
} ApeAABox;

void DEBUGDRAW_DrawBox__FPC8MATRIX43PC4VEC3Ui(const MATRIX43 *mtx, const VEC3 *halfSize, unsigned int color)
{
    AVec3 min;

    SetVec(&min, halfSize);
    {
        AVec3 max;

        SetVec(&max, halfSize);
        Negate(&min, &min);
        {
            ApeAABox box;
            AMtx m;

            EeVuStore(&box.min, EeVuLoad(&min));
            EeVuStore(&box.max, EeVuLoad(&max));
            AMtx_FromMatrix43(&m, mtx);
            {
                ApeRGBA rgba;

                SetARGB__7ApeRGBAUi(&rgba, color);
            }
        }
    }
}
