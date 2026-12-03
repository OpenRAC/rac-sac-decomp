/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x24380];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L04_272D84;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L04_272D84->limit - D_L04_272D84->current) - 1;
}
