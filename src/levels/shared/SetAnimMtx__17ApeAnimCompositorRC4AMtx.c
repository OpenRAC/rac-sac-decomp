/* SetAnimMtx__17ApeAnimCompositorRC4AMtx -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the given matrix into the animation matrix of the compositor.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                    /* 0x00 */
} AMtx;

typedef struct ApeAnimCompositor {
    char pad_00[0x2C];
    AMtx *animMtx;                  /* 0x2C */
} ApeAnimCompositor;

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

void SetAnimMtx__17ApeAnimCompositorRC4AMtx(ApeAnimCompositor *self, const AMtx *mtx)
{
    CopyMtx(self->animMtx, mtx);
}
