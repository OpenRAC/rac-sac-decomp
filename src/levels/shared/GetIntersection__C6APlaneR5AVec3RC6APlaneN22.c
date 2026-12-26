/* GetIntersection__C6APlaneR5AVec3RC6APlaneN22 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the point that is on three planes, and returns whether there is one. The retail
 * code also stores the vectors of the computation in stack temporaries that it does not read
 * again. The source takes the cross product of the last two planes twice, for the test and for
 * the point: the retail code computes it once and stores it in such temporaries both times.
 */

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

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

typedef struct APlane {
    float x;                    /* 0x00: normal */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float d;                    /* 0x0C */
} __attribute__((aligned(16))) APlane;

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

/* The operators that return a vector: the result is written through out. */
static __inline__ void VecSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ void VecComputeCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    VecCopy(out, &result);
}

static __inline__ void VecCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    VecComputeCross(&result, a, b);
    VecCopy(out, &result);
}

int GetIntersection__C6APlaneR5AVec3RC6APlaneN22(const APlane *self, AVec3 *point, const APlane *a, const APlane *b, const APlane *c)
{
    AVec3 cross;
    float determinant;
    float d1 = b->d;
    float d2 = c->d;
    float d0 = a->d;

    VecCross(&cross, (const AVec3 *)b, (const AVec3 *)c);
    determinant = VecDot((const AVec3 *)a, &cross);
    if (determinant == 0.0f) {
        return 0;
    }
    {
        AVec3 first;
        AVec3 second;

        VecCross(&second, (const AVec3 *)b, (const AVec3 *)c);
        VecScaled(&first, &second, d0);
        {
            AVec3 third;
            AVec3 result;

            VecCross(&third, (const AVec3 *)c, (const AVec3 *)a);
            VecScaled(&second, &third, d1);
            VecCross(&result, (const AVec3 *)a, (const AVec3 *)b);
            VecScaled(&third, &result, d2);
            {
                AVec3 sum;
                AVec3 firstTwo;

                VecSum(&firstTwo, &first, &second);
                VecSum(&sum, &firstTwo, &third);
                VecScaled(&result, &sum, 1.0f / determinant);
            }
            VecCopy(point, &result);
        }
    }
    return 1;
}
