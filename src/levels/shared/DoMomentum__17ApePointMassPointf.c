/* DoMomentum__17ApePointMassPointf -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the force that keeps the point moving: its last movement times the momentum, less
 * its velocity times the drag. The retail code leaves the w components of the momentum and drag
 * vectors unset and multiplies them with the others, so the w that it adds to the force has no
 * meaning. It also stores the result of every step on the stack, where nothing reads it.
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

static __inline__ vfreg EeVuMul(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmul.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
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

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecFill(AVec3 *out, float value)
{
    out->x = value;
    out->y = value;
    out->z = value;
}

static __inline__ void VecProduct(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuMul(EeVuLoad(a), EeVuLoad(b)));
}

void DoMomentum__17ApePointMassPointf(ApePointMassPoint *self, float dt)
{
    if (self->hasMomentum) {
        AVec3 change;
        AVec3 result;
        AVec3 push;
        AVec3 momentum;
        AVec3 resistance;
        AVec3 drag;

        VecCopy(&change, &self->position);
        VecDifference(&result, &change, &self->oldPosition);
        VecCopy(&change, &result);
        VecFill(&momentum, self->momentum);
        VecProduct(&push, &momentum, &change);
        VecFill(&drag, self->drag);
        VecProduct(&resistance, &drag, &self->velocity);
        VecDifference(&result, &push, &resistance);
        VecCopy(&change, &result);
        VecSum(&result, &self->force, &change);
        VecCopy(&self->force, &result);
    }
}
