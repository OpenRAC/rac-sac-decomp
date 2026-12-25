/* func_0015D7B8 -- 452 bytes.
 *
 * A function of the boot executable at 0x0015D7B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills in a 40-byte record of heap totals by walking every block of every
 * memory region, and returns the record by value. Everything stays 0 when the
 * settings cannot be prepared or the heap has no memory yet. The distance to
 * the next multiple of 8 is masked with 7 again after the test for 0, as in
 * the retail code.
 * Follows internal_mallinfo of Doug Lea's malloc (dlmalloc) 2.8, which its
 * author released to the public domain.
 */

typedef struct Block {
    unsigned int prevSize;      /* 0x00 */
    unsigned int head;          /* 0x04: size, bit 0 and bit 1 are flags */
    struct Block *next;         /* 0x08 */
    struct Block *prev;         /* 0x0C */
} Block;

typedef struct Region {
    char *base;                 /* 0x00 */
    unsigned int size;          /* 0x04 */
    struct Region *next;        /* 0x08 */
    unsigned int flags;         /* 0x0C */
} Region;

typedef struct {
    unsigned int listMap;       /* 0x000 */
    unsigned int treeMap;       /* 0x004 */
    unsigned int spareSize;     /* 0x008 */
    unsigned int topSize;       /* 0x00C */
    char *lowest;               /* 0x010 */
    Block *spare;               /* 0x014 */
    Block *top;                 /* 0x018 */
    unsigned int unk_1C;        /* 0x01C */
    unsigned int unk_20;        /* 0x020 */
    Block *lists[66];           /* 0x024 */
    void *trees[32];            /* 0x12C */
    unsigned int total;         /* 0x1AC */
    unsigned int maxTotal;      /* 0x1B0 */
    unsigned int unk_1B4;       /* 0x1B4 */
    Region region;              /* 0x1B8 */
} Heap;

typedef struct {
    int total;                  /* 0x00 */
    int freeBlocks;             /* 0x04 */
    int unk_08;                 /* 0x08 */
    int unk_0C;                 /* 0x0C */
    int outside;                /* 0x10 */
    int maxTotal;               /* 0x14 */
    int unk_18;                 /* 0x18 */
    int usedBytes;              /* 0x1C */
    int freeBytes;              /* 0x20 */
    int topSize;                /* 0x24 */
} HeapInfo;

extern void *func_001848AC(void *destination, int value, unsigned int size);
extern int func_0015D730(void);

#define SIZE_MASK (~3U)
#define AT(p, n) ((Block *)((char *)(p) + (n)))
#define ALIGN_OFFSET(address)                                   \
    (((unsigned int)(address) & 7) == 0 ? 0                     \
        : (8 - ((unsigned int)(address) & 7)) & 7)
#define FIRST_BLOCK(base) AT(base, ALIGN_OFFSET((char *)(base) + 8))
#define HOLDS(region, address)                                  \
    ((char *)(address) >= (region)->base &&                     \
     (char *)(address) < (region)->base + (region)->size)

HeapInfo func_0015D7B8(Heap *heap)
{
    HeapInfo info;

    func_001848AC(&info, 0, sizeof(info));
    if (func_0015D730() == 0) {
        if (heap->top != 0) {
            unsigned int freeBlocks = 1;
            unsigned int freeBytes = heap->topSize + 40;
            unsigned int sum = freeBytes;
            Region *region = &heap->region;

            while (region != 0) {
                Block *block = FIRST_BLOCK(region->base);

                while (HOLDS(region, block) && block != heap->top && block->head != 7) {
                    unsigned int size = block->head & SIZE_MASK;

                    sum += size;
                    if (!(block->head & 2)) {
                        freeBytes += size;
                        freeBlocks++;
                    }
                    block = AT(block, size);
                }
                region = region->next;
            }
            info.total = sum;
            info.freeBlocks = freeBlocks;
            info.outside = heap->total - sum;
            info.maxTotal = heap->maxTotal;
            info.usedBytes = heap->total - freeBytes;
            info.freeBytes = freeBytes;
            info.topSize = heap->topSize;
        }
    }
    return info;
}
