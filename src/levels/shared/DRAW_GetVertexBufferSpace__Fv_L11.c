/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x223F0];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L11_26DD04;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L11_26DD04->limit - D_L11_26DD04->current) - 1;
}
