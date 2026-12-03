/* Read the current vertex-buffer state. */

struct DrawObjManager {
    unsigned char prefix[0x2C37C];
    unsigned int end;
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_FE_0F4F7C;

int DRAW_GetVertexBufferSpace__Fv(void)
{
    return (int)(D_FE_0F4F7C->limit - D_FE_0F4F7C->current) - 1;
}
