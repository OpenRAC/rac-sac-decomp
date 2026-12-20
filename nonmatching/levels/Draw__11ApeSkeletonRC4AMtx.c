/* Draw__11ApeSkeletonRC4AMtx -- 180 bytes. FE.REL 0x0BDE30 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x5A; 5 of 45 words differ.
 * Everything matches except which temporary registers hold values around
 * the parent lookup. Retail keeps the loaded bone object and then the
 * parent index in one temporary and holds the bone table base in the other;
 * the compiled code uses them the other way round. Mismatch class: register
 * allocation.
 *
 * Syncs the skeleton, then for each bone multiplies the bone's matrix by
 * the root matrix into a scratch matrix, and does the same for the parent
 * bone when the bone has a parent.
 *
 * Reopen with the bone table pointer read into a local before the parent
 * index is loaded, or with the parent index typed differently, so the
 * allocator picks the swapped register.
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
extern void Mul__4AMtxRC4AMtxT1(struct AMtx *self, const struct AMtx *a, const struct AMtx *b);

void Draw__11ApeSkeletonRC4AMtx(struct ApeSkeleton *self, const struct AMtx *root)
{
    struct AMtx local0;
    struct AMtx local1;
    unsigned int i;

    Sync__11ApeSkeleton(self);
    for (i = 0; i < self->boneCount; i++) {
        struct ApeSkelBone *bone = &self->bones[i];
        int parent;

        Mul__4AMtxRC4AMtxT1(&local0, bone->mtx, root);
        parent = bone->obj->parent;
        if (parent != -1)
            Mul__4AMtxRC4AMtxT1(&local1, self->bones[parent].mtx, root);
    }
}
