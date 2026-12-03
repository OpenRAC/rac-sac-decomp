/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x487F0];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L24_20B304;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L24_20B304->limit - D_L24_20B304->current) - 1;
}
