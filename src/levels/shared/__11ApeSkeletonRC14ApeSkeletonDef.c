/* __11ApeSkeletonRC14ApeSkeletonDef -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Skeleton constructor: picks the skeleton's turn for load balancing, then
 * allocates one block for the matrices, scales, parent indices and bones and
 * constructs the bones from their definitions. The end of the last array is
 * computed too, by a call whose result is dropped. The data pointer and the size
 * are first set to zero and then overwritten, and each bone's address is tested
 * for null before the construction.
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

typedef struct ApeSkeletonDef {
    char pad_00[0x4];
    unsigned short boneCount;       /* 0x04 */
    ApeBoneDef *bones;              /* 0x08 */
} ApeSkeletonDef;

typedef struct ApeBone {
    const ApeBoneDef *def;          /* 0x00 */
    AMtx *localMtx;                 /* 0x04 */
    AMtx *worldMtx;                 /* 0x08 */
    u128 *scale;                    /* 0x0C */
} ApeBone;

typedef struct ApeSkeleton {
    char pad_00[0x20];
    const ApeSkeletonDef *def;      /* 0x20 */
    void *data;                     /* 0x24 */
    unsigned int size;              /* 0x28 */
    unsigned short boneCount;       /* 0x2C */
    unsigned char balanceIndex;     /* 0x2E */
    unsigned char dirty : 1;        /* 0x2F */
    unsigned char scaled : 1;
    ApeBone *bones;                 /* 0x30 */
    AMtx *localMtx;                 /* 0x34 */
    AMtx *worldMtx;                 /* 0x38 */
    u128 *scales;                   /* 0x3C */
    short *parents;                 /* 0x40 */
} __attribute__((aligned(16))) ApeSkeleton;


typedef struct AglGlobals {
    char pad_00[0xB9];
    unsigned char balanceCount;     /* 0xB9 */
} AglGlobals;

extern AglGlobals gaglGlobals;
extern unsigned char _11ApeSkeleton$s_loadBalanceCnt;
extern const u128 _10AVec3Const$ONE;
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);
extern ApeBone *__7ApeBoneRC10ApeBoneDefP4AMtxT2P5AVec3(ApeBone *self, const ApeBoneDef *def,
    AMtx *localMtx, AMtx *worldMtx, u128 *scale);

static __inline__ void CopyVector(u128 *out, const u128 *in)
{
    *out = *in;
}

static __inline__ const ApeBoneDef *GetBoneDef(const ApeSkeletonDef *def, unsigned int i)
{
    return &def->bones[i];
}

static __inline__ int GetParent(const ApeBoneDef *bone)
{
    return bone->parent;
}

static __inline__ unsigned char NextTurn(unsigned char *count)
{
    unsigned char turn = *count;

    *count = turn + 1;
    return turn;
}

/* Constructs one bone in place, as C++ placement new does. */
static __inline__ void ConstructBone(ApeBone *bone, ApeSkeleton *self, const ApeSkeletonDef *def,
    unsigned int i)
{
    if (bone != 0) {
        __7ApeBoneRC10ApeBoneDefP4AMtxT2P5AVec3(bone, &def->bones[i], &self->localMtx[i],
            &self->worldMtx[i], &self->scales[i]);
    }
}

ApeSkeleton *__11ApeSkeletonRC14ApeSkeletonDef(ApeSkeleton *self, const ApeSkeletonDef *def)
{
    unsigned int i;
    void *p;
    int turn;
    int index;

    self->def = def;
    self->data = 0;
    self->size = 0;
    self->boneCount = def->boneCount;
    turn = NextTurn(&_11ApeSkeleton$s_loadBalanceCnt);
    index = gaglGlobals.balanceCount > 1 ? turn % gaglGlobals.balanceCount : 0;
    self->balanceIndex = index;
    self->dirty = 1;
    self->scaled = 0;
    self->size = ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(AMtx), 16);
    self->size += ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(AMtx), 16);
    self->size += ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(u128), 16);
    self->size += ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(ApeBone), 16);
    self->size += ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(short), 16);

    p = BucketAlloc__6ApeMemUi(self->size);
    self->data = p;
    self->localMtx = p;
    p = ApePtrAdd__H1Zv_PX01Ui_PX01(p, ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(AMtx), 16));
    self->worldMtx = p;
    p = ApePtrAdd__H1Zv_PX01Ui_PX01(p, ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(AMtx), 16));
    self->scales = p;
    p = ApePtrAdd__H1Zv_PX01Ui_PX01(p, ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(u128), 16));
    self->parents = p;
    p = ApePtrAdd__H1Zv_PX01Ui_PX01(p, ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(short), 16));
    self->bones = p;
    ApePtrAdd__H1Zv_PX01Ui_PX01(p, ApeAlign__H1ZUi_X01Ui_X01(self->boneCount * sizeof(ApeBone), 16));

    for (i = 0; i < self->boneCount; i++) {
        ConstructBone(&self->bones[i], self, def, i);
        self->parents[i] = GetParent(GetBoneDef(def, i));
        CopyVector(&self->scales[i], &_10AVec3Const$ONE);
    }
    return self;
}
