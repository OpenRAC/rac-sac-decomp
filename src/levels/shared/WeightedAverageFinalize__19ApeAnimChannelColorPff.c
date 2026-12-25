/* WeightedAverageFinalize__19ApeAnimChannelColorPff -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Divides the accumulated color by the total weight, when there is one, and
 * marks the channel as changed.
 */

typedef struct ApeAnimChannelColor {
    char pad_00[0xC];
    unsigned char dirty;            /* 0x0C */
    char pad_0D[0x23];
    float components[4];            /* 0x30: current color */
} ApeAnimChannelColor;

void WeightedAverageFinalize__19ApeAnimChannelColorPff(ApeAnimChannelColor *self, float *accum, float weight)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (weight != 0.0f) {
            self->components[i] = accum[i] / weight;
        }
    }
    self->dirty = 1;
}
