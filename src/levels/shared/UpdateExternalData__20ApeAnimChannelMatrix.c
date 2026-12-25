/* UpdateExternalData__20ApeAnimChannelMatrix -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the matrix that the channel drives by the animated matrix, when it has changed.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct AMtx { u128 row[4]; } AMtx;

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

typedef struct ApeAnimChannelMatrix {
    char pad_00[4];
    AMtx *target;                   /* 0x04 */
    char pad_08[4];
    unsigned char dirty;            /* 0x0C */
    char pad_0D[0x1B];
    unsigned int semantic;          /* 0x28 */
    char pad_2C[4];
    AMtx value;                     /* 0x30 */
} ApeAnimChannelMatrix;

extern AMtx *Mul__4AMtxRC4AMtx(AMtx *self, const AMtx *other);

void UpdateExternalData__20ApeAnimChannelMatrix(ApeAnimChannelMatrix *self)
{
    if (self->dirty) {
        if (self->semantic == 0x26DD0A) {
            AMtx *target = self->target;

            if (target != 0) {
                CopyMtx(target, Mul__4AMtxRC4AMtx(target, &self->value));
            }
        }
        self->dirty = 0;
    }
}
