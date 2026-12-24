/* func_0015F620 -- 1900 bytes.
 *
 * A function of the boot executable at 0x0015F620; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a block back to a heap. A free block in front of it and a free block
 * behind it are taken out of their lists or trees and joined with it. The
 * result becomes the top block, the preferred block, or an entry of a list
 * (sizes below 256) or of a tree of blocks. When the top block grows beyond a
 * limit, func_0015E1D8 is called. Links that point below the
 * lowest address of the heap are not followed.
 * Follows mspace_free of Doug Lea's malloc (dlmalloc) 2.8, which its author
 * released to the public domain.
 */

typedef struct Chunk {
    unsigned int prevSize;   /* 0x00, size of a free block in front */
    unsigned int head;       /* 0x04, size, bit 0: previous in use, bit 1: in use */
    struct Chunk *next;      /* 0x08 */
    struct Chunk *prev;      /* 0x0C */
    struct Chunk *child[2];  /* 0x10, the rest for sizes from 256 on */
    struct Chunk *parent;    /* 0x18 */
    unsigned int index;      /* 0x1C */
} Chunk;
typedef struct Heap {
    unsigned int listMap;       /* 0x000 */
    unsigned int treeMap;       /* 0x004 */
    unsigned int preferredSize; /* 0x008 */
    unsigned int topSize;       /* 0x00C */
    char *lowest;               /* 0x010 */
    Chunk *preferred;           /* 0x014 */
    Chunk *top;                 /* 0x018 */
    unsigned int trimLimit;     /* 0x01C */
    unsigned int unk_20;        /* 0x020 */
    Chunk *lists[66];           /* 0x024, two links per list */
    Chunk *trees[32];           /* 0x12C */
} Heap;

extern int func_0015D730(void);
extern int func_0015E1D8(Heap *heap, unsigned int pad);

#define CHUNK_AT(chunk, offset) ((Chunk *)((char *)(chunk) + (offset)))
#define SIZE_OF(chunk) ((chunk)->head & ~3U)
#define IS_VALID(heap, address) ((char *)(address) >= (heap)->lowest)
#define LIST_AT(heap, i) ((Chunk *)&(heap)->lists[(i) * 2])

static __inline__ int IsPreviousFree(Chunk *chunk)
{
    return !(chunk->head & 1);
}

static __inline__ int IsUnmarked(unsigned int map, unsigned int i)
{
    return !(map & (1U << i));
}

/* number of the tree for a size: two trees per power of two */
static __inline__ unsigned int TreeIndex(unsigned int size)
{
    unsigned int x = size >> 8;
    unsigned int y, n, k;

    if (x == 0) return 0;
    if (x > 0xFFFF) return 31;
    y = x;
    n = ((y - 0x100) >> 16) & 8;
    k = (((y <<= n) - 0x1000) >> 16) & 4;
    n += k;
    n += k = (((y <<= k) - 0x4000) >> 16) & 2;
    k = 14 - n + ((y <<= k) >> 15);
    return (k << 1) + ((size >> (k + 7)) & 1);
}

/* takes a free block out of its list */
#define UNLINK_SMALL(heap, chunk, size) \
    { \
        Chunk *next = (chunk)->next; \
        Chunk *prev = (chunk)->prev; \
        unsigned int i = (size) >> 3; \
        if (next == prev) { \
            (heap)->listMap &= ~(1U << i); \
        } else if ((next == LIST_AT(heap, i) || IS_VALID(heap, next)) && \
                   (prev == LIST_AT(heap, i) || IS_VALID(heap, prev))) { \
            next->prev = prev; \
            prev->next = next; \
        } \
    }

/* takes a free block out of its tree */
#define UNLINK_LARGE(heap, chunk) \
    { \
        Chunk *parent = (chunk)->parent; \
        Chunk *other; \
        if ((chunk)->prev != (chunk)) { \
            Chunk *next = (chunk)->next; \
            other = (chunk)->prev; \
            if (IS_VALID(heap, next)) { \
                next->prev = other; \
                other->next = next; \
            } \
        } else { \
            Chunk **link; \
            if ((other = *(link = &(chunk)->child[1])) != 0 || \
                (other = *(link = &(chunk)->child[0])) != 0) { \
                Chunk **below; \
                while (*(below = &other->child[1]) != 0 || *(below = &other->child[0]) != 0) { \
                    other = *(link = below); \
                } \
                if (IS_VALID(heap, link)) *link = 0; \
            } \
        } \
        if (parent != 0) { \
            Chunk **tree = &(heap)->trees[(chunk)->index]; \
            if ((chunk) == *tree) { \
                if ((*tree = other) == 0) (heap)->treeMap &= ~(1U << (chunk)->index); \
            } else if (IS_VALID(heap, parent)) { \
                if (parent->child[0] == (chunk)) parent->child[0] = other; \
                else parent->child[1] = other; \
            } \
            if (other != 0 && IS_VALID(heap, other)) { \
                Chunk *child; \
                other->parent = parent; \
                if ((child = (chunk)->child[0]) != 0 && IS_VALID(heap, child)) { \
                    other->child[0] = child; \
                    child->parent = other; \
                } \
                if ((child = (chunk)->child[1]) != 0 && IS_VALID(heap, child)) { \
                    other->child[1] = child; \
                    child->parent = other; \
                } \
            } \
        } \
    }

#define UNLINK(heap, chunk, size) \
    if ((size) >> 3 < 32) UNLINK_SMALL(heap, chunk, size) \
    else UNLINK_LARGE(heap, chunk)

#define INSERT_SMALL(heap, chunk, size) \
    { \
        unsigned int i = (size) >> 3; \
        Chunk *last = LIST_AT(heap, i); \
        Chunk *first = last; \
        if (IsUnmarked((heap)->listMap, i)) (heap)->listMap |= 1U << i; \
        else if (IS_VALID(heap, last->next)) first = last->next; \
        last->next = (chunk); \
        first->prev = (chunk); \
        (chunk)->next = first; \
        (chunk)->prev = last; \
    }

#define INSERT_LARGE(heap, chunk, size) \
    { \
        Chunk **tree; \
        unsigned int i = TreeIndex(size); \
        tree = &(heap)->trees[i]; \
        (chunk)->index = i; \
        (chunk)->child[0] = (chunk)->child[1] = 0; \
        if (IsUnmarked((heap)->treeMap, i)) { \
            (heap)->treeMap |= 1U << i; \
            *tree = (chunk); \
            (chunk)->parent = (Chunk *)tree; \
            (chunk)->next = (chunk)->prev = (chunk); \
        } else { \
            Chunk *at = *tree; \
            unsigned int bits = (size) << (i == 31 ? 0 : 25 - (i >> 1)); \
            for (;;) { \
                if (SIZE_OF(at) != (size)) { \
                    Chunk **link = &at->child[(bits >> 31) & 1]; \
                    bits <<= 1; \
                    if (*link != 0) { \
                        at = *link; \
                    } else if (IS_VALID(heap, link)) { \
                        *link = (chunk); \
                        (chunk)->parent = at; \
                        (chunk)->next = (chunk)->prev = (chunk); \
                        break; \
                    } else { \
                        break; \
                    } \
                } else { \
                    Chunk *next = at->next; \
                    if (IS_VALID(heap, at) && IS_VALID(heap, next)) { \
                        at->next = next->prev = (chunk); \
                        (chunk)->next = next; \
                        (chunk)->prev = at; \
                        (chunk)->parent = 0; \
                    } \
                    break; \
                } \
            } \
        } \
    }

void func_0015F620(Heap *heap, void *block)
{
    if (block != 0) {
        Chunk *chunk = CHUNK_AT(block, -8);

        if (!func_0015D730()) {
            if (IS_VALID(heap, chunk) && (chunk->head & 2)) {
                unsigned int size = SIZE_OF(chunk);
                Chunk *after = CHUNK_AT(chunk, size);

                if (IsPreviousFree(chunk)) {
                    unsigned int prevSize = chunk->prevSize;
                    Chunk *before = CHUNK_AT(chunk, -prevSize);

                    size += prevSize;
                    chunk = before;
                    if (!IS_VALID(heap, before)) return;
                    if (chunk != heap->preferred) {
                        UNLINK(heap, chunk, prevSize)
                    } else if ((after->head & 3) == 3) {
                        heap->preferredSize = size;
                        after->head &= ~1U;
                        chunk->head = size | 1;
                        CHUNK_AT(chunk, size)->prevSize = size;
                        return;
                    }
                }
                if (chunk < after && (after->head & 1)) {
                    if (!(after->head & 2)) {
                        if (after == heap->top) {
                            unsigned int topSize = heap->topSize += size;
                            heap->top = chunk;
                            chunk->head = topSize | 1;
                            if (chunk == heap->preferred) {
                                heap->preferred = 0;
                                heap->preferredSize = 0;
                            }
                            if (topSize > heap->trimLimit) func_0015E1D8(heap, 0);
                            return;
                        } else if (after == heap->preferred) {
                            unsigned int preferredSize = heap->preferredSize += size;
                            heap->preferred = chunk;
                            chunk->head = preferredSize | 1;
                            CHUNK_AT(chunk, preferredSize)->prevSize = preferredSize;
                            return;
                        } else {
                            unsigned int afterSize = SIZE_OF(after);
                            size += afterSize;
                            UNLINK(heap, after, afterSize)
                            chunk->head = size | 1;
                            CHUNK_AT(chunk, size)->prevSize = size;
                            if (chunk == heap->preferred) {
                                heap->preferredSize = size;
                                return;
                            }
                        }
                    } else {
                        after->head &= ~1U;
                        chunk->head = size | 1;
                        CHUNK_AT(chunk, size)->prevSize = size;
                    }
                    if (size >> 3 < 32) INSERT_SMALL(heap, chunk, size)
                    else INSERT_LARGE(heap, chunk, size)
                }
            }
        }
    }
}
