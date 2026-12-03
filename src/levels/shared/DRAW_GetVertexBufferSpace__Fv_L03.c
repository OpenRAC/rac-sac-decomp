/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x3B200];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L03_27E784;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L03_27E784->limit - D_L03_27E784->current) - 1;
}
