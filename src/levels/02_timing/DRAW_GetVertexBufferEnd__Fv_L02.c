/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x374AC];
    unsigned int end;
};

extern struct DrawObjManager *D_L02_1FBA84;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L02_1FBA84->end;
}
