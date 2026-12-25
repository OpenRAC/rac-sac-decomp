/* _$_14AglPrimCmndBuf -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the command buffer: ends the list with a last command, destroys its
 * buffers and frees the object itself when asked to.
 */

typedef struct AgxBuffer {
    void *data;                             /* 0x00 */
    unsigned int size;                      /* 0x04 */
} AgxBuffer;

typedef struct AglPrimCmndBuf {
    char pad_00[0x14];
    AgxBuffer buffers[1];                   /* 0x14 */
} AglPrimCmndBuf;

extern void Reset__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern void AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(AglPrimCmndBuf *self, int command, int a, unsigned int b, unsigned int c);
extern void Free__9AgxBuffer(AgxBuffer *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

void _$_14AglPrimCmndBuf(AglPrimCmndBuf *self, int flags)
{
    Reset__14AglPrimCmndBuf(self);
    AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(self, 10, 0, 0, 0);
    if (self->buffers != 0) {
        AgxBuffer *buffer = self->buffers + 1;

        while (self->buffers != buffer) {
            buffer--;
            Free__9AgxBuffer(buffer);
        }
    }
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
