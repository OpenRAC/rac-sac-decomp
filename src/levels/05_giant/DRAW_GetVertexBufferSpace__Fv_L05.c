/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x4EBF0];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L05_1ECF84;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L05_1ECF84->limit - D_L05_1ECF84->current) - 1;
}
