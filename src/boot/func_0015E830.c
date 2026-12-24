/* func_0015E830 -- 784 bytes.
 *
 * A function of the boot executable at 0x0015E830; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes a block of at least the given size from the trees of a heap: the
 * lowest tree in use is searched for the closest fit, the block is unlinked,
 * and a remainder of 16 bytes or more becomes the spare block. Returns the
 * address of the data, or 0 when the block found is out of range.
 * Follows tmalloc_small of Doug Lea's malloc (dlmalloc) 2.8, which its author
 * released to the public domain.
 */
typedef unsigned int u32;

/* One block of the heap; its data start at 0x08. */
typedef struct Block {
    u32 prevSize;            /* 0x00 */
    u32 head;                /* 0x04: size, bit 0 previous block used, bit 1 used */
    struct Block *next;      /* 0x08 */
    struct Block *prev;      /* 0x0C */
    struct Block *child[2];  /* 0x10 */
    struct Block *parent;    /* 0x18 */
    u32 index;               /* 0x1C */
} Block;

typedef struct Heap {
    u32 smallMap;       /* 0x000 */
    u32 treeMap;        /* 0x004 */
    u32 spareSize;      /* 0x008 */
    u32 topSize;        /* 0x00C */
    char *lowest;       /* 0x010 */
    Block *spare;       /* 0x014 */
    Block *top;         /* 0x018 */
    u32 field_1C;       /* 0x01C */
    u32 field_20;       /* 0x020 */
    Block *small[66];   /* 0x024 */
    Block *tree[32];    /* 0x12C */
    u32 field_1AC;      /* 0x1AC */
    u32 field_1B0;      /* 0x1B0 */
    u32 field_1B4;      /* 0x1B4 */
    char *base;         /* 0x1B8 */
    u32 size;           /* 0x1BC */
    char pad_1C0[0x10]; /* 0x1C0 */
} Heap;

#define BLOCK_AT(p, n) ((Block *)((char *)(p) + (n)))
#define BLOCK_DATA(p) ((void *)((char *)(p) + 8))
#define BLOCK_SIZE(p) ((p)->head & ~3)
#define SMALL_LIST(h, i) ((Block *)&(h)->small[(i) * 2])
#define TREE(h, i) (&(h)->tree[i])
#define IN_HEAP(h, p) ((char *)(p) >= (h)->lowest)

#define LOWEST_BIT_INDEX(bits, i)      \
    {                                  \
        u32 y = ((bits) & -(bits)) - 1; \
        u32 k = y >> 12 & 16;          \
        u32 n = k;                     \
        y >>= k;                       \
        k = y >> 5 & 8;                \
        n += k;                        \
        y >>= k;                       \
        k = y >> 2 & 4;                \
        n += k;                        \
        y >>= k;                       \
        k = y >> 1 & 2;                \
        n += k;                        \
        y >>= k;                       \
        k = y >> 1 & 1;                \
        n += k;                        \
        y >>= k;                       \
        i = n + y;                     \
    }

static __inline__ int IsListEmpty(u32 map, u32 i)
{
    return !(map >> i & 1);
}

/* Puts the old spare block into its small list and records the new one. */
#define REPLACE_SPARE(h, block, blockSize)                 \
    {                                                      \
        u32 oldSize = (h)->spareSize;                      \
        if (oldSize != 0) {                                \
            Block *old = (h)->spare;                       \
            u32 slot = oldSize >> 3;                       \
            Block *list = SMALL_LIST(h, slot);             \
            Block *first = list;                           \
            if (IsListEmpty((h)->smallMap, slot))          \
                (h)->smallMap |= (u32)1 << slot;           \
            else if (IN_HEAP(h, list->next))               \
                first = list->next;                        \
            list->next = old;                              \
            first->prev = old;                             \
            old->next = first;                             \
            old->prev = list;                              \
        }                                                  \
        (h)->spareSize = blockSize;                        \
        (h)->spare = block;                                \
    }

void *func_0015E830(Heap *heap, u32 size)
{
    Block *node;
    Block *best;
    Block *rest;
    u32 restSize;
    u32 i;

    LOWEST_BIT_INDEX(heap->treeMap, i);
    best = node = *TREE(heap, i);
    restSize = BLOCK_SIZE(node) - size;
    while ((node = node->child[0] != 0 ? node->child[0] : node->child[1]) != 0) {
        u32 left = BLOCK_SIZE(node) - size;
        if (left < restSize) {
            restSize = left;
            best = node;
        }
    }
    if (IN_HEAP(heap, best)) {
        rest = BLOCK_AT(best, size);
        if (best < rest) {
            Block *parent = best->parent;
            Block *repl;

            if (best->prev != best) {
                Block *next = best->next;
                repl = best->prev;
                if (IN_HEAP(heap, next)) {
                    next->prev = repl;
                    repl->next = next;
                }
            } else {
                Block **link;
                if ((repl = *(link = &best->child[1])) != 0 || (repl = *(link = &best->child[0])) != 0) {
                    Block **down;
                    while (*(down = &repl->child[1]) != 0 || *(down = &repl->child[0]) != 0)
                        repl = *(link = down);
                    if (IN_HEAP(heap, link))
                        *link = 0;
                }
            }
            if (parent != 0) {
                Block **root = TREE(heap, best->index);
                if (best == *root) {
                    if ((*root = repl) == 0)
                        heap->treeMap &= ~(1 << best->index);
                } else if (IN_HEAP(heap, parent)) {
                    if (parent->child[0] == best)
                        parent->child[0] = repl;
                    else
                        parent->child[1] = repl;
                }
                if (repl != 0 && IN_HEAP(heap, repl)) {
                    Block *child;
                    repl->parent = parent;
                    if ((child = best->child[0]) != 0 && IN_HEAP(heap, child)) {
                        repl->child[0] = child;
                        child->parent = repl;
                    }
                    if ((child = best->child[1]) != 0 && IN_HEAP(heap, child)) {
                        repl->child[1] = child;
                        child->parent = repl;
                    }
                }
            }
            if (restSize < 16) {
                best->head = (restSize + size) | 3;
                BLOCK_AT(best, restSize + size)->head |= 1;
            } else {
                best->head = size | 3;
                rest->head = restSize | 1;
                BLOCK_AT(rest, restSize)->prevSize = restSize;
                REPLACE_SPARE(heap, rest, restSize);
            }
            return BLOCK_DATA(best);
        }
    }
    return 0;
}
