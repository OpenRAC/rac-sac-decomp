/* SetDef__15ApeGeomInstanceP11ApeIDefBase -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a geometry instance its definition, and with it what the definition asks
 * for: a skeleton, a physics body, the topology flag and the squared draw range.
 */

typedef struct ApeSkeleton ApeSkeleton;
typedef struct ApeSkeletonDef ApeSkeletonDef;
typedef struct ApeIDefBase ApeIDefBase;
typedef struct ApePhysicsInst ApePhysicsInst;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *(*func)(void *self);
} VMethod;

typedef struct ApeTopology {
    char pad_000[0x110];
    unsigned short meshCount __attribute__((aligned(8)));  /* 0x110 */
    unsigned char flag : 1;                 /* 0x112 */
    unsigned char rest : 7;
} ApeTopology;

/* One level of detail, after the distance at which the one before it ends. */
typedef struct ApeGeomLod {
    float range;
    ApeTopology *topology;
} ApeGeomLod;

typedef struct ApeGeomDef {
    char pad_00[0x3C];
    float radius;                           /* 0x3C */
    char pad_40[0x2C];
    void *physics;                          /* 0x6C */
    unsigned char lodCount;                 /* 0x70 */
    char pad_71[7];
    ApeGeomLod lods[4];                     /* 0x78 */
    int field_98;                           /* 0x98 */
    ApeSkeletonDef *skeleton;               /* 0x9C */
} ApeGeomDef;

typedef struct ApeGeomInstance {
    char pad_000[0xC];
    const VMethod *vtbl;                    /* 0x00C */
    char pad_010[0xBC];
    ApeGeomDef *def;                        /* 0x0CC */
    char pad_0D0[0x50];
    ApePhysicsInst *physics;                /* 0x120 */
    char pad_124[8];
    float rangeSquared;                     /* 0x12C */
    unsigned long long flags;               /* 0x130 */
} ApeGeomInstance;

extern void SetDef__6ApeObjP11ApeIDefBase(void *self, ApeIDefBase *def);
extern ApeSkeleton *Create__11ApeSkeletonRC14ApeSkeletonDef(const ApeSkeletonDef *def);
extern void SetSkeleton__11ApeInstanceP11ApeSkeleton(ApeGeomInstance *self, ApeSkeleton *skeleton);
extern void SetDef__10ApePhysicsP11ApeInstanceP11ApeIDefBase(ApeGeomInstance *instance, ApeIDefBase *def);
extern void AddToWorld__10ApePhysicsP14ApePhysicsInst(ApePhysicsInst *physics);

static __inline__ void *GetSkeleton(ApeGeomInstance *self)
{
    return self->vtbl[7].func((char *)self + self->vtbl[7].delta);
}

static __inline__ const ApeGeomLod *GetLod(const ApeGeomDef *self, int index)
{
    return &self->lods[index];
}

static __inline__ unsigned char HasFlag(const ApeTopology *topology)
{
    return topology->flag;
}

static __inline__ void SetRange(ApeGeomInstance *self, float range)
{
    self->rangeSquared = range * range;
}

void SetDef__15ApeGeomInstanceP11ApeIDefBase(ApeGeomInstance *self, ApeIDefBase *def)
{
    if (def != (ApeIDefBase *)self->def) {
        ApeGeomDef *geom;

        SetDef__6ApeObjP11ApeIDefBase(self, def);
        geom = self->def;
        if (geom != 0) {
            if (geom->skeleton != 0 && GetSkeleton(self) == 0)
                SetSkeleton__11ApeInstanceP11ApeSkeleton(self, Create__11ApeSkeletonRC14ApeSkeletonDef(geom->skeleton));
            if (geom->physics != 0) {
                SetDef__10ApePhysicsP11ApeInstanceP11ApeIDefBase(self, def);
                AddToWorld__10ApePhysicsP14ApePhysicsInst(self->physics);
            }
            self->flags = (self->flags & ~(1ULL << 50)) | ((unsigned long long)HasFlag(geom->lods[0].topology) << 50);
            SetRange(self, GetLod(geom, geom->lodCount)->range + geom->radius);
        } else {
            self->rangeSquared = 0.0f;
            self->flags &= ~(1ULL << 50);
        }
    }
}
