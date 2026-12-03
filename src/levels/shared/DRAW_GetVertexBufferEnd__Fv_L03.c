/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x3B1FC];
    unsigned int end;
};

extern struct DrawObjManager *D_L03_27E784;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L03_27E784->end;
}
