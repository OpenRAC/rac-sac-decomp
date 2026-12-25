/* SetKeyLocal__19ApeAnimChannelColorPf -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the four components of the current key from an array of floats.
 */

typedef struct ApeAnimChannelColor {
    char pad_00[0x30];
    float r, g, b, a;    /* 0x30: current key */
} ApeAnimChannelColor;

void SetKeyLocal__19ApeAnimChannelColorPf(ApeAnimChannelColor *self, const float *key)
{
    self->r = *key++;
    self->g = *key++;
    self->b = *key++;
    self->a = *key;
}
