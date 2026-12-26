/* DEBUGDRAW_DrawRay__FPC4VEC3T0fUi -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a debug ray from a point along a direction. The end points are computed and the colour is
 * unpacked, but nothing is drawn: the retail code computes these values, with the unset w of both
 * vectors, and never reads the results.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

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

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Every component of a times a float: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct ApeRGBA { unsigned char c[4]; } ApeRGBA;
extern void SetARGB__7ApeRGBAUi(ApeRGBA *color, unsigned int argb);

static __inline__ void SetVec(AVec3 *out, const VEC3 *in)
{
    AVec3 v;

    v.x = in->x;
    v.y = in->y;
    v.z = in->z;
    EeVuStore(out, EeVuLoad(&v));
}

static __inline__ void Scale(AVec3 *out, const AVec3 *a, float s)
{
    AVec3 v;

    EeVuStore(&v, EeVuMulFloat(EeVuLoad(a), s));
    EeVuStore(out, EeVuLoad(&v));
}

static __inline__ void Add(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 v;

    EeVuStore(&v, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&v));
}

void DEBUGDRAW_DrawRay__FPC4VEC3T0fUi(const VEC3 *start, const VEC3 *dir, float length, unsigned int color)
{
    AVec3 from;

    SetVec(&from, start);
    {
        AVec3 to;

        SetVec(&to, dir);
        Scale(&to, &to, length);
        Add(&to, &from, &to);
        {
            ApeRGBA rgba;

            SetARGB__7ApeRGBAUi(&rgba, color);
        }
    }
}
