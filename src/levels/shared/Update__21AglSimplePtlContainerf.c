/* Update__21AglSimplePtlContainerf -- 1584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the moving particles of a container, unless it is turned off.
 * The retail code tests a new particle for null before it chooses its values and again before it
 * stores them.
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

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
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

typedef struct AglSimplePtl {
    float x, y, z;                  /* 0x00 */
    float birthTime;                /* 0x0C */
    float vx, vy, vz;               /* 0x10 */
    signed char speed;              /* 0x1C */
    unsigned char size;             /* 0x1D */
    signed char spin;               /* 0x1E */
} AglSimplePtl;

typedef struct EmitShapeVtbl {
    char pad00[0x10];
    short delta;                    /* 0x10 */
    void (*getPoint)(void *self, AVec3 *position, AVec3 *direction); /* 0x14 */
} EmitShapeVtbl;

typedef struct EmitShape {
    char pad00[4];
    const EmitShapeVtbl *vtbl;      /* 0x04 */
} EmitShape;

typedef struct EmitSize { char pad00[0xC]; float variance; } EmitSize;
typedef struct EmitSpin { char pad00[0x20]; float variance; } EmitSpin;

typedef struct AglEmitProperties {
    char pad00[4];
    float duration;                 /* 0x04 */
    float speedVariance;            /* 0x08 */
    char pad0C[0x18];
    unsigned int numParticles : 16; /* 0x24 */
    unsigned int unk_24_16 : 1;
    unsigned int inheritVelocity : 1;
    unsigned int prewarm : 1;
    unsigned int unk_24_19 : 13;
    char pad28[0x2C];
    EmitShape *shape;               /* 0x54 */
    char pad58[4];
    EmitSize *size;                 /* 0x5C */
    char pad60[4];
    EmitSpin *spin;                 /* 0x64 */
} AglEmitProperties;

/* A ring of particles. */
typedef struct PtlRing {
    char pad00[4];
    AglSimplePtl *begin;            /* 0x04 */
    AglSimplePtl *end;              /* 0x08 */
    AglSimplePtl *head;             /* 0x0C */
    AglSimplePtl *tail;             /* 0x10 */
    unsigned int capacity;          /* 0x14 */
    unsigned int count;             /* 0x18 */
} PtlRing;

typedef struct AglTPtlContainer {
    AglEmitProperties *properties;  /* 0x00 */
    float time;                     /* 0x04 */
    char pad08[4];
    float pending;                  /* 0x0C */
    char pad10[4];
    const AMtx *toWorld;            /* 0x14 */
    char pad18[0x18];
    AVec3 velocity;                 /* 0x30 */
    unsigned char enabled : 1;      /* 0x40 */
    unsigned char firstUpdate : 1;
    char pad41[0xF];
    PtlRing *ring;                  /* 0x50 */
} AglTPtlContainer;

typedef struct ApeRandom ApeRandom;
extern ApeRandom g_apeRandom;
extern float GetFloat32U__9ApeRandom(ApeRandom *self);
extern float GetSignFloat32__9ApeRandom(ApeRandom *self);
extern void Update__16AglIPtlContainerf(AglTPtlContainer *self, float dt);
extern AVec3 *Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);
extern AVec3 *Mul33__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);

static __inline__ unsigned char IsFirstUpdate(const AglTPtlContainer *self)
{
    return self->firstUpdate;
}

static __inline__ float GetInterval(const AglEmitProperties *properties)
{
    float duration = properties->duration;

    return duration / (float)properties->numParticles;
}

static __inline__ int IsFull(PtlRing *ring)
{
    return ring->count == ring->capacity;
}

static __inline__ int IsEnd(PtlRing *ring, AglSimplePtl *ptl)
{
    return ptl == ring->end;
}

static __inline__ AglSimplePtl *Push(PtlRing *ring)
{
    AglSimplePtl *ptl;

    if (ring->count == ring->capacity) {
        return 0;
    }
    ptl = ring->head;
    ring->head = IsEnd(ring, ptl + 1) ? ring->begin : ptl + 1;
    ring->count++;
    return ptl;
}

static __inline__ AglSimplePtl *Oldest(PtlRing *ring)
{
    return ring->count != 0 ? ring->tail : 0;
}

static __inline__ void Pop(PtlRing *ring)
{
    ring->tail = IsEnd(ring, ring->tail + 1) ? ring->begin : ring->tail + 1;
    ring->count--;
}

static __inline__ float GetRandom(float range)
{
    return range * GetFloat32U__9ApeRandom(&g_apeRandom);
}

static __inline__ float GetRandomSize(const EmitSize *size)
{
    float value;

    if (size)
        value = 1.0f - size->variance * GetFloat32U__9ApeRandom(&g_apeRandom);
    else
        value = 1.0f;
    return value;
}

static __inline__ float GetRandomSpin(const EmitSpin *spin)
{
    if (spin) {
        float value = spin->variance * GetFloat32U__9ApeRandom(&g_apeRandom);

        if (value > 0.0f) {
            value = 1.0f - value;
        } else {
            value += 1.0f;
            value *= GetSignFloat32__9ApeRandom(&g_apeRandom);
        }
        return value;
    }
    return 1.0f;
}

static __inline__ void Init(AglSimplePtl *ptl, float time, const AVec3 *position, const AVec3 *direction, float slow, float size, float spin)
{
    ptl->x = position->x;
    ptl->y = position->y;
    ptl->z = position->z;
    ptl->birthTime = time;
    ptl->vx = direction->x;
    ptl->vy = direction->y;
    ptl->vz = direction->z;
    ptl->speed = (int)(1.0f / (1.0f - slow) * 127.0f);
    ptl->size = (int)(size * 255.0f);
    ptl->spin = (int)(spin * 127.0f);
}

/* Replaces the position by velocity * age - position. The retail code subtracts in this order: the place
   of the given time ago would be the opposite value, position - velocity * age. It also stores the
   product on the stack and never reads it back. */
static __inline__ void MoveBack(AVec3 *position, const AVec3 *velocity, float age)
{
    AVec3 moved;

    VecScaled(&moved, velocity, age);
    VecSetDifference(position, &moved, position);
}

/* Starts a new particle, emitted the given time ago. */
static __inline__ void Emit(AglTPtlContainer *self, float age)
{
    AglSimplePtl *ptl = Push(self->ring);

    if (ptl != 0) {
        AVec3 position;
        AVec3 direction;
        EmitShape *shape = self->properties->shape;
        float slow, size, spin;

        shape->vtbl->getPoint((char *)shape + shape->vtbl->delta, &position, &direction);
        if (self->toWorld) {
            Mul__5AVec3RC4AMtx(&position, self->toWorld);
            MoveBack(&position, &self->velocity, age);
            Mul33__5AVec3RC4AMtx(&direction, self->toWorld);
            if (self->properties->inheritVelocity)
                VecSetSum(&direction, &self->velocity, &direction);
        }
        slow = GetRandom(self->properties->speedVariance);
        size = GetRandomSize(self->properties->size);
        spin = GetRandomSpin(self->properties->spin);
        if (ptl)
            Init(ptl, self->time, &position, &direction, slow, size, spin);
    }
}

static __inline__ void UpdateParticles(AglTPtlContainer *self, float dt)
{
    AglSimplePtl *oldest;

    if (IsFirstUpdate(self) && self->properties->prewarm) {
        float step = GetInterval(self->properties);

        self->time -= step;
        while (!IsFull(self->ring)) {
            self->time += step;
            Emit(self, 0.0f);
        }
    }
    Update__16AglIPtlContainerf(self, dt);
    while ((oldest = Oldest(self->ring)) != 0) {
        if (self->time - oldest->birthTime + 0.01f >= self->properties->duration) {
            Pop(self->ring);
        } else {
            break;
        }
    }
    if (self->pending < 1.0f)
        return;
    {
        float step = dt / self->pending;
        float age = 0.0f;

        do {
            Emit(self, age);
            age += step;
            self->pending -= 1.0f;
        } while (self->pending >= 1.0f);
    }
}

typedef struct AglSimplePtlContainer {
    char pad00[0x10];
    AglTPtlContainer particles;     /* 0x10 */
} AglSimplePtlContainer;

static __inline__ unsigned char IsEnabled(const AglTPtlContainer *self)
{
    return self->enabled;
}

void Update__21AglSimplePtlContainerf(AglSimplePtlContainer *self, float dt)
{
    if (IsEnabled(&self->particles))
        UpdateParticles(&self->particles, dt);
}
