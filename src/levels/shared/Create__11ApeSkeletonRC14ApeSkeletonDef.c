/* Create__11ApeSkeletonRC14ApeSkeletonDef -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates and constructs a skeleton, then computes the local matrix of every
 * bone with a parent from its world matrix and the inverse of the parent's.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                    /* 0x00 */
} AMtx;

typedef struct ApeBoneDef {
    char pad_00[0x64];
    short parent;                   /* 0x64 */
    char pad_66[0x70 - 0x66];
} ApeBoneDef;


typedef struct ApeBone {
    const ApeBoneDef *def;          /* 0x00 */
    AMtx *localMtx;                 /* 0x04 */
    AMtx *worldMtx;                 /* 0x08 */
    void *scale;                    /* 0x0C */
} ApeBone;

typedef struct ApeSkeleton {
    char pad_00[0x20];
    const void *def;                /* 0x20 */
    void *data;                     /* 0x24 */
    unsigned int size;              /* 0x28 */
    unsigned short boneCount;       /* 0x2C */
    unsigned char balanceIndex;     /* 0x2E */
    unsigned char dirty : 1;        /* 0x2F */
    unsigned char scaled : 1;
    ApeBone *bones;                 /* 0x30 */
    AMtx *localMtx;                 /* 0x34 */
    AMtx *worldMtx;                 /* 0x38 */
    void *scales;                   /* 0x3C */
    short *parents;                 /* 0x40 */
} __attribute__((aligned(16))) ApeSkeleton;


struct ApeSkeletonDef;

struct VtblEntry {
    short delta;                    /* 0x0 */
    short index;                    /* 0x2 */
    void *(*func)(void *);          /* 0x4 */
};

struct ApeAllocator {
    char pad_00[0x38];
    struct VtblEntry *vtbl;         /* 0x38 */
};

extern struct ApeAllocator *GetAllocator__t14ApeTMemClassFL2Z11ApeSkeletonUi128(void);
extern ApeSkeleton *__11ApeSkeletonRC14ApeSkeletonDef(void *mem, const struct ApeSkeletonDef *def);
extern void Inv__4AMtxRC4AMtx(AMtx *out, const AMtx *in);
extern void Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);

static __inline__ ApeBone *GetBone(ApeSkeleton *self, int index)
{
    return &self->bones[index];
}

static __inline__ void *AllocSkeleton(void)
{
    struct ApeAllocator *alloc = GetAllocator__t14ApeTMemClassFL2Z11ApeSkeletonUi128();
    struct VtblEntry *e = &alloc->vtbl[3];

    return e->func((char *)alloc + e->delta);
}

ApeSkeleton *Create__11ApeSkeletonRC14ApeSkeletonDef(const struct ApeSkeletonDef *def)
{
    ApeSkeleton *self = __11ApeSkeletonRC14ApeSkeletonDef(AllocSkeleton(), def);
    unsigned int i;

    for (i = 0; i < self->boneCount; i++) {
        ApeBone *bone = &self->bones[i];

        if (bone->def->parent != -1) {
            AMtx inverse;
            AMtx parentMtx = *GetBone(self, bone->def->parent)->worldMtx;
            AMtx boneMtx = *bone->worldMtx;

            Inv__4AMtxRC4AMtx(&inverse, &parentMtx);
            Mul__4AMtxRC4AMtxT1(bone->localMtx, &boneMtx, &inverse);
        }
    }
    return self;
}
