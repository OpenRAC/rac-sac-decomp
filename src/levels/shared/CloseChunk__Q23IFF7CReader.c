/* CloseChunk__Q23IFF7CReader -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pops the current chunk from the reader's stack and seeks the file to the
 * end of that chunk; the load screen is refreshed when the outermost level is
 * reached. Returns the size of the closed chunk.
 */

typedef struct Chunk {
    unsigned int id;                /* 0x0 */
    unsigned int start;             /* 0x4 */
    unsigned int size;              /* 0x8 */
} Chunk;

typedef struct ChunkStack {
    int unk_00;                     /* 0x0 */
    int top;                        /* 0x4 */
    Chunk items[1];                 /* 0x8 */
} ChunkStack;

typedef struct ApeFileVtable {
    char pad_00[0x28];              /* 0x00 */
    short seekAdjustment;           /* 0x28 */
    int (*seek)(void *file, long long offset, int origin); /* 0x2C */
} ApeFileVtable;

typedef struct ApeFile {
    char pad_00[0x110];             /* 0x000 */
    const ApeFileVtable *vtable;    /* 0x110 */
} ApeFile;

typedef struct CReader {
    ChunkStack *stack;              /* 0x0 */
    ApeFile *file;                  /* 0x4 */
    unsigned int bytesRead;         /* 0x8 */
} CReader;

extern void UpdateLoadScreen__3Ape(void);

static __inline__ Chunk Pop(ChunkStack *stack)
{
    if (stack->top >= 0)
        return stack->items[stack->top--];
    return stack->items[0];
}

static __inline__ void Seek(ApeFile *file, long long offset, int origin)
{
    file->vtable->seek((char *)file + file->vtable->seekAdjustment, offset, origin);
}

unsigned int CloseChunk__Q23IFF7CReader(CReader *self)
{
    Chunk chunk = Pop(self->stack);

    if (self->stack->top == 0)
        UpdateLoadScreen__3Ape();
    Seek(self->file, chunk.start + chunk.size, 0);
    self->bytesRead = chunk.start + chunk.size;
    return chunk.size;
}
