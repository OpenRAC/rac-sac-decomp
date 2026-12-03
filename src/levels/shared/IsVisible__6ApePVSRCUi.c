/* An empty request is visible, otherwise test the visibility mask. */

struct ApePVS {
    unsigned char prefix[0x14];
    unsigned int mask;
};

unsigned int IsVisible__6ApePVSRCUi(const struct ApePVS *self, const unsigned int *request)
{
    unsigned int visible = 0;

    if (!*request || (*request & self->mask))
        visible = 1;
    return visible;
}
