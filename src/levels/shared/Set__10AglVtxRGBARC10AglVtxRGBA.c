/* Copy the four color channels in their stored order. */

struct AglVtxRGBA {
    unsigned char red, green, blue, alpha;
};

void Set__10AglVtxRGBARC10AglVtxRGBA(struct AglVtxRGBA *self, const struct AglVtxRGBA *other)
{
    self->red = other->red;
    self->green = other->green;
    self->blue = other->blue;
    self->alpha = other->alpha;
}
