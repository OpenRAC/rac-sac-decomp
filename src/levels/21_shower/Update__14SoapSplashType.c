/* Update__14SoapSplashType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the life of every soap splash in use. A splash whose time is up is
 * detached from its moby and moved from the used chain to the free chain.
 * The parameter self is ignored.
 */

struct Moby;

typedef struct SoapSplashVtable {
    char pad_00[0x20];
    short detachDelta;                      /* 0x20 */
    short detachIndex;
    int (*detach)(void *self, struct Moby *moby);   /* 0x24 */
} SoapSplashVtable;

typedef struct SoapSplash_actor {
    char pad_00[8];
    const SoapSplashVtable *vtable;         /* 0x08 */
    char pad_0C[8];
    int life;                               /* 0x14 */
    struct Moby *moby;                      /* 0x18 */
    struct SoapSplash_actor *next;          /* 0x1C */
} SoapSplash_actor;

typedef struct SoapSplash_actorList {
    SoapSplash_actor *used;                 /* 0x00 */
    SoapSplash_actor *free;                 /* 0x04 */
} SoapSplash_actorList;

typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    SoapSplash_actorList *list;             /* 0x0C */
    int usedCount;                          /* 0x10 */
} ActorBlock;

extern ActorBlock *D_L21_003D52D0;

void Update__14SoapSplashType(void *self)
{
    ActorBlock *block;

    for (block = D_L21_003D52D0; block != 0; block = block->next) {
        SoapSplash_actorList *list = block->list;
        SoapSplash_actor *previous = 0;
        SoapSplash_actor *actor;
        SoapSplash_actor *next;
        int count = block->usedCount;

        for (actor = list->used; actor != 0; actor = next) {
            next = actor->next;
            if (actor->life != 0 && --actor->life == 0) {
                actor->vtable->detach((char *)actor + actor->vtable->detachDelta, actor->moby);
                if (previous != 0) {
                    previous->next = next;
                } else {
                    list->used = next;
                }
                actor->next = list->free;
                list->free = actor;
                count--;
            } else {
                previous = actor;
            }
        }
        block->usedCount = count;
    }
}
