/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x24380];
    unsigned int current;
};

extern struct DrawObjManager *D_L04_272D84;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L04_272D84->current;
}
