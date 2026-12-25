/* SetKeyLocal__20ApeAnimChannelMatrixPf -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the current key matrix from the given values.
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

void SetKeyLocal__20ApeAnimChannelMatrixPf(ApeAnimChannelMatrix *self, const float *key)
{
    CopyMatrix(&self->key, (const AMtx *)key);
}
