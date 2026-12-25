/* GetBytesLeftInChunk__CQ23IFF7CReader -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many bytes of the chunk being read are still ahead of the file's
 * position, or 0 outside of any chunk.
 * The address of the current chunk is tested for null again after it was formed.
 */

typedef struct ChunkDesc {
    unsigned int id;                /* 0x00 */
    int size;                       /* 0x04 */
    int start;                      /* 0x08 */
} ChunkDesc;

typedef struct ChunkStack {
    char pad_00[4];
    int top;                        /* 0x04 */
    ChunkDesc chunks[20];           /* 0x08 */
} ChunkStack;

typedef struct ApeFile {
    char pad_000[0x100];
    int position;                   /* 0x100 */
} ApeFile;

typedef struct IFF7CReader {
    ChunkStack *stack;              /* 0x00 */
    ApeFile *file;                  /* 0x04 */
} IFF7CReader;

static __inline__ const ChunkDesc *CurrentChunk(const ChunkStack *stack)
{
    if (stack->top >= 0) {
        return &stack->chunks[stack->top];
    }
    return 0;
}

int GetBytesLeftInChunk__CQ23IFF7CReader(const IFF7CReader *self)
{
    const ChunkDesc *chunk = CurrentChunk(self->stack);

    if (chunk != 0) {
        return chunk->size + chunk->start - self->file->position;
    }
    return 0;
}
