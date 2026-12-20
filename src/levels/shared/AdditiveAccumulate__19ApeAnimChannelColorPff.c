/* AdditiveAccumulate__19ApeAnimChannelColorPff -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the weighted difference between the current and the base color of
 * the channel to the four accumulated components.
 */

struct ApeAnimChannelColor {
    unsigned char prefix[0xC];
    unsigned char dirty;            /* 0xC */
    unsigned char padding[0x23];
    float components[8];            /* 0x30: current color, then base color */
};

void AdditiveAccumulate__19ApeAnimChannelColorPff(struct ApeAnimChannelColor *self,
                                                  float *accum, float weight)
{
    int i;

    for (i = 0; i < 4; i++) {
        accum[i] += (self->components[i] - self->components[i + 4]) * weight;
    }
}
