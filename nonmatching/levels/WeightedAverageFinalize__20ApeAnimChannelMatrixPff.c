/* WeightedAverageFinalize__20ApeAnimChannelMatrixPff -- 112 bytes. FE.REL 0x0DAEB0 (31 placements).
 *
 * Not a match under AGENTS.md. Profile divpad:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: redundant alias or copy:: 'base = &self->rows[0][0]; p = base + i
 * * 4;' recomputed inside the outer loop, plus pointer p++ walk (the
 * original source is exact with it). Without it: first difference at body
 * byte 0x14, 0 of 31 placements exact: two setup instructions come in the
 * opposite order.
 *
 * Divides the first three floats of each of the four matrix rows by the
 * accumulated weight and marks the matrix as finalized. Does nothing when
 * the weight is zero.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct ApeAnimChannelMatrix {
    unsigned char pad_00[0x0C];     /* 0x00 */
    unsigned char finalized;        /* 0x0C */
    unsigned char pad_0D[0x23];     /* 0x0D */
    float rows[4][4];               /* 0x30 */
};

void WeightedAverageFinalize__20ApeAnimChannelMatrixPff(struct ApeAnimChannelMatrix *self, float *unused, float weight)
{
    int i;
    int j;
    float *base;
    float *p;

    if (weight != 0.0f) {
        for (i = 0; i < 4; i++) {
            base = &self->rows[0][0];
            p = base + i * 4;
            for (j = 2; j >= 0; j--) {
                *p = *p / weight;
                p++;
            }
        }
        self->finalized = 1;
    }
}
