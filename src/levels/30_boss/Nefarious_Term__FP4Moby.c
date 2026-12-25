/* Nefarious_Term__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the boss: takes it out of the world grid and destroys its remaining effects.
 * The result of the call that ends an effect is not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
 */

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Effect {
    struct Effect *next;                    /* 0x00 */
    struct Effect *prev;                    /* 0x04 */
    const VMethod *vtbl;                    /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                           /* 0x00 */
} EffectList;

typedef struct GridLink {
    struct GridLink *next;                  /* 0x00 */
    char pad_04[0x10];
    struct GridLink **prev;                 /* 0x14 */
} GridLink;

typedef struct NefariousData {
    char pad_00[0x68];
    GridLink link;                          /* 0x68 */
    char pad_80[0xC];
    EffectList effects;                     /* 0x8C */
} NefariousData;

typedef struct Moby {
    char pad_00[0x58];
    NefariousData *data;                    /* 0x58 */
} Moby;

static __inline__ void UnlinkNode(GridLink *link)
{
    if (link->prev != 0) {
        *link->prev = link->next;
        if (link->next != 0) {
            link->next->prev = link->prev;
        }
        link->prev = 0;
    }
}

/* Two methods of an effect: ending it on the moby tells whether it was still
 * running, removing it from the list returns nothing. */
typedef int (*EffectEndMethod)();

typedef void (*EffectRemoveMethod)();

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void Nefarious_Term__FP4Moby(Moby *moby)
{
    NefariousData *data = moby->data;

    UnlinkNode(&data->link);
    DestroyEffects(&data->effects, moby);
}
