/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x4D670];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L29_267B04;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L29_267B04->limit - D_L29_267B04->current) - 1;
}
