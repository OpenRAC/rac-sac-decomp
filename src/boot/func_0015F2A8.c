/* func_0015F2A8 -- 884 bytes.
 *
 * A function of the boot executable at 0x0015F2A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates memory from a heap. Small requests are served from the small
 * lists, then from the trees; large ones from the trees. After that the spare
 * block and the top block are tried. Returns the address of the data, or 0.
 * Follows mspace_malloc of Doug Lea's malloc (dlmalloc) 2.8, which its author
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
#define ROUND_SIZE(n) ((n) < 11 ? 16 : ((n) + 11) & ~7)
#define SMALL_LIST(h, i) ((Block *)&(h)->small[(i) * 2])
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

extern int func_0015D730(void);
extern void *func_0015E268(Heap *heap, u32 size);
extern void *func_0015E830(Heap *heap, u32 size);

/* Unlinks the first block of a small list. */
#define UNLINK_FIRST(h, list, block, i)          \
    {                                            \
        Block *second = (block)->next;           \
        if ((list) == second)                    \
            (h)->smallMap &= ~(1 << (i));        \
        else if (IN_HEAP(h, second)) {           \
            (list)->next = second;               \
            second->prev = (list);               \
        }                                        \
    }

void *func_0015F2A8(Heap *heap, u32 bytes)
{
    void *data;
    u32 size;

    if (func_0015D730())
        return 0;
    if (bytes <= 244) {
        u32 i;
        u32 bits;

        size = ROUND_SIZE(bytes);
        i = size >> 3;
        bits = heap->smallMap >> i;
        if (bits & 3) {
            Block *list;
            Block *block;
            i += ~bits & 1;
            list = SMALL_LIST(heap, i);
            block = list->next;
            UNLINK_FIRST(heap, list, block, i);
            block->head = (i << 3) | 3;
            BLOCK_AT(block, i << 3)->head |= 1;
            data = BLOCK_DATA(block);
            goto done;
        } else if (size > heap->spareSize) {
            if (bits != 0) {
                Block *list;
                Block *block;
                Block *rest;
                u32 restSize;
                u32 slot;
                u32 above = (bits << i) & ((1 << i) << 1 | -((1 << i) << 1));
                LOWEST_BIT_INDEX(above, slot);
                list = SMALL_LIST(heap, slot);
                block = list->next;
                UNLINK_FIRST(heap, list, block, slot);
                restSize = (slot << 3) - size;
                block->head = size | 3;
                rest = BLOCK_AT(block, size);
                rest->head = restSize | 1;
                BLOCK_AT(rest, restSize)->prevSize = restSize;
                REPLACE_SPARE(heap, rest, restSize);
                data = BLOCK_DATA(block);
                goto done;
            } else if (heap->treeMap != 0 && (data = func_0015E830(heap, size)) != 0) {
                goto done;
            }
        }
    } else if (bytes >= 0xFFFFFFC0) {
        size = 0xFFFFFFFF;
    } else {
        size = (bytes + 11) & ~7;
        if (heap->treeMap != 0 && (data = func_0015E268(heap, size)) != 0)
            goto done;
    }
    if (size <= heap->spareSize) {
        u32 restSize = heap->spareSize - size;
        Block *block = heap->spare;
        if (restSize >= 16) {
            Block *rest = heap->spare = BLOCK_AT(block, size);
            heap->spareSize = restSize;
            rest->head = restSize | 1;
            BLOCK_AT(rest, restSize)->prevSize = restSize;
            block->head = size | 3;
        } else {
            u32 whole = heap->spareSize;
            heap->spareSize = 0;
            heap->spare = 0;
            block->head = whole | 3;
            BLOCK_AT(block, whole)->head |= 1;
        }
        data = BLOCK_DATA(block);
    } else if (size < heap->topSize) {
        u32 restSize = heap->topSize -= size;
        Block *block = heap->top;
        Block *rest = heap->top = BLOCK_AT(block, size);
        rest->head = restSize | 1;
        block->head = size | 3;
        data = BLOCK_DATA(block);
    } else {
        data = 0;
    }
done:
    return data;
}
