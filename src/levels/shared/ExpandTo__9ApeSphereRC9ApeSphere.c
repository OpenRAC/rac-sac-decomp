/* ExpandTo__9ApeSphereRC9ApeSphere -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enlarges the sphere, when needed, so that it contains another sphere. The retail code also
 * stores the movement of the center and the new radius on the stack, where nothing reads them.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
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

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The product with a float: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

typedef struct ApeSphere {
    float x;                    /* 0x00: center */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float radius;               /* 0x0C */
} __attribute__((aligned(16))) ApeSphere;

/* The operators that return a vector: the result is written through out. */
static __inline__ void VecSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ void VecSetPoint(ApeSphere *sphere, const AVec3 *center)
{
    sphere->x = center->x;
    sphere->y = center->y;
    sphere->z = center->z;
}

static __inline__ void CopySphere(ApeSphere *out, const ApeSphere *sphere)
{
    out->x = sphere->x;
    out->y = sphere->y;
    out->z = sphere->z;
    out->radius = sphere->radius;
}

void ExpandTo__9ApeSphereRC9ApeSphere(ApeSphere *self, const ApeSphere *other)
{
    AVec3 offset;
    float radiusChange = other->radius - self->radius;
    float distanceSquared;

    VecDifference(&offset, (const AVec3 *)other, (const AVec3 *)self);
    distanceSquared = VecDot(&offset, &offset);
    if (radiusChange * radiusChange >= distanceSquared) {
        if (radiusChange >= 0.0f) {
            CopySphere(self, other);
        }
    } else {
        ApeSphere result;
        float distance = EeSqrt(distanceSquared);

        if (distance > 0.00001f) {
            AVec3 center;
            AVec3 movement;

            VecScaled(&movement, &offset, (distance + radiusChange) / (distance + distance));
            VecSum(&center, (const AVec3 *)self, &movement);
            VecSetPoint(&result, &center);
        } else {
            VecSetPoint(&result, (const AVec3 *)self);
        }
        result.radius = (distance + self->radius + other->radius) * 0.5f;
        CopySphere(self, &result);
    }
}
