/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x3B200];
    unsigned int current;
};

extern struct DrawObjManager *D_L03_27E784;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L03_27E784->current;
}
