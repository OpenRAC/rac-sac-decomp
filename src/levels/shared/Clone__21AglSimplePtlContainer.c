/* Clone__21AglSimplePtlContainer -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a new simple particle container with the same emitter properties,
 * copies the base state into it and returns its base part.
 */

typedef struct AglEmitProperties AglEmitProperties;

typedef struct AglSimplePtl {
    char pad_00[0x20];
} AglSimplePtl;

/* Ring buffer of particles. */
typedef struct PtlRingBuf {
    char pad_00[0x4];
    AglSimplePtl *begin;        /* 0x04 */
    AglSimplePtl *end;          /* 0x08 */
    AglSimplePtl *tail;         /* 0x0C */
    AglSimplePtl *head;         /* 0x10 */
    int capacity;               /* 0x14 */
    int count;                  /* 0x18 */
} PtlRingBuf;

typedef struct VtEntry {
    short delta;
    short index;
    void *(*fn)(void *self);
} VtEntry;

typedef struct RingBufAllocator {
    char pad_00[0x38];
    VtEntry *vtable;            /* 0x38 */
} RingBufAllocator;

typedef struct PtlContainerBase {
    AglEmitProperties *properties; /* 0x00 */
    char pad_04[0x40];
    const void *vtable;         /* 0x44 */
    char pad_48[0x8];
    PtlRingBuf *particles;      /* 0x50 */
    char pad_54[0xC];
} PtlContainerBase;

typedef struct AglSimplePtlContainer {
    char pad_00[0x10];
    PtlContainerBase base;      /* 0x10 */
} AglSimplePtlContainer;

extern char _vt$t16AglTPtlContainer1Z12AglSimplePtl[];
extern char _vt$21AglSimplePtlContainer[];
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern RingBufAllocator *GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256(void);
extern PtlContainerBase *__16AglIPtlContainerR17AglEmitProperties(PtlContainerBase *self, AglEmitProperties *properties);
extern int GetNumAllocPtl__C17AglEmitProperties(const AglEmitProperties *self);
extern void Copy__16AglIPtlContainerRC16AglIPtlContainer(PtlContainerBase *self, const PtlContainerBase *other);

static __inline__ PtlRingBuf *AllocRingBuf(void)
{
    RingBufAllocator *alloc = GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256();

    return alloc->vtable[3].fn((char *)alloc + alloc->vtable[3].delta);
}

static __inline__ PtlRingBuf *ConstructRingBuf(PtlRingBuf *self, int capacity)
{
    AglSimplePtl *data = BucketAlloc__6ApeMemUi(capacity * sizeof(AglSimplePtl));

    self->capacity = capacity;
    self->head = self->tail = self->begin = data;
    self->end = data + capacity;
    self->count = 0;
    return self;
}

static __inline__ PtlContainerBase *ConstructBase(PtlContainerBase *self, AglEmitProperties *properties)
{
    PtlRingBuf *particles;

    __16AglIPtlContainerR17AglEmitProperties(self, properties);
    self->vtable = _vt$t16AglTPtlContainer1Z12AglSimplePtl;
    particles = AllocRingBuf();
    self->particles = ConstructRingBuf(particles, GetNumAllocPtl__C17AglEmitProperties(properties));
    return self;
}

static __inline__ AglSimplePtlContainer *ConstructContainer(AglSimplePtlContainer *self, AglEmitProperties *properties)
{
    ConstructBase(&self->base, properties);
    self->base.vtable = _vt$21AglSimplePtlContainer;
    return self;
}

PtlContainerBase *Clone__21AglSimplePtlContainer(AglSimplePtlContainer *self)
{
    const PtlContainerBase *source = &self->base;
    AglSimplePtlContainer *clone;

    clone = ConstructContainer(BucketAlloc__6ApeMemUi(sizeof(AglSimplePtlContainer)), self->base.properties);
    Copy__16AglIPtlContainerRC16AglIPtlContainer(&clone->base, source);
    return clone ? &clone->base : 0;
}
