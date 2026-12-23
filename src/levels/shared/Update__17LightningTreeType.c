/* Update__17LightningTreeType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down every live lightning tree and gives back those whose time is up.
 */

struct Moby;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self, struct Moby *moby); /* 0x04 */
} VirtualEntry;

typedef struct LightningTree {
    char pad_00[8];
    const VirtualEntry *vtable;     /* 0x08 */
    char pad_0C[0x84];
    unsigned int timer;             /* 0x90 */
    struct Moby *moby;              /* 0x94 */
    struct LightningTree *next;     /* 0x98 */
} LightningTree;

typedef struct TreeList {
    LightningTree *used;            /* 0x00 */
    LightningTree *free;            /* 0x04 */
} TreeList;

typedef struct TreeBlock {
    struct TreeBlock *next;         /* 0x00 */
    char pad_04[8];
    TreeList *list;                 /* 0x0C */
    int count;                      /* 0x10 */
} TreeBlock;

extern TreeBlock *D_L01_003B2D68;

#define CALL_VIRTUAL(object, entry, moby)                                        \
    ((object)->vtable[entry].call((char *)(object) + (object)->vtable[entry].delta, moby))

void Update__17LightningTreeType(void)
{
    TreeBlock *block;

    for (block = D_L01_003B2D68; block != 0; block = block->next) {
        TreeList *list = block->list;
        LightningTree *previous = 0;
        LightningTree *tree = list->used;
        int count = block->count;

        while (tree != 0) {
            LightningTree *next = tree->next;

            if (tree->timer != 0 && --tree->timer == 0) {
                CALL_VIRTUAL(tree, 4, tree->moby);
                if (previous != 0)
                    previous->next = next;
                else
                    list->used = next;
                tree->next = list->free;
                list->free = tree;
                count--;
            } else {
                previous = tree;
            }
            tree = next;
        }
        block->count = count;
    }
}
