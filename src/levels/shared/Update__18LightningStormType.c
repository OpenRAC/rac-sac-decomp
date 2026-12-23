/* Update__18LightningStormType -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps every live lightning storm: moves and draws the active ones, and gives
 * back those whose time to fade out has passed.
 */

struct Moby;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self, struct Moby *moby); /* 0x04 */
} VirtualEntry;

typedef struct LightningStorm {
    char pad_00[8];
    const VirtualEntry *vtable;     /* 0x08 */
    char pad_0C[0x5C];
    unsigned char active;           /* 0x68 */
    unsigned int timer;             /* 0x6C */
    struct Moby *moby;              /* 0x70 */
    unsigned int sound;             /* 0x74 */
    struct LightningStorm *next;    /* 0x78 */
} LightningStorm;

typedef struct StormList {
    LightningStorm *used;           /* 0x00 */
    LightningStorm *free;           /* 0x04 */
} StormList;

typedef struct StormBlock {
    struct StormBlock *next;        /* 0x00 */
    char pad_04[8];
    StormList *list;                /* 0x0C */
    int count;                      /* 0x10 */
} StormBlock;

extern StormBlock *D_L01_003B2CD0;
extern unsigned char D_L01_0026CD64;
extern void MOBY_StopSound__FUi(unsigned int handle);

#define CALL_VIRTUAL(object, entry, moby)                                        \
    ((object)->vtable[entry].call((char *)(object) + (object)->vtable[entry].delta, moby))

void Update__18LightningStormType(void)
{
    StormBlock *block;

    for (block = D_L01_003B2CD0; block != 0; block = block->next) {
        StormList *list = block->list;
        LightningStorm *previous = 0;
        LightningStorm *storm = list->used;
        int count = block->count;
        LightningStorm *next;

        for (; storm != 0; storm = next) {
            next = storm->next;
            if (storm->active) {
                storm->timer--;
                if (storm->timer < 130) {
                    CALL_VIRTUAL(storm, 4, storm->moby);
                    CALL_VIRTUAL(storm, 2, storm->moby);
                }
            } else if (--storm->timer == 0) {
                MOBY_StopSound__FUi(storm->sound);
                if (previous != 0)
                    previous->next = next;
                else
                    list->used = next;
                storm->next = list->free;
                list->free = storm;
                count--;
                D_L01_0026CD64 = 0;
                continue;
            }
            previous = storm;
        }
        block->count = count;
    }
}
