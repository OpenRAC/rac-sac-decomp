/* AllocBuffers__15AglRenderBuffer -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates two buffers of each of the two kinds, with the sizes
 * set in the globals or the default ones.
 */

typedef struct AglRenderBuffer {
    int idx;                /* 0x00 */
    int base;               /* 0x04 */
    void *slotA[5];         /* 0x08 */
    int sizeB;              /* 0x1C */
    void *slotB[4];         /* 0x20 */
} AglRenderBuffer;

typedef struct AglGlobals {
    char pad_00[0x50];
    int bufferSizeA;        /* 0x50 */
    int bufferSizeB;           /* 0x54 */
} AglGlobals;

extern AglGlobals gaglGlobals;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void AllocBuffers__15AglRenderBuffer(AglRenderBuffer *self)
{
    self->base = gaglGlobals.bufferSizeA ? (gaglGlobals.bufferSizeA >= 0 ? gaglGlobals.bufferSizeA : 0) : 0x40000;
    self->slotA[0] = _Alloc__6ApeMemUi10ApeMemPooli(self->base, 0, 0x10);
    self->slotA[1] = _Alloc__6ApeMemUi10ApeMemPooli(self->base, 0, 0x10);
    self->sizeB = gaglGlobals.bufferSizeB ? (gaglGlobals.bufferSizeB >= 0 ? gaglGlobals.bufferSizeB : 0) : 0x80000;
    self->slotB[0] = _Alloc__6ApeMemUi10ApeMemPooli(self->sizeB, 1, 0x10);
    self->slotB[1] = _Alloc__6ApeMemUi10ApeMemPooli(self->sizeB, 1, 0x10);
    self->idx = 0;
}
