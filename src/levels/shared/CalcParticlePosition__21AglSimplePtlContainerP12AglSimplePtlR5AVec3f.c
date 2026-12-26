/* CalcParticlePosition__21AglSimplePtlContainerP12AglSimplePtlR5AVec3f -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out where a particle is after a time, from its position, its velocity and the constant
 * acceleration of its emitter. The retail code also stores each step of the computation on the
 * stack, where nothing reads it.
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
    int t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

/* base + a * s, with the x component of s, through the accumulator. */
static __inline__ vfreg EeVuMAddX(vfreg base, vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vadda.xyzw ACC,$vf0,%1\n\tvmaddx.xyzw %0,%2,%3x" : "=j"(r) : "j"(base), "j"(a), "j"(s));
    return r;
}

/* The vector operators build their result in a temporary and assign it. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ void Scale(AVec3 *out, const AVec3 *a, float s)
{
    AVec3 t;

    EeVuStore(&t, EeVuMulX(EeVuLoad(a), EeVuFromFloat(s)));
    Assign(out, &t);
}

static __inline__ void Add(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

/* base + a * s */
static __inline__ void ScaleAdd(AVec3 *out, const AVec3 *base, const AVec3 *a, float s)
{
    AVec3 t;

    EeVuStore(&t, EeVuMAddX(EeVuLoad(base), EeVuLoad(a), EeVuFromFloat(s)));
    Assign(out, &t);
}

typedef struct AglPtlMover {
    char pad_00[0x10];
    AVec3 acceleration;                 /* 0x10 */
} AglPtlMover;

typedef struct AglEmitProperties {
    char pad_00[0x60];
    AglPtlMover *mover;                 /* 0x60 */
} AglEmitProperties;

typedef struct AglSimplePtlContainer {
    char pad_00[0x10];
    AglEmitProperties *properties;      /* 0x10 */
} AglSimplePtlContainer;

typedef struct AglSimplePtl {
    AVec3 position;                     /* 0x00 */
    AVec3 velocity;                     /* 0x10 */
} AglSimplePtl;

void CalcParticlePosition__21AglSimplePtlContainerP12AglSimplePtlR5AVec3f(AglSimplePtlContainer *self, AglSimplePtl *particle, AVec3 *out, float time)
{
    AVec3 move;

    Scale(&move, &self->properties->mover->acceleration, time * time * 0.5f);
    ScaleAdd(&move, &move, &particle->velocity, time);
    Add(out, &particle->position, &move);
}
