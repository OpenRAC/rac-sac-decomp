/* SetLTM__6ApeObjRC4AMtx -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the local-to-world matrix of the object and clears its dirty flag.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0];
    u128 r1 = src->row[1];
    u128 r2 = src->row[2];
    u128 r3 = src->row[3];

    dst->row[0] = r0;
    dst->row[1] = r1;
    dst->row[2] = r2;
    dst->row[3] = r3;
}

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    AMtx ltm;                       /* 0x50 */
    char pad_90[0x10];
    AMtx *animMtx;                  /* 0xA0 */
    unsigned long long unk_A4_0 : 1;
    unsigned long long unk_A4_1 : 1;
    unsigned long long scaled : 1;
    unsigned long long unk_A4_3 : 1;
    unsigned long long dirty : 1;
} ApeObj;

void SetLTM__6ApeObjRC4AMtx(ApeObj *self, const AMtx *ltm)
{
    CopyMatrix(&self->ltm, ltm);
    self->dirty = 0;
}
