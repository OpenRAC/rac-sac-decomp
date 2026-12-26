/* Update__16AglIPtlContainerf -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a particle container on by one step: advances its clock, switches it between its
 * active and idle periods, counts the particles to emit while it is active, and takes its
 * velocity from the movement of the matrix it is attached to. A container whose particles
 * live in the space of the emitter has no velocity.
 * As in the retail code, the movement and the velocity made from it are also stored in a temporary
 * on the stack that is never read.
 */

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

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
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

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecScale(AVec3 *vec, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(vec), EeVuFromFloat(scale)));
    EeVuStore(vec, EeVuLoad(&result));
}

static __inline__ void VecSetDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct AglEmitProperties {
    char pad00[0xC];
    float rate;                     /* 0x0C */
    float rateVariance;             /* 0x10 */
    float idleTime;                 /* 0x14 */
    float idleVariance;             /* 0x18 */
    float activeTime;               /* 0x1C */
    float activeVariance;           /* 0x20 */
} AglEmitProperties;

typedef struct ContainerVtbl {
    char pad00[0x30];
    short delta;                    /* 0x30 */
    int (*isEmitInWorldSpace)(const void *self); /* 0x34 */
} ContainerVtbl;

typedef struct AglIPtlContainer {
    AglEmitProperties *properties;  /* 0x00 */
    float time;                     /* 0x04 */
    float timeScale;                /* 0x08 */
    float pending;                  /* 0x0C */
    float timer;                    /* 0x10 */
    const AMtx *toWorld;            /* 0x14 */
    AVec3 lastPosition;             /* 0x20 */
    AVec3 velocity;                 /* 0x30 */
    unsigned char enabled : 1;      /* 0x40 */
    unsigned char firstUpdate : 1;
    unsigned char mode : 2;         /* 0 always active, 1 active, 2 idle */
    const ContainerVtbl *vtbl;      /* 0x44 */
} AglIPtlContainer;

typedef struct ApeRandom ApeRandom;

extern ApeRandom g_apeRandom;
extern float GetFloat32U__9ApeRandom(ApeRandom *self);

static __inline__ void SetZero(AVec3 *vec)
{
    vec->x = vec->y = vec->z = 0.0f;
}

static __inline__ float Vary(float value, float variance)
{
    return value * (1.0f - variance * GetFloat32U__9ApeRandom(&g_apeRandom));
}

static __inline__ void CountParticles(AglIPtlContainer *self, float dt)
{
    self->pending += Vary(dt * self->properties->rate, self->properties->rateVariance);
}

void Update__16AglIPtlContainerf(AglIPtlContainer *self, float dt)
{
    self->firstUpdate = 0;
    dt = dt * self->timeScale;
    self->time += dt;
    switch (self->mode) {
    default:
        CountParticles(self, dt);
        break;
    case 1:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->mode = 2;
            self->timer = Vary(self->properties->idleTime, self->properties->idleVariance);
        } else {
            CountParticles(self, dt);
        }
        break;
    case 2:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->mode = 1;
            self->timer = Vary(self->properties->activeTime, self->properties->activeVariance);
        }
        break;
    }
    if (self->toWorld) {
        if (!self->vtbl->isEmitInWorldSpace((char *)self + self->vtbl->delta)) {
            SetZero(&self->velocity);
        } else {
            float rate = 1.0f / dt;

            VecSetDifference(&self->velocity, &self->toWorld->r[3], &self->lastPosition);
            VecScale(&self->velocity, rate);
        }
        VecCopy(&self->lastPosition, &self->toWorld->r[3]);
    }
}
