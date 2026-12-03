/* Read the current vertex-buffer state. */

struct DrawObjManager {
    unsigned char prefix[0x2C37C];
    unsigned int end;
    unsigned int current;
    unsigned int limit;
};

extern struct DrawObjManager *D_FE_0F4F7C;

unsigned int DRAW_GetVertexBuffer__Fv(void)
{
    return D_FE_0F4F7C->current;
}
