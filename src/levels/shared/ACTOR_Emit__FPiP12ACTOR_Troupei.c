/* ACTOR_Emit__FPiP12ACTOR_Troupei -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the address of the next free elements in the first open chunk of a
 * stream and stores through the first argument how many were granted, at most
 * the requested count. When no chunk is open it takes one from the shared
 * pool, computes its capacity and links it; if the pool is empty it stores 0
 * and returns 0. A chunk whose capacity is used up is unlinked from the open
 * list and the running total of the stream is increased.
 * The used count is held in two variables, because the retail code makes this
 * second copy too.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_09FC18.c.
 */

struct Stream;
struct Chunk;

struct Link {
    struct Link *prev;
    struct Link *next;
};

struct StreamType {
    int header_bytes;
    int element_bytes;
    void (*on_new_chunk)(struct Stream *, struct Chunk *);
    int (*take)(struct Stream *, struct Chunk *, int);
};

struct Chunk {
    struct Chunk *next;
    struct Link open_link;
    int data;
    int used;
    int capacity;
    struct Stream *owner;
};

struct Stream {
    struct Link registered;
    struct Chunk *chunks;
    struct Link open;
    struct StreamType *type;
    int total;
};

struct ChunkPool {
    int unk_00;
    struct Chunk *free;
    char pad_08[0x08];
    int chunk_bytes;
};

extern struct ChunkPool D_L01_0031F560;

void func_L01_049C80(struct Link *node);

static __inline__ int ListEmpty(struct Link *head)
{
    return head->next == head;
}

static __inline__ void ListInsert(struct Link *head, struct Link *link)
{
    struct Link *next = head->next;

    link->prev = head;
    link->next = next;
    next->prev = link;
    head->next = link;
}

static __inline__ void ListUnlink(struct Link *link)
{
    struct Link *prev = link->prev;
    struct Link *next = link->next;

    next->prev = prev;
    prev->next = next;
}

int ACTOR_Emit__FPiP12ACTOR_Troupei(int *out_count, struct Stream *stream, int count)
{
    struct Link *head;
    struct StreamType *type;
    struct ChunkPool *pool;
    struct Chunk *fresh;
    struct Chunk *chunk;
    int start;
    int first;
    int left;
    int data;

    if (stream->registered.prev == 0) {
        func_L01_049C80(&stream->registered);
    }
    head = &stream->open;
    type = stream->type;
    if (ListEmpty(head)) {
        pool = &D_L01_0031F560;
        fresh = pool->free;
        if (fresh == 0) {
            *out_count = 0;
            return 0;
        }
        pool->free = fresh->next;
        fresh->next = stream->chunks;
        stream->chunks = fresh;
        chunk = fresh;
        chunk->owner = stream;
        chunk->used = 0;
        chunk->capacity = (pool->chunk_bytes - type->header_bytes) / type->element_bytes;
        if (type->on_new_chunk) {
            type->on_new_chunk(stream, chunk);
        }
        ListInsert(head, &chunk->open_link);
    } else {
        chunk = (struct Chunk *)((char *)head->next - 4);
    }
    start = chunk->used;
    first = start;
    left = chunk->capacity - chunk->used;
    if (left < count) {
        count = left;
    }
    if (type->take) {
        data = type->take(stream, chunk, count);
        count = chunk->used - start;
    } else {
        chunk->used = first + count;
        data = chunk->data + type->header_bytes + type->element_bytes * first;
    }
    if (chunk->used == chunk->capacity) {
        ListUnlink(&chunk->open_link);
    }
    stream->total += count;
    *out_count = count;
    return data;
}
