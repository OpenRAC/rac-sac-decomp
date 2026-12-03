/* Read the selected vertex-buffer position. */

struct DrawObjManager {
    unsigned char reserved0[0x323F0];
    unsigned int current;
};

extern struct DrawObjManager *D_L17_1E3F04;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_L17_1E3F04->current;
}
