/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x2437C];
    unsigned int end;
};

extern struct DrawObjManager *D_L04_272D84;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L04_272D84->end;
}
