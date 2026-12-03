/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x43200];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L09_27CA84;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L09_27CA84->limit - D_L09_27CA84->current) - 1;
}
