/* Return the free space remaining in the vertex buffer. */

struct DrawObjManager {
    unsigned char reserved0[0x54FF0];
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_L30_246C04;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_L30_246C04->limit - D_L30_246C04->current) - 1;
}
