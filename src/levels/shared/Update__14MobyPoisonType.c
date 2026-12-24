/* Update__14MobyPoisonType -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the time of every poison effect; one that runs out is taken off
 * its object and goes back to the free list of its block. The time, already zero
 * by then, is set to zero again after the two calls, as in the retail.
 */

struct Moby;

/* One virtual method: the adjustment of the object pointer, then the code. */
typedef struct EffectMethod {
    short delta;
    short index;
    int (*call)(void *self, struct Moby *moby);
} EffectMethod;

typedef struct EffectVtable {
    EffectMethod reserved[2];       /* 0x00 */
    EffectMethod killEffect;        /* 0x10 */
    EffectMethod attach;            /* 0x18 */
    EffectMethod detach;            /* 0x20 */
} EffectVtable;

#define CALL_EFFECT(object, method, moby) \
    ((object)->vtable->method.call((char *)(object) + (object)->vtable->method.delta, (moby)))

typedef struct MobyPoison {
    char pad_00[8];
    const EffectVtable *vtable;     /* 0x08 */
    char pad_0C[0x18];
    int timeLeft;                   /* 0x24 */
    struct Moby *moby;              /* 0x28 */
    struct MobyPoison *next;        /* 0x2C */
} MobyPoison;

typedef struct PoisonList {
    MobyPoison *active;             /* 0x00 */
    MobyPoison *free;               /* 0x04 */
} PoisonList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    PoisonList *list;               /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

extern ACTOR_Block *D_L03_003DF388;

void Update__14MobyPoisonType(void *self)
{
    ACTOR_Block *block;

    for (block = D_L03_003DF388; block != 0; block = block->next) {
        PoisonList *list = block->list;
        MobyPoison *previous = 0;
        MobyPoison *poison = list->active;
        int count = block->count;

        while (poison != 0) {
            MobyPoison *next = poison->next;

            if (poison->timeLeft != 0 && --poison->timeLeft == 0) {
                CALL_EFFECT(poison, detach, poison->moby);
                CALL_EFFECT(poison, killEffect, poison->moby);
                poison->timeLeft = 0;
                if (previous != 0)
                    previous->next = next;
                else
                    list->active = next;
                poison->next = list->free;
                list->free = poison;
                count--;
            } else {
                previous = poison;
            }
            poison = next;
        }
        block->count = count;
    }
}
