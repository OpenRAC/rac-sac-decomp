/* DoPhysics__17ApePointMassPointf -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the point: the force divided by the mass changes the velocity, whose length is limited
 * to 20, and the velocity changes the position. The retail code also stores the results of the
 * steps on the stack, where nothing reads them.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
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

/* The operators that return a vector: the result is written through out. */
static __inline__ void VecSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

/* The assignments: the result is built in a temporary, then copied to out. */
static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

static __inline__ void VecSetTimes(AVec3 *out, const AVec3 *a, float scale)
{
    AVec3 result;

    VecScaled(&result, a, scale);
    VecCopy(out, &result);
}

/* Shortens the velocity, when needed, to the largest speed allowed, which is 20. */
static __inline__ void LimitSpeed(AVec3 *vec)
{
    float lengthSquared = VecDot(vec, vec);

    if (EeSqrt(lengthSquared) > 20.0f) {
        __aml__5AVec3f(vec, EeRsqrt(1.0f, lengthSquared));
        VecSetTimes(vec, vec, 20.0f);
    }
}

static __inline__ int HasGravity(const ApePointMassPoint *self)
{
    return self->hasGravity;
}

void DoPhysics__17ApePointMassPointf(ApePointMassPoint *self, float dt)
{
    if (HasGravity(self) || self->hasMomentum) {
        AVec3 change;

        VecCopy(&change, &self->force);
        VecSetTimes(&change, &change, 1.0f / self->mass);
        VecSetTimes(&change, &change, dt);
        VecSetSum(&self->velocity, &self->velocity, &change);
        LimitSpeed(&self->velocity);
        {
            AVec3 position;
            AVec3 movement;

            VecScaled(&movement, &self->velocity, dt);
            VecSum(&position, &self->oldPosition, &movement);
            VecCopy(&self->position, &position);
        }
    }
}
