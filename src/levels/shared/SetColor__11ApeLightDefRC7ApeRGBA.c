/* SetColor__11ApeLightDefRC7ApeRGBA -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores a light's colour from an 8-bit RGBA value, scaling each channel
 * to the 0..1 float range.
 */

typedef struct ApeRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} ApeRGBA;

typedef struct ApeLightDef {
    char pad_00[0x80];
    float colour[3];                /* 0x80: r, g, b */
} ApeLightDef;

void SetColor__11ApeLightDefRC7ApeRGBA(ApeLightDef *self, const ApeRGBA *rgba)
{
    float *c = self->colour;
    float r = rgba->r;
    float g = rgba->g;
    float b = rgba->b;

    c[0] = r * (1.0f / 255.0f);
    c[2] = b * (1.0f / 255.0f);
    c[1] = g * (1.0f / 255.0f);
}
