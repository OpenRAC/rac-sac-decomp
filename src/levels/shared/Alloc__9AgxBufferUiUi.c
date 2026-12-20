/* Alloc__9AgxBufferUiUi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rounds the requested size up to 64 bytes, records it and allocates the
 * buffer from the default pool with the given alignment.
 */

typedef struct AgxBuffer {
    void *data;                 /* 0x00 */
    unsigned int size : 28;     /* 0x04 */
    unsigned int : 4;
} AgxBuffer;

extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(
    unsigned int alignment, unsigned int bytes, int pool, int useReserve);

void Alloc__9AgxBufferUiUi(AgxBuffer *self, unsigned int size, unsigned int alignment)
{
    self->size = ApeAlign__H1ZUi_X01Ui_X01(size, 0x40);
    self->data = apePs2MemMalloc__FUiUi10ApeMemPoolb(alignment, self->size, 0, 0);
}
