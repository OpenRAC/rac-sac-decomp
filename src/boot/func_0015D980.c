/* func_0015D980 -- 1228 bytes.
 *
 * A function of the boot executable at 0x0015D980; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts a new range of memory in front of an old one: makes a used block of the
 * requested size at its start and joins the rest with the first block of the
 * old range, which is the last free block, the spare block, another free block
 * or a used one. Returns the address after the header of the new block.
 * The distance to the next multiple of 8 is masked with 7 again after the test
 * for 0, as in the retail code.
 * Follows prepend_alloc of Doug Lea's malloc (dlmalloc) 2.8, which its author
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

#define REMOVE_TREE(heap, node)                                 \
{                                                               \
    Node *up = (node)->parent;                                  \
    Node *heir;                                                 \
    if ((node)->prev != (node)) {                               \
        Node *after = (node)->next;                             \
        heir = (node)->prev;                                    \
        if (VALID(heap, after)) {                               \
            after->prev = heir;                                 \
            heir->next = after;                                 \
        }                                                       \
    } else {                                                    \
        Node **link;                                            \
        if ((heir = *(link = &(node)->child[1])) != 0 ||        \
            (heir = *(link = &(node)->child[0])) != 0) {        \
            Node **below;                                       \
            while (*(below = &heir->child[1]) != 0 ||           \
                   *(below = &heir->child[0]) != 0) {           \
                heir = *(link = below);                         \
            }                                                   \
            if (VALID(heap, link)) {                            \
                *link = 0;                                      \
            }                                                   \
        }                                                       \
    }                                                           \
    if (up != 0) {                                              \
        Node **root = TREE(heap, (node)->index);                \
        if ((node) == *root) {                                  \
            if ((*root = heir) == 0) {                          \
                (heap)->treeMap &= ~(1 << (node)->index);       \
            }                                                   \
        } else if (VALID(heap, up)) {                           \
            if (up->child[0] == (node)) {                       \
                up->child[0] = heir;                            \
            } else {                                            \
                up->child[1] = heir;                            \
            }                                                   \
        }                                                       \
        if (heir != 0 && VALID(heap, heir)) {                   \
            Node *left;                                         \
            Node *right;                                        \
            heir->parent = up;                                  \
            if ((left = (node)->child[0]) != 0 && VALID(heap, left)) {\
                heir->child[0] = left;                          \
                left->parent = heir;                            \
            }                                                   \
            if ((right = (node)->child[1]) != 0 && VALID(heap, right)) {\
                heir->child[1] = right;                         \
                right->parent = heir;                           \
            }                                                   \
        }                                                       \
    }                                                           \
}

#define REMOVE_LIST(heap, block, size)                          \
{                                                               \
    Block *after = (block)->next;                               \
    Block *before = (block)->prev;                              \
    unsigned int slot = (size) >> 3;                            \
    if (after == before) {                                      \
        (heap)->listMap &= ~(1 << slot);                        \
    } else if ((after == LIST(heap, slot) || VALID(heap, after)) && \
               (before == LIST(heap, slot) || VALID(heap, before))) { \
        after->prev = before;                                   \
        before->next = after;                                   \
    }                                                           \
}

/* Bytes from an address to the next multiple of 8. */
#define ALIGN_OFFSET(address)                                   \
    (((unsigned int)(address) & 7) == 0 ? 0 : (8 - ((unsigned int)(address) & 7)) & 7)

void *func_0015D980(Heap *heap, char *newBase, char *oldBase, unsigned int size)
{
    Block *block = (Block *)(newBase + ALIGN_OFFSET(newBase + 8));
    Block *old = (Block *)(oldBase + ALIGN_OFFSET(oldBase + 8));
    unsigned int whole = (char *)old - (char *)block;
    Block *rest = AT(block, size);
    unsigned int restSize = whole - size;

    block->head = size | 3;
    if (old == heap->top) {
        unsigned int topSize = heap->topSize += restSize;

        heap->top = rest;
        rest->head = topSize | 1;
    } else if (old == heap->spare) {
        unsigned int spareSize = heap->spareSize += restSize;

        heap->spare = rest;
        rest->head = spareSize | 1;
        AT(rest, spareSize)->prevSize = spareSize;
    } else {
        if ((old->head & 2) == 0) {
            unsigned int oldSize = old->head & SIZE_MASK;

            if (oldSize >> 3 < 32) {
                REMOVE_LIST(heap, old, oldSize)
            } else {
                Node *node = (Node *)old;
                REMOVE_TREE(heap, node)
            }
            old = AT(old, oldSize);
            restSize += oldSize;
        }
        old->head &= ~1;
        rest->head = restSize | 1;
        AT(rest, restSize)->prevSize = restSize;
        INSERT(heap, rest, restSize)
    }
    return (char *)block + 8;
}
