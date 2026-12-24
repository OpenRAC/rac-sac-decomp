/* func_0015EF50 -- 532 bytes.
 *
 * A function of the boot executable at 0x0015EF50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates several blocks in one piece and returns the array of their data
 * addresses. Bit 0 of the options gives every block the first size of the
 * list, bit 1 clears the data. Without an array from the caller, the array
 * is placed behind the blocks. Returns 0 when the allocation fails or
 * func_0015D730 returns a value other than 0.
 * Follows ialloc of Doug Lea's malloc (dlmalloc) 2.8, which its author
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
#define DATA_BLOCK(m) ((Block *)((char *)(m) - 8))
#define BLOCK_SIZE(p) ((p)->head & ~3)
#define ROUND_SIZE(n) ((n) < 11 ? 16 : ((n) + 11) & ~7)

extern int func_0015D730(void);
extern void *func_0015F2A8(Heap *heap, u32 size);
extern void *func_001848AC(void *dst, int value, u32 size);

void **func_0015EF50(Heap *heap, u32 count, u32 *sizes, int options, void **array)
{
    u32 elementSize;
    u32 contentSize;
    u32 arraySize;
    void *data;
    Block *block;
    u32 left;
    void **result;
    u32 size;
    u32 i;

    if (array != 0) {
        if (count == 0)
            return array;
        result = array;
        arraySize = 0;
    } else {
        if (count == 0)
            return (void **)func_0015F2A8(heap, 0);
        result = 0;
        arraySize = ROUND_SIZE(count * sizeof(void *));
    }
    if (options & 1) {
        elementSize = ROUND_SIZE(*sizes);
        contentSize = count * elementSize;
    } else {
        elementSize = 0;
        contentSize = 0;
        for (i = 0; i != count; i++)
            contentSize += ROUND_SIZE(sizes[i]);
    }
    size = contentSize + arraySize;
    data = func_0015F2A8(heap, size - 4);
    if (data == 0)
        return 0;
    if (func_0015D730())
        return 0;
    block = DATA_BLOCK(data);
    left = BLOCK_SIZE(block);
    if (options & 2)
        func_001848AC(data, 0, left - 4 - arraySize);
    if (result == 0) {
        Block *last = BLOCK_AT(block, contentSize);
        u32 lastSize = left - contentSize;
        result = (void **)BLOCK_DATA(last);
        last->head = lastSize | 3;
        left = contentSize;
    }
    for (i = 0;; i++) {
        result[i] = BLOCK_DATA(block);
        if (i != count - 1) {
            if (elementSize != 0)
                size = elementSize;
            else
                size = ROUND_SIZE(sizes[i]);
            left -= size;
            block->head = size | 3;
            block = BLOCK_AT(block, size);
        } else {
            block->head = left | 3;
            break;
        }
    }
    return result;
}
