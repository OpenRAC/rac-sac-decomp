/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x374B0];
    unsigned int current;
};

extern struct DrawObjManager *D_L02_1FBA84;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L02_1FBA84->current;
}
