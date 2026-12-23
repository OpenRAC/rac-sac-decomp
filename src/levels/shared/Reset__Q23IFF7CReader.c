/* Reset__Q23IFF7CReader -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the reader's open file and gives it a new, empty stack of twenty
 * nested chunks.
 */

typedef struct ChunkEntry {
    int unk_00;
    int unk_04;
    int unk_08;
} ChunkEntry;

typedef struct ChunkStack {
    int capacity;                           /* 0x00 */
    int top;                                /* 0x04 */
    ChunkEntry entries[20];                 /* 0x08 */
} ChunkStack;

typedef struct CReader {
    ChunkStack *stack;                      /* 0x00 */
    void *file;                             /* 0x04 */
} CReader;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

/* The default constructor of an entry sets nothing. */
static __inline__ ChunkEntry *ConstructEntry(ChunkEntry *self)
{
    return self;
}

static __inline__ ChunkStack *ConstructStack(ChunkStack *self)
{
    ChunkEntry *entry = self->entries;
    int left;

    for (left = 19; left != -1; left--) {
        ConstructEntry(entry);
        entry++;
    }
    self->capacity = 20;
    self->top = -1;
    return self;
}

void Reset__Q23IFF7CReader(CReader *self)
{
    self->file = 0;
    self->stack = ConstructStack(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ChunkStack), 0, 16));
}
