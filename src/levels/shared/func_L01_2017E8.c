/* func_L01_2017E8 -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the usage of a memory heap on the error stream: the most memory it ever
 * held, what it holds now and what is in use. The bytes in use are found by walking
 * the chunks of every segment and taking the free ones off the total. The retail
 * code also tests the address of the first segment, a member of the heap, against
 * zero, as the library does. This is the report of the public domain malloc 2.8 of
 * Doug Lea. The unit also holds two of its helpers for large blocks taken straight
 * from the system, which the console cannot do: the allocation always fails and the
 * resize only keeps a block whose size already fits.
 */

typedef unsigned int u32;

typedef struct HeapChunk {
    u32 previousSize;               /* 0x00 */
    u32 head;                       /* 0x04: size; low bits: 1 previous chunk in use, 2 chunk in use */
} HeapChunk;

typedef struct HeapSegment {
    char *base;                     /* 0x00 */
    u32 size;                       /* 0x04 */
    struct HeapSegment *next;       /* 0x08 */
    u32 flags;                      /* 0x0C */
} HeapSegment;

typedef struct Heap {
    char pad_000[0xC];
    u32 topSize;                    /* 0x00C */
    char *leastAddress;             /* 0x010 */
    char pad_014[4];
    HeapChunk *top;                 /* 0x018 */
    char pad_01C[0x190];
    u32 footprint;                  /* 0x1AC */
    u32 maxFootprint;               /* 0x1B0 */
    u32 flags;                      /* 0x1B4 */
    HeapSegment segment;            /* 0x1B8: first of the list */
} Heap;

/* The start of the library's reentrancy state: its three standard streams. */
typedef struct Reent {
    int errnoValue;                 /* 0x00 */
    void *in;                       /* 0x04 */
    void *out;                      /* 0x08 */
    void *err;                      /* 0x0C */
} Reent;

#define CHUNK_SIZE(chunk) ((chunk)->head & ~3)
#define CHUNK_AT(chunk, offset) ((HeapChunk *)((char *)(chunk) + (offset)))
#define NEXT_CHUNK(chunk) CHUNK_AT(chunk, CHUNK_SIZE(chunk))
#define ROUND_TO_UNIT(size) (((size) + D_L01_00405E40) & ~(D_L01_00405E40 - 1))

extern Reent *_impure_ptr;

/* The unit in which the library asks the system for memory; twice this many spare bytes are
 * tolerated in a block from the system. */
extern u32 D_L01_00405E40;

/* The three lines of the report. */
extern const char D_L01_002C88D8[];
extern const char D_L01_002C88F8[];
extern const char D_L01_002C8918[];

extern int fprintf(void *file, const char *format, ...);

void func_L01_2017E8(Heap *heap)
{
    u32 maxBytes = 0;
    u32 bytes = 0;
    u32 usedBytes = 0;

    if (heap->top != 0) {
        HeapSegment *segment = &heap->segment;

        maxBytes = heap->maxFootprint;
        bytes = heap->footprint;
        /* 0x38 bytes are kept free behind the top chunk. */
        usedBytes = bytes - (heap->topSize + 0x38);
        while (segment != 0) {
            HeapChunk *chunk = (HeapChunk *)segment->base;
            /* What follows the head of a chunk starts on a 16 byte boundary. The second mask below has
             * no effect; the retail code performs it too. */
            u32 misalignment = (u32)(segment->base + 8) & 15;

            if (misalignment != 0)
                chunk = (HeapChunk *)((char *)chunk + ((16 - misalignment) & 15));
            /* The guard at the end of a segment has 7 as its head. */
            while ((char *)chunk >= segment->base && (char *)chunk < segment->base + segment->size &&
                   chunk != heap->top && chunk->head != 7) {
                if (!(chunk->head & 2))
                    usedBytes -= CHUNK_SIZE(chunk);
                chunk = NEXT_CHUNK(chunk);
            }
            segment = segment->next;
        }
    }
    fprintf(_impure_ptr->err, D_L01_002C88D8, (unsigned long)maxBytes);
    fprintf(_impure_ptr->err, D_L01_002C88F8, (unsigned long)bytes);
    fprintf(_impure_ptr->err, D_L01_002C8918, (unsigned long)usedBytes);
}

/* The library is built here without mapped memory of the system: this call always fails. */
#define SYSTEM_FAILED ((char *)~0U)
#define SYSTEM_REMAP(address, oldSize, newSize, mayMove) SYSTEM_FAILED

/* Takes a large block straight from the system (mmap_alloc), which always fails here. */
static HeapChunk *func_L01_201970(Heap *heap, u32 size)
{
    return 0;
}

/* Resizes a block taken straight from the system (mmap_resize). Keeps it when it is large
 * enough without too much spare room. The rest is what the library does on a system that can
 * move the block; the call always fails here, so the compiler leaves only the result 0. */
static HeapChunk *func_L01_201978(Heap *heap, HeapChunk *chunk, u32 size)
{
    u32 oldSize = CHUNK_SIZE(chunk);

    if (size >> 3 < 32)
        return 0;
    if (oldSize >= size + 4 && oldSize - size <= D_L01_00405E40 << 1) {
        return chunk;
    } else {
        u32 offset = chunk->previousSize & ~1;
        u32 oldMapped = oldSize + offset + 16;
        u32 newMapped = ROUND_TO_UNIT(size + 24 + 15);
        char *block = SYSTEM_REMAP((char *)chunk - offset, oldMapped, newMapped, 1);

        if (block != SYSTEM_FAILED) {
            HeapChunk *moved = (HeapChunk *)(block + offset);
            u32 movedSize = newMapped - offset - 16;

            moved->head = movedSize | 2;
            CHUNK_AT(moved, movedSize)->head = 7;
            CHUNK_AT(moved, movedSize + 4)->head = 0;
            if (block < heap->leastAddress)
                heap->leastAddress = block;
            if ((heap->footprint += newMapped - oldMapped) > heap->maxFootprint)
                heap->maxFootprint = heap->footprint;
            return moved;
        }
    }
    return 0;
}
