/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x4EBF0];
    unsigned int current;
};

extern struct DrawObjManager *D_L05_1ECF84;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L05_1ECF84->current;
}
