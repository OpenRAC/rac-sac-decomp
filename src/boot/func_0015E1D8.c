/* func_0015E1D8 -- 140 bytes.
 *
 * A function of the boot executable at 0x0015E1D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks whether the last free block of a heap is larger than the requested
 * reserve; if so, looks up the memory region that holds it. Nothing is given
 * back: the field at 0x1C is set to its maximum and the result is always 0.
 * The number of whole units above the reserve is computed and not used, the
 * region found is not used either, and the count of released bytes stays 0
 * until it is compared at the end; all three are visible in the retail code.
 * Follows sys_trim of Doug Lea's malloc (dlmalloc) 2.8, which its author
 * released to the public domain.
 */

typedef struct Block {
    unsigned int prevSize;      /* 0x00 */
    unsigned int head;          /* 0x04: size, bit 0 and bit 1 are flags */
    struct Block *next;         /* 0x08 */
    struct Block *prev;         /* 0x0C */
} Block;

typedef struct Node {
    unsigned int prevSize;      /* 0x00 */
    unsigned int head;          /* 0x04 */
    struct Node *next;          /* 0x08 */
    struct Node *prev;          /* 0x0C */
    struct Node *child[2];      /* 0x10 */
    struct Node *parent;        /* 0x18 */
    unsigned int index;         /* 0x1C */
} Node;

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
    Node *trees[32];            /* 0x12C */
    unsigned int total;         /* 0x1AC */
    unsigned int maxTotal;      /* 0x1B0 */
    unsigned int unk_1B4;       /* 0x1B4 */
    Region region;              /* 0x1B8 */
} Heap;

typedef struct {
    unsigned int unk_00;        /* 0x00 */
    unsigned int unk_04;        /* 0x04 */
    unsigned int unit;          /* 0x08 */
    unsigned int unk_0C;        /* 0x0C */
    unsigned int unk_10;        /* 0x10 */
} Settings;

extern Settings *D_001B7E90;

static __inline__ Region *FindRegion(Heap *heap, char *address)
{
    Region *region = &heap->region;

    for (;;) {
        if (address >= region->base && address < region->base + region->size) {
            return region;
        }
        if ((region = region->next) == 0) {
            return 0;
        }
    }
}

int func_0015E1D8(Heap *heap, unsigned int reserve)
{
    unsigned int released = 0;

    if (reserve < 0xFFFFFFC0 && heap->top != 0) {
        reserve += 40;
        if (heap->topSize > reserve) {
            unsigned int unit = D_001B7E90->unit;
            unsigned int extra = (heap->topSize - reserve + (unit - 1)) / unit;
            Region *region = FindRegion(heap, (char *)heap->top);
        }
        heap->unk_1C = 0xFFFFFFFF;
    }
    return released != 0;
}
