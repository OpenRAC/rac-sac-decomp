/* Set__10AglVtxRGBAUi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the colour of a vertex from a packed colour, red in the highest byte.
 */

typedef struct AglVtxRGBA {
    unsigned char r, g, b, a;
} AglVtxRGBA;

static __inline__ void SetBytes(AglVtxRGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    self->r = r;
    self->g = g;
    self->b = b;
    self->a = a;
}

void Set__10AglVtxRGBAUi(AglVtxRGBA *self, unsigned int color)
{
    SetBytes(self, color >> 24, color >> 16, color >> 8, color);
}
