/* DoGravity__17ApePointMassPointf -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds gravity to the force on the point, if the point is subject to it. The w of the gravity
 * vector is never set, and is added to the w of the force with the rest, as in the retail code.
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

/* The assignment: the result is built in a temporary, then copied to out. The stored temporary is never
   read again, as in the retail code. */
static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

void DoGravity__17ApePointMassPointf(ApePointMassPoint *self, float dt)
{
    AVec3 gravity;

    if (self->hasGravity) {
        gravity.x = 0.0f;
        gravity.y = 9.8f;
        gravity.z = 0.0f;
        VecSetSum(&self->force, &self->force, &gravity);
    }
}
