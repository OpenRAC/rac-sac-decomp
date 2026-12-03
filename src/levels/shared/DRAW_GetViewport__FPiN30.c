/* Read the four viewport components. */

struct DrawViewport {
    unsigned char prefix[0x40];
    unsigned short components[4];
};

struct DrawContext {
    unsigned char prefix[0x1C094];
    struct DrawViewport *viewport;
};

extern struct DrawContext *D_FE_0F06F4;

void DRAW_GetViewport__FPiN30(int *first, int *second, int *third, int *fourth)
{
    *first = D_FE_0F06F4->viewport->components[0];
    *second = D_FE_0F06F4->viewport->components[1];
    *third = D_FE_0F06F4->viewport->components[2];
    *fourth = D_FE_0F06F4->viewport->components[3];
}
