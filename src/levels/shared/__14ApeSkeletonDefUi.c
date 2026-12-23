/* __14ApeSkeletonDefUi -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a skeleton definition: allocates its bones and sets each one to the
 * identity transform with no name and no parent.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                /* 0x00 */
} AMtx;

typedef struct ApeSkeletonBone {
    AMtx transform;             /* 0x00 */
    int flags;                  /* 0x40 */
    char name[0x20];            /* 0x44 */
    short parent;               /* 0x64 */
    char pad_66[0xA];
} ApeSkeletonBone;

typedef struct ApeSkeletonDef {
    short refCount;             /* 0x0 */
    char pad_02[2];
    short boneCount;            /* 0x4 */
    char pad_06[2];
    ApeSkeletonBone *bones;     /* 0x8 */
} ApeSkeletonDef;

extern const AMtx _9AMtxConst$IDENTITY;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    out->row[0] = in->row[0];
    out->row[1] = in->row[1];
    out->row[2] = in->row[2];
    out->row[3] = in->row[3];
}

static __inline__ ApeSkeletonBone *ConstructBone(ApeSkeletonBone *self)
{
    CopyMatrix(&self->transform, &_9AMtxConst$IDENTITY);
    self->flags = 0;
    self->parent = -1;
    self->name[0] = 0;
    return self;
}

static __inline__ ApeSkeletonBone *ConstructBones(void *memory, int count)
{
    ApeSkeletonBone *bone = memory;
    int i;

    for (i = count - 1; i != -1; i--) {
        ConstructBone(bone);
        bone++;
    }
    return memory;
}

ApeSkeletonDef *__14ApeSkeletonDefUi(ApeSkeletonDef *self, unsigned int boneCount)
{
    self->refCount = 1;
    self->boneCount = boneCount;
    self->bones = ConstructBones(_Alloc__6ApeMemUi10ApeMemPooli(boneCount * sizeof(ApeSkeletonBone), 0, 16), boneCount);
    return self;
}
