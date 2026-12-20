/* SetBindOffset__20ApeCollisionInstanceRC4AMtx -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the given matrix into the instance's bind offset at 0x20.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct ApeCollisionInstance {
    char pad_00[0x20];
    AMtx bindOffset; /* 0x20 */
} ApeCollisionInstance;

void SetBindOffset__20ApeCollisionInstanceRC4AMtx(ApeCollisionInstance *self, const AMtx *mtx)
{
    AMtx *dst = &self->bindOffset;
    u128 r0 = mtx->row[0];
    u128 r1 = mtx->row[1];
    u128 r2 = mtx->row[2];
    u128 r3 = mtx->row[3];

    dst->row[0] = r0;
    dst->row[1] = r1;
    dst->row[2] = r2;
    dst->row[3] = r3;
}
