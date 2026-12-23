/* Draw__11ApeSkeletonRC4AMtx -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Syncs the skeleton and transforms each bone matrix, and that of its parent, by the root matrix.
 */

struct AMtx {
    float m[4][4];
};

struct ApeSkelObj {
    char pad_00[0x64];
    short parent;               /* 0x64 */
};

struct ApeSkelBone {
    struct ApeSkelObj *obj;     /* 0x00 */
    char pad_04[0x4];
    struct AMtx *mtx;           /* 0x08 */
    char pad_0C[0x4];
};

struct ApeSkeleton {
    char pad_00[0x2C];
    unsigned short boneCount;   /* 0x2C */
    char pad_2E[0x2];
    struct ApeSkelBone *bones;  /* 0x30 */
};

extern void Sync__11ApeSkeleton(struct ApeSkeleton *self);
extern struct AMtx *Mul__4AMtxRC4AMtxT1(struct AMtx *self, const struct AMtx *a, const struct AMtx *b);

static __inline__ struct ApeSkelBone *GetBone(struct ApeSkeleton *self, int i)
{
    return &self->bones[i];
}

void Draw__11ApeSkeletonRC4AMtx(struct ApeSkeleton *self, const struct AMtx *root)
{
    struct AMtx local0;
    struct AMtx local1;
    unsigned int i;

    Sync__11ApeSkeleton(self);
    for (i = 0; i < self->boneCount; i++) {
        struct ApeSkelBone *bone = GetBone(self, i);
        int parent;

        Mul__4AMtxRC4AMtxT1(&local0, bone->mtx, root);
        parent = bone->obj->parent;
        if (parent != -1)
            Mul__4AMtxRC4AMtxT1(&local1, GetBone(self, parent)->mtx, root);
    }
}
