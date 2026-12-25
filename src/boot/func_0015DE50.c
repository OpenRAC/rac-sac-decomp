/* func_0015DE50 -- 844 bytes.
 *
 * A function of the boot executable at 0x0015DE50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds a memory range to a heap and makes it the last free block. The record of
 * the previous range goes into a small used block near the end of that range,
 * followed by end marks. What is left of the old last block goes back into a
 * list or a tree.
 * The distance to the next multiple of 8 is masked with 7 again after the test
 * for 0, as in the retail code.
 * Follows add_segment of Doug Lea's malloc (dlmalloc) 2.8, which its author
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

#define SIZE_MASK (~3U)
#define AT(p, n) ((Block *)((char *)(p) + (n)))
#define LIST(heap, i) ((Block *)&(heap)->lists[(i) * 2])
#define TREE(heap, i) (&(heap)->trees[i])
#define VALID(heap, p) ((char *)(p) >= (heap)->lowest)

/* Two trees per power of two, from 0x100 bytes up. */
#define TREE_INDEX(size, index)                                 \
{                                                               \
    unsigned int high = (size) >> 8;                            \
    if (high == 0) {                                            \
        index = 0;                                              \
    } else if (high > 0xFFFF) {                                 \
        index = 31;                                             \
    } else {                                                    \
        unsigned int shift = ((high - 0x100) >> 16) & 8;        \
        unsigned int scaled = high << shift;                    \
        unsigned int step = ((scaled - 0x1000) >> 16) & 4;      \
        scaled <<= step;                                        \
        shift += step;                                          \
        step = ((scaled - 0x4000) >> 16) & 2;                   \
        scaled <<= step;                                        \
        shift += step;                                          \
        step = 14 - shift + (scaled >> 15);                     \
        index = (step << 1) + (((size) >> (step + 7)) & 1);     \
    }                                                           \
}

#define TREE_SHIFT(index) ((index) == 31 ? 0 : 25 - ((index) >> 1))

static __inline__ int IsClear(unsigned int map, unsigned int slot)
{
    return ((map >> slot) & 1) == 0;
}

#define INSERT_LIST(heap, block, size)                          \
{                                                               \
    unsigned int slot = (size) >> 3;                            \
    Block *list = LIST(heap, slot);                             \
    Block *first = list;                                        \
    if (IsClear((heap)->listMap, slot)) {                       \
        (heap)->listMap |= 1 << slot;                           \
    } else if (VALID(heap, list->next)) {                       \
        first = list->next;                                     \
    }                                                           \
    list->next = block;                                         \
    first->prev = block;                                        \
    (block)->next = first;                                      \
    (block)->prev = list;                                       \
}

#define INSERT_TREE(heap, node, size)                           \
{                                                               \
    Node **root;                                                \
    unsigned int slot;                                          \
    TREE_INDEX(size, slot);                                     \
    root = TREE(heap, slot);                                    \
    (node)->index = slot;                                       \
    (node)->child[0] = (node)->child[1] = 0;                    \
    if (IsClear((heap)->treeMap, slot)) {                       \
        (heap)->treeMap |= 1 << slot;                           \
        *root = node;                                           \
        (node)->parent = (Node *)root;                          \
        (node)->next = (node)->prev = node;                     \
    } else {                                                    \
        Node *at = *root;                                       \
        unsigned int bits = (size) << TREE_SHIFT(slot);         \
        for (;;) {                                              \
            if ((at->head & SIZE_MASK) != (size)) {             \
                Node **link = &at->child[bits >> 31];           \
                bits <<= 1;                                     \
                if (*link != 0) {                               \
                    at = *link;                                 \
                } else {                                        \
                    if (VALID(heap, link)) {                    \
                        *link = node;                           \
                        (node)->parent = at;                    \
                        (node)->next = (node)->prev = node;     \
                    }                                           \
                    break;                                      \
                }                                               \
            } else {                                            \
                Node *after = at->next;                         \
                if (VALID(heap, at) && VALID(heap, after)) {    \
                    at->next = after->prev = node;              \
                    (node)->next = after;                       \
                    (node)->prev = at;                          \
                    (node)->parent = 0;                         \
                }                                               \
                break;                                          \
            }                                                   \
        }                                                       \
    }                                                           \
}

#define INSERT(heap, block, size)                               \
{                                                               \
    if ((size) >> 3 < 32) {                                     \
        INSERT_LIST(heap, block, size)                          \
    } else {                                                    \
        Node *entry = (Node *)(block);                          \
        INSERT_TREE(heap, entry, size)                          \
    }                                                           \
}

/* Bytes from an address to the next multiple of 8. */
#define ALIGN_OFFSET(address)                                   \
    (((unsigned int)(address) & 7) == 0 ? 0 : (8 - ((unsigned int)(address) & 7)) & 7)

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

static __inline__ void SetTop(Heap *heap, Block *block, unsigned int size)
{
    unsigned int offset = ALIGN_OFFSET((char *)block + 8);

    block = AT(block, offset);
    size -= offset;
    heap->top = block;
    heap->topSize = size;
    block->head = size | 1;
    AT(block, size)->head = 40;
    heap->unk_1C = D_001B7E90->unk_10;
}

void func_0015DE50(Heap *heap, char *base, unsigned int size, unsigned int flags)
{
    char *oldTop = (char *)heap->top;
    Region *oldRegion = FindRegion(heap, oldTop);
    char *oldEnd = oldRegion->base + oldRegion->size;
    unsigned int recordSize = (sizeof(Region) + 11) & ~7;
    char *raw = oldEnd - (recordSize + 23);
    unsigned int offset = ALIGN_OFFSET(raw + 8);
    char *aligned = raw + offset;
    char *place = aligned < oldTop + 16 ? oldTop : aligned;
    Block *record = (Block *)place;
    Region *region = (Region *)(place + 8);
    Block *mark = AT(record, recordSize);

    SetTop(heap, (Block *)base, size - 40);
    record->head = recordSize | 3;
    *region = heap->region;
    heap->region.base = base;
    heap->region.size = size;
    heap->region.flags = flags;
    heap->region.next = region;
    for (;;) {
        Block *next = AT(mark, 4);

        mark->head = 7;
        if ((char *)&next->head < oldEnd) {
            mark = next;
        } else {
            break;
        }
    }
    if (place != oldTop) {
        Block *rest = (Block *)oldTop;
        unsigned int restSize = place - oldTop;
        Block *after = AT(rest, restSize);

        after->head &= ~1;
        rest->head = restSize | 1;
        after->prevSize = restSize;
        INSERT(heap, rest, restSize)
    }
}
