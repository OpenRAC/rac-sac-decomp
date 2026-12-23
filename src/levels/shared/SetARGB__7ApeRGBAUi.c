/* SetARGB__7ApeRGBAUi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the four colour channels from a packed ARGB value.
 */

typedef struct ApeRGBA {
    unsigned char r;            /* 0x0 */
    unsigned char g;            /* 0x1 */
    unsigned char b;            /* 0x2 */
    unsigned char a;            /* 0x3 */
} ApeRGBA;

void SetARGB__7ApeRGBAUi(ApeRGBA *self, unsigned int argb)
{
    self->b = argb;
    self->g = argb >> 8;
    self->r = argb >> 16;
    self->a = argb >> 24;
}
