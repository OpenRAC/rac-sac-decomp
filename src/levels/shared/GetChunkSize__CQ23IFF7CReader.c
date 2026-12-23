/* GetChunkSize__CQ23IFF7CReader -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the size of the chunk that is being read.
 */

typedef struct Chunk {
    unsigned int id;            /* 0x0 */
    unsigned int offset;        /* 0x4 */
    unsigned int size;          /* 0x8 */
} Chunk;

typedef struct ChunkStack {
    unsigned int capacity;      /* 0x0 */
    int current;                /* 0x4 */
    Chunk chunks[20];           /* 0x8 */
} ChunkStack;

typedef struct CReader {
    ChunkStack *stack;          /* 0x0 */
} CReader;

static __inline__ const Chunk *Current(const ChunkStack *self)
{
    return self->current < 0 ? 0 : &self->chunks[self->current];
}

unsigned int GetChunkSize__CQ23IFF7CReader(const CReader *self)
{
    return Current(self->stack)->size;
}
