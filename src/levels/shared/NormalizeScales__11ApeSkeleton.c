/* NormalizeScales__11ApeSkeleton -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the scale of every bone to one.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                    /* 0x00 */
} AMtx;

typedef struct ApeSkeleton {
    char pad_00[0x20];
    const void *def;                /* 0x20 */
    void *data;                     /* 0x24 */
    unsigned int size;              /* 0x28 */
    unsigned short boneCount;       /* 0x2C */
    unsigned char balanceIndex;     /* 0x2E */
    unsigned char dirty : 1;        /* 0x2F */
    unsigned char scaled : 1;
    void *bones;                    /* 0x30 */
    AMtx *localMtx;                 /* 0x34 */
    AMtx *worldMtx;                 /* 0x38 */
    u128 *scales;                   /* 0x3C */
    short *parents;                 /* 0x40 */
} __attribute__((aligned(16))) ApeSkeleton;


extern const u128 _10AVec3Const$ONE;

static __inline__ void CopyVector(u128 *out, const u128 *in)
{
    *out = *in;
}

void NormalizeScales__11ApeSkeleton(ApeSkeleton *self)
{
    unsigned int i;

    for (i = 0; i < self->boneCount; i++) {
        CopyVector(&self->scales[i], &_10AVec3Const$ONE);
    }
}
