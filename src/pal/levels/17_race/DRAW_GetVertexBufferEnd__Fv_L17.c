/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x32AFC];
    unsigned int end;
};

extern struct DrawObjManager *D_L17_1E3F04;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L17_1E3F04->end;
}
