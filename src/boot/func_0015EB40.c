/* func_0015EB40 -- 460 bytes.
 *
 * A function of the boot executable at 0x0015EB40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Changes the size of an allocated block. The block is split when it is
 * large enough, or grown into the top block behind it; otherwise a new block
 * is allocated, the data are copied and the old block is released. Returns
 * the address of the data, or 0.
 * Follows internal_realloc of Doug Lea's malloc (dlmalloc) 2.8, which its author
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
#define HEADER_SIZE ((u32)8)
#define BLOCK_DATA(p) ((void *)((char *)(p) + HEADER_SIZE))
#define ROUND_SIZE(n) ((n) < 11 ? 16 : ((n) + 11) & ~7)
#define IN_HEAP(h, p) ((char *)(p) >= (h)->lowest)

extern int func_0015D730(void);
extern void *func_0015F2A8(Heap *heap, u32 size);
extern void func_0015F620(Heap *heap, void *data);
extern void *func_00184704(void *dst, const void *src, u32 size);

void *func_0015EB40(Heap *heap, void *data, u32 bytes)
{
    if (bytes >= 0xFFFFFFC0)
        return 0;
    if (!func_0015D730()) {
        Block *old = BLOCK_AT(data, -HEADER_SIZE);
        u32 head = old->head;
        u32 oldSize = head & ~3;
        Block *next = BLOCK_AT(old, oldSize);
        Block *block = 0;
        void *extra = 0;

        if (IN_HEAP(heap, old) && (head & 2) && old < next && (next->head & 1)) {
            u32 size = ROUND_SIZE(bytes);
            if (oldSize >= size) {
                u32 restSize = oldSize - size;
                block = old;
                if (restSize >= 16) {
                    Block *rest = BLOCK_AT(block, size);
                    block->head = (block->head & 1) | size | 2;
                    rest->head = restSize | 3;
                    BLOCK_AT(rest, restSize)->head |= 1;
                    extra = BLOCK_DATA(rest);
                }
            } else if (next == heap->top && oldSize + heap->topSize > size) {
                u32 topSize = oldSize + heap->topSize - size;
                Block *top = BLOCK_AT(old, size);
                old->head = (old->head & 1) | size | 2;
                top->head = topSize | 1;
                heap->top = top;
                heap->topSize = topSize;
                block = old;
            }
            if (block != 0) {
                if (extra != 0)
                    func_0015F620(heap, extra);
                return BLOCK_DATA(block);
            } else {
                void *copy = func_0015F2A8(heap, bytes);
                if (copy != 0) {
                    u32 count = oldSize - 4;
                    func_00184704(copy, data, count < bytes ? count : bytes);
                    func_0015F620(heap, data);
                }
                return copy;
            }
        }
    }
    return 0;
}
