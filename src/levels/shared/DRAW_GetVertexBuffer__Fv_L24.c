/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x487F0];
    unsigned int current;
};

extern struct DrawObjManager *D_L24_20B304;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L24_20B304->current;
}
