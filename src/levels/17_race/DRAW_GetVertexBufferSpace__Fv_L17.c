/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x323F0];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L17_1E3F04;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L17_1E3F04->limit - D_L17_1E3F04->current) - 1;
}
