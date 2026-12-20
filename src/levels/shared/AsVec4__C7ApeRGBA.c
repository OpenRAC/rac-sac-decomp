/* AsVec4__C7ApeRGBA -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the colour into the given four component float vector, each
 * channel scaled from 0..255 to 0..1, and returns that vector.
 */

typedef struct AVec4 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
    float w;                        /* 0xC */
} AVec4;

typedef struct ApeRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} ApeRGBA;

AVec4 *AsVec4__C7ApeRGBA(AVec4 *out, const ApeRGBA *self)
{
    float x;
    float y;
    float z;
    float w;

    x = (float)self->r * (1.0f / 255.0f);
    y = (float)self->g * (1.0f / 255.0f);
    z = (float)self->b * (1.0f / 255.0f);
    w = (float)self->a * (1.0f / 255.0f);
    out->w = w;
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
