/* func_0015F168 -- 316 bytes.
 *
 * A function of the boot executable at 0x0015F168; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets up a heap inside the given memory: the heap structure is placed in
 * the first block, its 32 small lists are made empty, and the memory behind
 * it becomes the top block. Returns the heap.
 * The distance to the next multiple of 8 is masked with 7 again after the test
 * for 0; the original code does the same.
 * Follows init_user_mstate of Doug Lea's malloc (dlmalloc) 2.8, which its author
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
#define SMALL_LIST(h, i) ((Block *)&(h)->small[(i) * 2])
extern void *func_001848AC(void *dst, int value, u32 size);

typedef struct {
    u32 field_00;      /* 0x00 */
    char pad_04[0xC];  /* 0x04 */
    u32 field_10;      /* 0x10 */
    u32 field_14;      /* 0x14 */
} HeapSettings;

extern HeapSettings *D_001B7E90;

#define ALIGN_GAP(a) (((u32)(a) & 7) == 0 ? 0 : (8 - ((u32)(a) & 7)) & 7)

static __inline__ void InitLists(Heap *heap)
{
    u32 i;
    for (i = 0; i < 32; i++) {
        Block *list = SMALL_LIST(heap, i);
        list->next = list->prev = list;
    }
}

static __inline__ void InitTop(Heap *heap, Block *block, u32 size)
{
    u32 gap = ALIGN_GAP(BLOCK_DATA(block));
    block = BLOCK_AT(block, gap);
    size -= gap;
    heap->top = block;
    heap->topSize = size;
    block->head = size | 1;
    BLOCK_AT(block, size)->head = 40;
    heap->field_1C = D_001B7E90->field_10;
}

Heap *func_0015F168(char *base, u32 size)
{
    Block *block = BLOCK_AT(base, ALIGN_GAP(BLOCK_DATA(base)));
    Heap *heap = (Heap *)BLOCK_DATA(block);
    Block *next;

    func_001848AC(heap, 0, sizeof(Heap));
    block->head = sizeof(Heap) | 3;
    heap->base = heap->lowest = base;
    heap->size = heap->field_1AC = heap->field_1B0 = size;
    heap->field_20 = D_001B7E90->field_00;
    heap->field_1B4 = D_001B7E90->field_14 | 4;
    InitLists(heap);
    next = BLOCK_AT(DATA_BLOCK(heap), BLOCK_SIZE(DATA_BLOCK(heap)));
    InitTop(heap, next, (u32)(base + size - (char *)next) - 40);
    return heap;
}
