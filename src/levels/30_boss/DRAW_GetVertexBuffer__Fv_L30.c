/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x54FF0];
    unsigned int current;
};

extern struct DrawObjManager *D_L30_246C04;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L30_246C04->current;
}
