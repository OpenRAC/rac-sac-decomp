/* func_0015ED10 -- 576 bytes.
 *
 * A function of the boot executable at 0x0015ED10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates a block whose data start at a multiple of the given alignment,
 * which is raised to a power of two of at least 16; an alignment of 8 or less
 * needs only the plain allocation. The parts in front of and
 * behind the block are released. Returns the address of the data, or 0.
 * Follows internal_memalign of Doug Lea's malloc (dlmalloc) 2.8, which its author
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
extern void func_0015F620(Heap *heap, void *data);

#define SET_USED(p, n)                               \
    {                                                \
        (p)->head = ((p)->head & 1) | (n) | 2;       \
        BLOCK_AT(p, n)->head |= 1;                   \
    }

void *func_0015ED10(Heap *heap, u32 align, u32 bytes)
{
    if (align <= 8)
        return func_0015F2A8(heap, bytes);
    if (align < 16)
        align = 16;
    if (align & (align - 1)) {
        u32 power = 16;
        while (power < align)
            power <<= 1;
        align = power;
    }
    if (bytes < 0xFFFFFFC0 - align) {
        u32 size = ROUND_SIZE(bytes);
        char *data = func_0015F2A8(heap, size + align + 12);
        if (data != 0) {
            void *front = 0;
            void *back = 0;
            Block *block = DATA_BLOCK(data);

            if (func_0015D730())
                return 0;
            if ((u32)data % align != 0) {
                char *first = (char *)DATA_BLOCK((u32)(data + align - 1) & -align);
                char *pos = (u32)(first - (char *)block) >= 16 ? first : first + align;
                Block *aligned = (Block *)pos;
                u32 frontSize = pos - (char *)block;
                u32 newSize = BLOCK_SIZE(block) - frontSize;
                SET_USED(aligned, newSize);
                SET_USED(block, frontSize);
                front = BLOCK_DATA(block);
                block = aligned;
            }
            {
                u32 blockSize = BLOCK_SIZE(block);
                if (blockSize > size + 16) {
                    u32 restSize = blockSize - size;
                    Block *rest = BLOCK_AT(block, size);
                    block->head = (block->head & 1) | size | 2;
                    rest->head = restSize | 3;
                    BLOCK_AT(rest, restSize)->head |= 1;
                    back = BLOCK_DATA(rest);
                }
            }
            if (front != 0)
                func_0015F620(heap, front);
            if (back != 0)
                func_0015F620(heap, back);
            return BLOCK_DATA(block);
        }
    }
    return 0;
}
