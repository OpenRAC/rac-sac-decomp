/* Copy an RGBA value into the vertex color. */

struct AglVtxRGBA {
    unsigned char red, green, blue, alpha;
};

struct ApeRGBA {
    unsigned char red, green, blue, alpha;
};

void Set__10AglVtxRGBARC7ApeRGBA(struct AglVtxRGBA *self, const struct ApeRGBA *color)
{
    self->red = color->red;
    self->green = color->green;
    self->blue = color->blue;
    self->alpha = color->alpha;
}
