/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x4D670];
    unsigned int current;
};

extern struct DrawObjManager *D_L29_267B04;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L29_267B04->current;
}
