/* Update__t16AglTPtlContainer1Z12AglStaticPtlf -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a prewarmed container at its first update, drops the particles that
 * have outlived their duration and emits the ones due in this time step.
 * The velocity that the emit shape returns is not used: these particles stand still.
 * The prewarm loop tests for a full ring, and the emission tests it again, as the retail code does.
 */

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct AglStaticPtl {
    float x, y, z;                  /* 0x00 */
    float birthTime;                /* 0x0C */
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
    unsigned int unk_24_16 : 1;
    unsigned int inheritVelocity : 1;
    unsigned int prewarm : 1;
    unsigned int unk_24_19 : 13;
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

typedef struct AglIPtlContainer {
    AglEmitProperties *properties;  /* 0x00 */
    float time;                     /* 0x04 */
    char pad_08[4];
    float pending;                  /* 0x0C */
    char pad_10[0x20];
    AVec3 velocity;                 /* 0x30 */
    unsigned char enabled : 1;      /* 0x40 */
    unsigned char firstUpdate : 1;
    char pad_41[0xF];
    PtlRing *ring;                  /* 0x50 */
} AglIPtlContainer;

extern float GetAge__16AglIPtlContainerf(AglIPtlContainer *self, float birthTime);
extern void Update__16AglIPtlContainerf(AglIPtlContainer *self, float dt);

static __inline__ unsigned char IsFirstUpdate(const AglIPtlContainer *self)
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

static __inline__ AglStaticPtl *Oldest(PtlRing *ring)
{
    return ring->count != 0 ? ring->tail : 0;
}

static __inline__ void Pop(PtlRing *ring)
{
    ring->tail = IsEnd(ring, ring->tail + 1) ? ring->begin : ring->tail + 1;
    ring->count--;
}

static __inline__ void Init(AglStaticPtl *ptl, float time, float x, float y, float z)
{
    ptl->x = x;
    ptl->y = y;
    ptl->z = z;
    ptl->birthTime = time;
}

static __inline__ void Emit(AglIPtlContainer *self)
{
    AglStaticPtl *ptl = Push(self->ring);

    if (ptl != 0) {
        AVec3 pos;
        AVec3 vel;
        EmitShape *shape = self->properties->shape;

        shape->vtbl->GetPoint((char *)shape + shape->vtbl->delta, &pos, &vel);
        Init(ptl, self->time, pos.x, pos.y, pos.z);
    }
}

void Update__t16AglTPtlContainer1Z12AglStaticPtlf(AglIPtlContainer *self, float dt)
{
    AglStaticPtl *oldest;

    if (IsFirstUpdate(self) && self->properties->prewarm) {
        float step = GetInterval(self->properties);

        self->time -= step;
        while (!IsFull(self->ring)) {
            self->time += step;
            Emit(self);
        }
    }
    Update__16AglIPtlContainerf(self, dt);
    while ((oldest = Oldest(self->ring)) != 0) {
        if (GetAge__16AglIPtlContainerf(self, oldest->birthTime) + 0.01f >= self->properties->duration) {
            Pop(self->ring);
        } else {
            break;
        }
    }
    if (self->pending < 1.0f) {
        return;
    }
    do {
        Emit(self);
        self->pending -= 1.0f;
    } while (self->pending >= 1.0f);
}
