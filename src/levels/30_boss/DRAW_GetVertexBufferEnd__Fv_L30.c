/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x54FEC];
    unsigned int end;
};

extern struct DrawObjManager *D_L30_246C04;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L30_246C04->end;
}
