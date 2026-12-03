/* FE.REL 0x0A3248, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0A3252.
 * The branch that handles an empty stack executes its delay slot
 * unconditionally. Recover the original inlined chunk-stack accessor and its
 * control flow.
 */

/* Return the current chunk id, or zero outside a chunk. */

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

unsigned int GetChunkID__CQ23IFF7CReader(const struct CReader *self)
{
    const struct ChunkStack *stack = self->stack;
    int current = stack->current;

    unsigned int id = 0;

    if (current >= 0)
        id = stack->chunks[current].id;
    return id;
}
