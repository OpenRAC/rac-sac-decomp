/* Set__7ApeRGBAffff -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a colour from four floats between zero and one.
 */

typedef struct ApeRGBA {
    unsigned char r;    /* 0x00 */
    unsigned char g;    /* 0x01 */
    unsigned char b;    /* 0x02 */
    unsigned char a;    /* 0x03 */
} ApeRGBA;

void Set__7ApeRGBAffff(ApeRGBA *self, float r, float g, float b, float a)
{
    self->r = (int)(r * 255.0f);
    self->g = (int)(g * 255.0f);
    self->b = (int)(b * 255.0f);
    self->a = (int)(a * 255.0f);
}
