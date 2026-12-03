/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x374B0];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L02_1FBA84;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L02_1FBA84->limit - D_L02_1FBA84->current) - 1;
}
