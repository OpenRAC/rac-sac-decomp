/* EndRenderTarget__14AglPrimCmndBuf -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flushes the data cache over the current buffer when it was written, clears
 * the write pointer and closes the command list.
 */

struct CmndBlock {
    char *data;                 /* 0x0 */
    unsigned int flags;         /* 0x4 */
};

struct AglPrimCmndBuf {
    char pad_00[0x14];
    struct CmndBlock blocks[1]; /* 0x14 */
    char pad_1C[2];
    unsigned char current;      /* 0x1E */
    char pad_1F[9];
    char *next;                 /* 0x28 */
};

extern void SyncDCache(void *start, void *end);
extern void EndList__14AglPrimCmndBuf(struct AglPrimCmndBuf *self);

static __inline__ void Unlock(struct CmndBlock *block)
{
    unsigned int flags = block->flags;

    if ((flags >> 28) & 2)
        SyncDCache(block->data, block->data + (flags & 0x0FFFFFFF));
}

void EndRenderTarget__14AglPrimCmndBuf(struct AglPrimCmndBuf *self)
{
    Unlock(&self->blocks[self->current]);
    self->next = 0;
    EndList__14AglPrimCmndBuf(self);
}
