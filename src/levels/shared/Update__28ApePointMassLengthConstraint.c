/* Update__28ApePointMassLengthConstraint -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells each of the two points of an active constraint where it should be to have the right distance
 * from the other, unless they are nearly at the same place. The offset goes from the first point to the
 * second and has the right length: the second point is told first + offset.
 * The retail code tells the first point offset - second, which is the opposite of its right place,
 * second - offset.
 */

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

/* Every component of a times the x component of s. */
static __inline__ vfreg EeVuMulX(vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(s));
    return r;
}

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

typedef struct VirtualCall {
    short delta;                /* 0x00: added to the object */
    short unk_02;               /* 0x02 */
    void (*function)(void *self, const AVec3 *vec, float value); /* 0x04 */
} VirtualCall;

typedef struct PointVtbl {
    VirtualCall unk_00[7];      /* 0x00 */
    VirtualCall accumulateConstraint; /* 0x38 */
} PointVtbl;

typedef struct ApePointMassPoint {
    AVec3 velocity;             /* 0x00 */
    AVec3 force;                /* 0x10 */
    AVec3 position;             /* 0x20 */
    AVec3 constraintSum;        /* 0x30 */
    AVec3 oldPosition;          /* 0x40 */
    unsigned char hasGravity;   /* 0x50 */
    unsigned char hasMomentum;  /* 0x51 */
    unsigned char fixed;        /* 0x52 */
    float drag;                 /* 0x54 */
    float momentum;             /* 0x58 */
    float mass;                 /* 0x5C */
    float constraintWeight;     /* 0x60 */
    const struct PointVtbl *vtbl; /* 0x64 */
} ApePointMassPoint;

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

/* The in-place operator: the product is built in a temporary, then copied back. The retail code stores
   the temporary and never reads it back. */
static __inline__ void VecScale(AVec3 *vec, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(vec), EeVuFromFloat(scale)));
    EeVuStore(vec, EeVuLoad(&result));
}

/* The assignments: the result is built in a temporary, then copied to out. The retail code stores the
   temporary and never reads it back. */
static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ void VecSetDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

static __inline__ void VecNormalize(AVec3 *vec)
{
    __aml__5AVec3f(vec, EeRsqrt(1.0f, VecDot(vec, vec)));
}

typedef struct ApePointMassLengthConstraint {
    float weight;               /* 0x00 */
    unsigned char active;       /* 0x04 */
    const void *vtbl;           /* 0x08 */
    float length;               /* 0x0C */
    ApePointMassPoint *a;       /* 0x10 */
    ApePointMassPoint *b;       /* 0x14 */
} ApePointMassLengthConstraint;

static __inline__ void AccumulateConstraint(ApePointMassPoint *self, const AVec3 *position, float weight)
{
    const VirtualCall *call = &self->vtbl->accumulateConstraint;

    call->function((char *)self + call->delta, position, weight);
}

void Update__28ApePointMassLengthConstraint(ApePointMassLengthConstraint *self)
{
    if (self->active) {
        AVec3 a;
        AVec3 b;
        AVec3 offset;
        float distanceSquared;

        VecCopy(&a, &self->a->position);
        VecCopy(&b, &self->b->position);
        VecDifference(&offset, &b, &a);
        distanceSquared = VecDot(&offset, &offset);
        if (distanceSquared < 0.00001f) {
            return;
        }
        VecNormalize(&offset);
        VecScale(&offset, self->length);
        VecSetSum(&a, &offset, &a);
        VecSetDifference(&b, &offset, &b);
        AccumulateConstraint(self->a, &b, self->weight);
        AccumulateConstraint(self->b, &a, self->weight);
    }
}
