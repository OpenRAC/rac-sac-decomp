/* SyncLTM__6ApeObjRC4AMtxT1 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the local-to-world matrix as the product of the two given matrices,
 * then clears the dirty flag. The result of the product call, its destination,
 * is not used.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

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

extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);

void SyncLTM__6ApeObjRC4AMtxT1(ApeObj *self, const AMtx *local, const AMtx *parent)
{
    Mul__4AMtxRC4AMtxT1(&self->ltm, local, parent);
    self->dirty = 0;
}
