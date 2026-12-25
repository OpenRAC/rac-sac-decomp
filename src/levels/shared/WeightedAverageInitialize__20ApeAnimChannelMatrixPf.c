/* WeightedAverageInitialize__20ApeAnimChannelMatrixPf -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the first three components of each row of the accumulated matrix.
 */

typedef struct ApeAnimChannelMatrix ApeAnimChannelMatrix;

void WeightedAverageInitialize__20ApeAnimChannelMatrixPf(ApeAnimChannelMatrix *self, float *accum)
{
    int i, j;

    for (i = 0; i < 4; i++) {
        float *row = accum + i * 4;

        for (j = 0; j < 3; j++) {
            row[j] = 0.0f;
        }
    }
}
