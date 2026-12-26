/* CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx -- 624 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a rotation matrix whose third axis is a given facing direction. The world up vector gives
 * the other two axes; when the direction is vertical, the world x axis gives them instead.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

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

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The vector operators build their result in a temporary and assign it. The retail code stores these
   temporaries, and the local copy of the world axis in the vertical case, and never reads them back. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ void Cross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ void SetXYZ(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

extern const AVec3 _10AVec3Const$UNIT_X;
/* the up vector, set by the first call */
extern AVec3 D_FE_0013F7B0;
/* whether it is set */
extern int D_FE_0013F7C0;

typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

/* The bool a comparison gives: a single byte. */
static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    Bool near;

    near.value = EeAbs(a - b) < epsilon;
    return near.value;
}

static __inline__ void SetCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    Cross(&t, a, b);
    Assign(out, &t);
}

/* Makes a vector one long and gives it back. */
static __inline__ AVec3 *Normalized(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
    return v;
}

/* The matrix of a direction that is not vertical. */
static __inline__ void FromUp(AMtx *out, const AVec3 *face, const AVec3 *up)
{
    AVec3 axis;

    SetCross(&axis, up, face);
    Assign(&out->r[0], Normalized(&axis));
    SetCross(&axis, face, &axis);
    Assign(&out->r[1], Normalized(&axis));
    Assign(&out->r[2], face);
}

/* The matrix of a vertical direction. */
static __inline__ void FromRight(AMtx *out, const AVec3 *face)
{
    AVec3 right;
    AVec3 axis;

    Assign(&right, &_10AVec3Const$UNIT_X);
    SetCross(&axis, face, &right);
    Assign(&out->r[1], Normalized(&axis));
    SetCross(&axis, &axis, face);
    Assign(&out->r[2], face);
    Assign(&out->r[0], Normalized(&axis));
}

void CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(const AVec3 *face, AMtx *out)
{
    float cosine;

    if (!D_FE_0013F7C0) {
        SetXYZ(&D_FE_0013F7B0, 0.0f, 1.0f, 0.0f);
        D_FE_0013F7C0 = 1;
    }
    cosine = Dot(face, &D_FE_0013F7B0);
    /* The absolute value already covers the direction straight down; the retail code tests it again. */
    if (IsNear(EeAbs(cosine), 1.0f, 0.00001f) || IsNear(cosine, -1.0f, 0.00001f))
        FromRight(out, face);
    else
        FromUp(out, face, &D_FE_0013F7B0);
}
