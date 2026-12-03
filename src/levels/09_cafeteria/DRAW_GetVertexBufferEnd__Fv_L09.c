/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x431FC];
    unsigned int end;
};

extern struct DrawObjManager *D_L09_27CA84;

unsigned int DRAW_GetVertexBufferEnd__Fv(void)
{
    return D_L09_27CA84->end;
}
