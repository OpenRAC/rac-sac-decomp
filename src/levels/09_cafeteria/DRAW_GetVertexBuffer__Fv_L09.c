/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x43200];
    unsigned int current;
};

extern struct DrawObjManager *D_L09_27CA84;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L09_27CA84->current;
}
