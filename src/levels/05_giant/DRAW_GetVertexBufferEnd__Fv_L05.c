/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x4EBEC];
    unsigned int end;
};

extern struct DrawObjManager *D_L05_1ECF84;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L05_1ECF84->end;
}
