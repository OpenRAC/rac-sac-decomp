/* GetKey__20ApeAnimChannelMatrixPf -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the current key matrix to the output.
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

void GetKey__20ApeAnimChannelMatrixPf(const ApeAnimChannelMatrix *self, float *key)
{
    CopyMatrix((AMtx *)key, &self->key);
}
