/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x4D66C];
    unsigned int end;
};

extern struct DrawObjManager *D_L29_267B04;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L29_267B04->end;
}
