/* __21AglStaticPtlContainerR17AglEmitProperties -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: sets up the base container, allocates the ring of particles
 * and fills it with particles spread over the emission period. The original
 * code tests the ring for room twice per particle: in the loop and on adding.
 */

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct AglStaticPtl {
    float x, y, z;                  /* 0x0 */
    float birthTime;                /* 0xC */
} AglStaticPtl;

typedef struct EmitShape EmitShape;

typedef struct EmitShapeVtbl {
    char pad_00[0x10];
    short delta;                    /* 0x10 */
    short index;                    /* 0x12 */
    void (*GetPoint)(void *self, AVec3 *pos, AVec3 *vel);   /* 0x14 */
} EmitShapeVtbl;

struct EmitShape {
    char pad_00[4];
    EmitShapeVtbl *vtbl;            /* 0x04 */
};

typedef struct AglEmitProperties {
    char pad_00[4];
    float duration;                 /* 0x04 */
    char pad_08[0x1C];
    unsigned int numParticles : 16; /* 0x24 */
    unsigned int flags : 16;
    char pad_28[0x2C];
    EmitShape *shape;               /* 0x54 */
} AglEmitProperties;

typedef struct PtlRing {
    char pad_00[4];
    AglStaticPtl *begin;            /* 0x04 */
    AglStaticPtl *end;              /* 0x08 */
    AglStaticPtl *head;             /* 0x0C */
    AglStaticPtl *tail;             /* 0x10 */
    unsigned int capacity;          /* 0x14 */
    unsigned int count;             /* 0x18 */
} PtlRing;

typedef struct AllocatorVtbl {
    char pad_00[0x18];
    short delta;                    /* 0x18 */
    short index;                    /* 0x1A */
    void *(*Alloc)(void *self);     /* 0x1C */
} AllocatorVtbl;

typedef struct StaticPtlAllocator {
    char pad_00[0x38];
    AllocatorVtbl *vtbl;            /* 0x38 */
} StaticPtlAllocator;

typedef struct AglStaticPtlContainer {
    AglEmitProperties *properties;  /* 0x00 */
    float time;                     /* 0x04 */
    char pad_08[0x3C];
    const void *vtable;             /* 0x44 */
    char pad_48[8];
    PtlRing *ring;                  /* 0x50 */
} AglStaticPtlContainer;

extern char _vt$t16AglTPtlContainer1Z12AglStaticPtl[];
extern char _vt$21AglStaticPtlContainer[];
extern void *__16AglIPtlContainerR17AglEmitProperties(void *self, AglEmitProperties *properties);
extern unsigned int GetNumAllocPtl__C17AglEmitProperties(const AglEmitProperties *self);
extern StaticPtlAllocator *GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglStaticPtlUi256(void);
extern void *BucketAlloc__6ApeMemUi(unsigned int size);

static __inline__ PtlRing *NewRing(void)
{
    StaticPtlAllocator *allocator = GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglStaticPtlUi256();

    return allocator->vtbl->Alloc((char *)allocator + allocator->vtbl->delta);
}

static __inline__ PtlRing *ConstructRing(PtlRing *ring, unsigned int capacity)
{
    AglStaticPtl *buffer = BucketAlloc__6ApeMemUi(capacity * sizeof(AglStaticPtl));

    ring->begin = buffer;
    ring->head = buffer;
    ring->tail = buffer;
    ring->end = buffer + capacity;
    ring->capacity = capacity;
    ring->count = 0;
    return ring;
}

static __inline__ void ConstructBase(AglStaticPtlContainer *self, AglEmitProperties *properties)
{
    PtlRing *ring;

    __16AglIPtlContainerR17AglEmitProperties(self, properties);
    self->vtable = _vt$t16AglTPtlContainer1Z12AglStaticPtl;
    ring = NewRing();
    self->ring = ConstructRing(ring, GetNumAllocPtl__C17AglEmitProperties(properties));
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

static __inline__ int IsEnd(PtlRing *ring, AglStaticPtl *ptl)
{
    return ptl == ring->end;
}

static __inline__ AglStaticPtl *Push(PtlRing *ring)
{
    AglStaticPtl *ptl;

    if (ring->count == ring->capacity) {
        return 0;
    }
    ptl = ring->head;
    ring->head = IsEnd(ring, ptl + 1) ? ring->begin : ptl + 1;
    ring->count++;
    return ptl;
}

static __inline__ void InitPtl(AglStaticPtl *ptl, float birthTime, float x, float y, float z)
{
    ptl->x = x;
    ptl->y = y;
    ptl->z = z;
    ptl->birthTime = birthTime;
}

static __inline__ void Emit(AglStaticPtlContainer *self)
{
    AglStaticPtl *ptl = Push(self->ring);

    if (ptl != 0) {
        AVec3 pos;
        AVec3 vel;
        EmitShape *shape = self->properties->shape;

        shape->vtbl->GetPoint((char *)shape + shape->vtbl->delta, &pos, &vel);
        InitPtl(ptl, self->time, pos.x, pos.y, pos.z);
    }
}

AglStaticPtlContainer *__21AglStaticPtlContainerR17AglEmitProperties(AglStaticPtlContainer *self, AglEmitProperties *properties)
{
    float step;

    ConstructBase(self, properties);
    self->vtable = _vt$21AglStaticPtlContainer;
    step = GetInterval(self->properties);
    self->time -= step;
    while (!IsFull(self->ring)) {
        self->time += step;
        Emit(self);
    }
    return self;
}
