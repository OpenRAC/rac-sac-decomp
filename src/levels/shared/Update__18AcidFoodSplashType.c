/* Update__18AcidFoodSplashType -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances every live actor of every block by one frame. An actor whose lifetime
 * runs out is moved from the used chain to the free chain.
 */

typedef struct AcidFoodSplash_actor AcidFoodSplash_actor;

typedef struct AcidFoodSplash_actor_vtable {
    char pad_00[8];
    short updateDelta;                      /* 0x08 */
    void (*update)(void *self, int arg);    /* 0x0C */
} AcidFoodSplash_actor_vtable;

struct AcidFoodSplash_actor {
    char pad_00[8];
    AcidFoodSplash_actor_vtable *vtable;        /* 0x08 */
    char pad_0C[0xD4 - 0x0C];
    int life;                               /* 0xD4 */
    AcidFoodSplash_actor *next;              /* 0xD8 */
};

typedef struct ActorChain {
    AcidFoodSplash_actor *used;              /* 0x00 */
    AcidFoodSplash_actor *free;              /* 0x04 */
} ActorChain;

typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    ActorChain *chain;                      /* 0x0C */
    int usedCount;                          /* 0x10 */
} ActorBlock;

extern ActorBlock *D_L03_003DDEB0;

void Update__18AcidFoodSplashType(void)
{
    ActorBlock *block;

    for (block = D_L03_003DDEB0; block != 0; block = block->next) {
        ActorChain *chain = block->chain;
        AcidFoodSplash_actor *previous = 0;
        AcidFoodSplash_actor *actor;
        AcidFoodSplash_actor *next;
        int count = block->usedCount;

        for (actor = chain->used; actor != 0; actor = next) {
            next = actor->next;
            if (actor->life != 0) {
                if (--actor->life == 0) {
                    if (previous != 0) {
                        previous->next = next;
                    } else {
                        chain->used = next;
                    }
                    actor->next = chain->free;
                    chain->free = actor;
                    count--;
                    continue;
                }
                actor->vtable->update((char *)actor + actor->vtable->updateDelta, 0);
            }
            previous = actor;
        }
        block->usedCount = count;
    }
}
