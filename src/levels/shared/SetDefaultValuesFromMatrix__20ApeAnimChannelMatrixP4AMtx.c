/* SetDefaultValuesFromMatrix__20ApeAnimChannelMatrixP4AMtx -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the default key matrix to the identity; the matrix passed in is not
 * used.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct ApeAnimChannelMatrix {
    char pad_00[0x30];
    AMtx key;                       /* 0x30: current key */
    AMtx defaultKey;                /* 0x70 */
} ApeAnimChannelMatrix;

extern const AMtx _9AMtxConst$IDENTITY;

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 row0 = in->row[0];
    u128 row1 = in->row[1];
    u128 row2 = in->row[2];
    u128 row3 = in->row[3];

    out->row[0] = row0;
    out->row[1] = row1;
    out->row[2] = row2;
    out->row[3] = row3;
}

void SetDefaultValuesFromMatrix__20ApeAnimChannelMatrixP4AMtx(ApeAnimChannelMatrix *self, const AMtx *matrix)
{
    CopyMatrix(&self->defaultKey, &_9AMtxConst$IDENTITY);
}
