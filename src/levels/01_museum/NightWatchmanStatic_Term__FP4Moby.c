/* NightWatchmanStatic_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates the night watchman: runs the shared terminate, then empties the list
 * of nodes in its state, each one detached and released through its virtual methods.
 */

struct Moby;

extern void NightWatchmanShared_Term__FP4Moby(struct Moby *moby);

struct NWInfo {
    char pad_00[0x10];
    short adj10;                                /* 0x10 */
    char pad_12[0x14 - 0x12];
    void (*fn14)(void *obj, struct Moby *moby); /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adj20;                                /* 0x20 */
    char pad_22[0x24 - 0x22];
    int (*fn24)(void *obj, struct Moby *moby);  /* 0x24 */
};

struct NWNode {
    char pad_00[0x08];
    struct NWInfo *info;                        /* 0x08 */
};

struct NWState {
    char pad_00[0xF8];
    struct NWNode *pending;                     /* 0xF8 */
};

struct Moby {
    char pad_00[0x58];
    struct NWState *state;                      /* 0x58 */
};

static __inline__ void ReleaseAll(struct NWNode **list, struct Moby *moby)
{
    while (*list != 0) {
        struct NWNode *node = *list;

        node->info->fn24((char *)node + node->info->adj20, moby);
        node->info->fn14((char *)node + node->info->adj10, moby);
    }
}

void NightWatchmanStatic_Term__FP4Moby(struct Moby *moby)
{
    struct NWState *state = moby->state;

    NightWatchmanShared_Term__FP4Moby(moby);
    ReleaseAll(&state->pending, moby);
}

