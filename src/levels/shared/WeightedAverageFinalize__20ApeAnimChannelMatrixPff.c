/* WeightedAverageFinalize__20ApeAnimChannelMatrixPff -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a weighted average of matrices: divides the axes and the position by the total
 * weight and marks the result as ready.
 */

typedef struct ApeAnimChannelMatrix {
    char pad_00[0xC];
    unsigned char finalized;        /* 0x0C */
    char pad_0D[0x23];
    float rows[4][4];               /* 0x30 */
} ApeAnimChannelMatrix;

static __inline__ float *GetRow(float (*rows)[4], int row) { return rows[row]; }

void WeightedAverageFinalize__20ApeAnimChannelMatrixPff(ApeAnimChannelMatrix *self,
                                                        float *result, float totalWeight)
{
    int row;
    int column;

    if (totalWeight != 0.0f) {
        for (row = 0; row < 4; row++) {
            float *values = GetRow(self->rows, row);
            for (column = 0; column < 3; column++)
                values[column] /= totalWeight;
        }
        self->finalized = 1;
    }
}
