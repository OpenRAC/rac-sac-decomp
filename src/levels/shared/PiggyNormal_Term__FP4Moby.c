/* PiggyNormal_Term__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a pig: takes it out of the world grid and destroys its remaining status effects.
 */

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*func)();                  /* 0x04 */
} VMethod;

typedef struct Effect {
    struct Effect *next;            /* 0x00 */
    struct Effect *previous;        /* 0x04 */
    const VMethod *vtbl;            /* 0x08 */
} Effect;

typedef struct EffectCallbackManager {
    Effect *head;                   /* 0x00 */
} EffectCallbackManager;

typedef struct PiggyNormalContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char pad_020[0x170];
    EffectCallbackManager effects;  /* 0x190 */
} PiggyNormalContent;

typedef struct Moby {
    char pad_00[0x58];
    PiggyNormalContent *state;      /* 0x58 */
} Moby;

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

/* Two methods of an effect: ending it tells whether it was still running, removing it
 * from the list returns nothing. */
typedef int (*EffectEndMethod)();

typedef void (*EffectRemoveMethod)();

static __inline__ void DestroyEffects(EffectCallbackManager *effects, Moby *moby)
{
    while (effects->head != 0) {
        Effect *effect = effects->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void PiggyNormal_Term__FP4Moby(Moby *self)
{
    PiggyNormalContent *content = self->state;

    Unlink(&content->link);
    DestroyEffects(&content->effects, self);
}
