/* FE.REL 0x0A3220, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0A322A.
 * The load in the return delay slot also runs when the selected descriptor
 * address is zero. This form retains that access. The linked branch encoding
 * still differs.
 */

/* Return the current chunk size through the selected descriptor. */

struct ChunkState {
    unsigned int id;
    unsigned int unknown;
    unsigned int size;
};

struct ChunkStack {
    unsigned int capacity;
    int current;
    struct ChunkState chunks[20];
};

struct CReader {
    const struct ChunkStack *stack;
};

unsigned int GetChunkSize__CQ23IFF7CReader(const struct CReader *self)
{
    const struct ChunkStack *stack = self->stack;
    int current = stack->current;
    const struct ChunkState *chunk = 0;

    if (current >= 0)
        chunk = &stack->chunks[current];
    return chunk->size;
}
