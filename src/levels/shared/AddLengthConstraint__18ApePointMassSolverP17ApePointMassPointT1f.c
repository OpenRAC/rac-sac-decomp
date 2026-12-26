/* AddLengthConstraint__18ApePointMassSolverP17ApePointMassPointT1f -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the constraint that keeps two points at their present distance and adds it to the
 * list of the solver. The retail code also sets the weight to one before it stores the argument.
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

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ float VecLength(const AVec3 *a)
{
    return EeSqrt(VecDot(a, a));
}

typedef struct ApePointMassLengthConstraint {
    float weight;               /* 0x00 */
    unsigned char active;       /* 0x04 */
    const void *vtbl;           /* 0x08 */
    float length;               /* 0x0C */
    ApePointMassPoint *a;       /* 0x10 */
    ApePointMassPoint *b;       /* 0x14 */
} ApePointMassLengthConstraint;

extern const char _vt$28ApePointMassLengthConstraint[];

typedef struct ApePointMassSolver {
    int unk_00;                 /* 0x00 */
    int constraints;            /* 0x04: array of pointers */
} ApePointMassSolver;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern int Append__t9ApeTArray1ZP22ApePointMassConstraintRCP22ApePointMassConstraint(void *array, ApePointMassLengthConstraint **item);

static __inline__ ApePointMassLengthConstraint *NewLengthConstraint(ApePointMassLengthConstraint *self, ApePointMassPoint *a,
                                                                    ApePointMassPoint *b, float weight)
{
    AVec3 offset;

    self->weight = 1.0f;
    self->active = 1;
    self->vtbl = _vt$28ApePointMassLengthConstraint;
    self->a = a;
    self->b = b;
    VecDifference(&offset, &a->position, &b->position);
    self->length = VecLength(&offset);
    self->weight = weight;
    return self;
}

ApePointMassLengthConstraint *AddLengthConstraint__18ApePointMassSolverP17ApePointMassPointT1f(ApePointMassSolver *self, ApePointMassPoint *a,
                                                                                             ApePointMassPoint *b, float weight)
{
    ApePointMassLengthConstraint *constraint = NewLengthConstraint(_Alloc__6ApeMemUi10ApeMemPooli(0x18, 0, 0x10), a, b, weight);

    Append__t9ApeTArray1ZP22ApePointMassConstraintRCP22ApePointMassConstraint(&self->constraints, &constraint);
    return constraint;
}
