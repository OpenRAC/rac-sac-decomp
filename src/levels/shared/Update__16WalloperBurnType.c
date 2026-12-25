/* Update__16WalloperBurnType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the lifetime of every burn effect; an effect whose time is over
 * is told to end on its moby and moves from the active to the free list.
 */

struct Moby;

struct WalloperBurnVTable {
    char pad_0[0x20];
    short killOffset;                 /* 0x20 */
    short killIndex;                  /* 0x22 */
    int (*kill)(void *self, struct Moby *moby); /* 0x24 */
};

struct WalloperBurn {
    char pad_0[0x8];
    struct WalloperBurnVTable *vtable; /* 0x08 */
    char pad_C[0xC];
    int life;                         /* 0x18 */
    struct Moby *moby;                /* 0x1C */
    struct WalloperBurn *next;        /* 0x20 */
};

struct WalloperBurnList {
    struct WalloperBurn *active;      /* 0x0 */
    struct WalloperBurn *free;        /* 0x4 */
};

struct WalloperBurnBlock {
    struct WalloperBurnBlock *next;   /* 0x00 */
    char pad_4[0x8];
    struct WalloperBurnList *list;    /* 0x0C */
    int count;                        /* 0x10 */
};

extern struct WalloperBurnBlock *D_L03_003DF3F8;

void Update__16WalloperBurnType(void *self)
{
    struct WalloperBurnBlock *block;

    for (block = D_L03_003DF3F8; block != 0; block = block->next) {
        struct WalloperBurnList *list = block->list;
        struct WalloperBurn *previous = 0;
        struct WalloperBurn *burn = list->active;
        int count = block->count;

        while (burn != 0) {
            struct WalloperBurn *next = burn->next;

            if (burn->life != 0 && --burn->life == 0) {
                burn->vtable->kill((char *)burn + burn->vtable->killOffset, burn->moby);
                if (previous != 0)
                    previous->next = next;
                else
                    list->active = next;
                count--;
                burn->next = list->free;
                list->free = burn;
            } else {
                previous = burn;
            }
            burn = next;
        }
        block->count = count;
    }
}
