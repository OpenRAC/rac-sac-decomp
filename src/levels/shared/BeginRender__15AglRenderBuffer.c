/* BeginRender__15AglRenderBuffer -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a render pass on the shared render buffer: allocates the buffers on
 * first use, then aligns the current read and write pointers.
 */

typedef struct AglRenderBuffer {
    int idx;                /* 0x00 */
    unsigned int base;      /* 0x04 */
    unsigned int slotA[6];  /* 0x08: slotA[idx]; slotA[2..5] at 0x10..0x1C */
    unsigned int slotB[4];  /* 0x20: slotB[idx]; slotB[2..3] at 0x28..0x2C */
} AglRenderBuffer;

extern AglRenderBuffer _15AglRenderBuffer$s_renderBuf;
extern void AllocBuffers__15AglRenderBuffer(AglRenderBuffer *self);
extern char *ApeAlign__H1ZPc_X01Ui_X01(char *p, unsigned int align);

void BeginRender__15AglRenderBuffer(void)
{
    AglRenderBuffer *self;
    unsigned int p;
    unsigned int q;

    self = &_15AglRenderBuffer$s_renderBuf;
    if (self->base == 0) {
        AllocBuffers__15AglRenderBuffer(self);
    }
    p = self->slotA[self->idx];
    self->slotA[4] = p + self->base;
    self->slotA[2] = p;
    self->slotA[2] = (unsigned int)ApeAlign__H1ZPc_X01Ui_X01((char *)p, 0x10);
    self->slotA[3] = self->slotA[2];

    q = self->slotB[self->idx];
    self->slotB[2] = q;
    self->slotB[3] = q + self->slotA[5];
    self->slotB[2] = (unsigned int)ApeAlign__H1ZPc_X01Ui_X01((char *)q, 0x40);
}
