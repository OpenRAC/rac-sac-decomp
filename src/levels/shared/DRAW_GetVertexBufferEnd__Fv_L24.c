/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x487EC];
    unsigned int end;
};

extern struct DrawObjManager *D_L24_20B304;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L24_20B304->end;
}
