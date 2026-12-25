/* Copy__11ApeSkeletonRC11ApeSkeleton -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies both sets of bone matrices from another skeleton and points every bone at its two matrices.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct AMtx { u128 row[4]; } AMtx;

typedef struct ApeBone {
    void *def;                      /* 0x00 */
    AMtx *local;                    /* 0x04 */
    AMtx *world;                    /* 0x08 */
    int field_0C;                   /* 0x0C */
} ApeBone;

typedef struct ApeSkeleton {
    char pad_00[0x2C];
    unsigned short boneCount;       /* 0x2C */
    char pad_2E[2];
    ApeBone *bones;                 /* 0x30 */
    AMtx *local;                    /* 0x34 */
    AMtx *world;                    /* 0x38 */
} ApeSkeleton;

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 row0 = src->row[0];
    u128 row1 = src->row[1];
    u128 row2 = src->row[2];
    u128 row3 = src->row[3];

    dst->row[0] = row0;
    dst->row[1] = row1;
    dst->row[2] = row2;
    dst->row[3] = row3;
}

void Copy__11ApeSkeletonRC11ApeSkeleton(ApeSkeleton *self, const ApeSkeleton *src)
{
    unsigned int i;

    for (i = 0; i < self->boneCount; i++) {
        CopyMtx(&self->local[i], &src->local[i]);
        CopyMtx(&self->world[i], &src->world[i]);
        self->bones[i].local = &self->local[i];
        self->bones[i].world = &self->world[i];
    }
}
