/* Update__12TeleportType -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates every live teleport effect. One whose time runs out is detached from
 * its moby and goes from the live list of its block back to the free list.
 */

struct Moby;
struct Teleport;

typedef struct TeleportVtbl {
    char pad_00[0x20];
    short detachDelta;                        /* 0x20 */
    short detachIndex;
    int (*detachEffect)(void *self, struct Moby *moby); /* 0x24 */
} TeleportVtbl;

typedef struct Teleport {
    char pad_00[8];
    const TeleportVtbl *vtable;             /* 0x08 */
    char pad_0C[0x10];
    int framesLeft;                         /* 0x1C */
    struct Moby *moby;                      /* 0x20 */
    struct Teleport *next;                  /* 0x24 */
} Teleport;

typedef struct ACTOR_Block {
    Teleport *live;                         /* 0x00 */
    Teleport *free;                         /* 0x04 */
} ACTOR_Block;

typedef struct ACTOR_Group {
    struct ACTOR_Group *next;               /* 0x00 */
    char pad_04[8];
    ACTOR_Block *block;                     /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Group;

extern ACTOR_Group *D_L01_003B3210;
extern void Update__8Teleport(Teleport *self);

void Update__12TeleportType(void)
{
    ACTOR_Group *group;

    for (group = D_L01_003B3210; group != 0; group = group->next) {
        ACTOR_Block *block = group->block;
        Teleport *previous = 0;
        Teleport *effect, *next;
        int count = group->count;

        for (effect = block->live; effect != 0; effect = next) {
            next = effect->next;
            if (effect->framesLeft != 0) {
                if (--effect->framesLeft == 0) {
                    effect->vtable->detachEffect((char *)effect + effect->vtable->detachDelta, effect->moby);
                    if (previous != 0) {
                        previous->next = next;
                    } else {
                        block->live = next;
                    }
                    count--;
                    effect->next = block->free;
                    block->free = effect;
                    continue;
                }
                Update__8Teleport(effect);
            }
            previous = effect;
        }
        group->count = count;
    }
}
