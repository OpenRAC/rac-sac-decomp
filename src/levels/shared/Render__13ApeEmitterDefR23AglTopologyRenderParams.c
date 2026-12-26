/* Render__13ApeEmitterDefR23AglTopologyRenderParams -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the particles of an emitter that is visible and near enough to the camera, either right
 * now or through the queue of the emitters.
 */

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

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

typedef struct AglLight AglLight;

typedef struct AglTopologyRenderParams {
    AMtx world;                 /* 0x00 */
    AglLight *lights;           /* 0x40 */
    signed char channel;        /* 0x44 */
    unsigned char alpha;        /* 0x45 */
} AglTopologyRenderParams;

extern AMtx D_FE_00225780;           /* the matrix of the camera */

static __inline__ const AVec3 *MtxPosition(const AMtx *mtx)
{
    return &mtx->r[3];
}

typedef struct AglIPtlContainer AglIPtlContainer;

typedef struct VirtualEntry {
    short offset;               /* 0x00 */
    short unk_02;               /* 0x02 */
    void *function;             /* 0x04 */
} VirtualEntry;

typedef struct AglIPtlContainerVtbl {
    VirtualEntry unk_00[3];     /* 0x00 */
    VirtualEntry render;        /* 0x18 */
    VirtualEntry unk_20[2];     /* 0x20 */
    VirtualEntry isVisible;     /* 0x30 */
} AglIPtlContainerVtbl;

struct AglIPtlContainer {
    int unk_00[17];             /* 0x00 */
    const AglIPtlContainerVtbl *vtbl; /* 0x44 */
};

typedef struct ApeEmitterParams {
    int unk_00[13];             /* 0x00 */
    float cullDistance;         /* 0x34 */
    int unk_38;                 /* 0x38 */
    int renderNow;              /* 0x3C */
} ApeEmitterParams;

typedef struct ApeEmitterDef {
    int unk_00[28];             /* 0x00 */
    const ApeEmitterParams *params; /* 0x70 */
    AglIPtlContainer *container; /* 0x74 */
} ApeEmitterDef;

typedef int (*IsVisibleFunc)(void *self);
typedef int (*RenderFunc)(void *self, const AMtx *world, AglLight *lights, unsigned int flags);

extern void AddToRenderQueue__16ApeEmitterDefMgrP16AglIPtlContainerRC4AMtxP8AglLightUif(AglIPtlContainer *container,
    const AMtx *world, AglLight *lights, unsigned int flags, float distanceSq);

static __inline__ int IsVisible(AglIPtlContainer *self)
{
    return ((IsVisibleFunc)self->vtbl->isVisible.function)((char *)self + self->vtbl->isVisible.offset);
}

static __inline__ int RenderContainer(AglIPtlContainer *self, const AMtx *world, AglLight *lights, unsigned int flags)
{
    return ((RenderFunc)self->vtbl->render.function)((char *)self + self->vtbl->render.offset, world, lights, flags);
}

int Render__13ApeEmitterDefR23AglTopologyRenderParams(ApeEmitterDef *self, const AglTopologyRenderParams *params)
{
    AVec3 offset;
    float distanceSq;

    if (!IsVisible(self->container)) {
        return 0;
    }
    VecDifference(&offset, &params->world.r[3], MtxPosition(&D_FE_00225780));
    distanceSq = VecDot(&offset, &offset);
    if (distanceSq >= self->params->cullDistance * self->params->cullDistance) {
        return 0;
    }
    if (!self->params->renderNow) {
        AddToRenderQueue__16ApeEmitterDefMgrP16AglIPtlContainerRC4AMtxP8AglLightUif(self->container, &params->world, params->lights, 0,
            distanceSq);
        return 1;
    }
    return RenderContainer(self->container, &params->world, params->lights, (params->channel << 8) | 4);
}
