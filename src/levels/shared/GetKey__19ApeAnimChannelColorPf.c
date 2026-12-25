/* GetKey__19ApeAnimChannelColorPf -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the four components of the current key to an array of floats.
 */

typedef struct ApeAnimChannelColor {
    char pad_00[0x30];
    float r, g, b, a;    /* 0x30: current key */
} ApeAnimChannelColor;

void GetKey__19ApeAnimChannelColorPf(const ApeAnimChannelColor *self, float *key)
{
    *key++ = self->r;
    *key++ = self->g;
    *key++ = self->b;
    *key = self->a;
}
