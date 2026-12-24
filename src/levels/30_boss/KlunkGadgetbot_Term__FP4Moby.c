/* KlunkGadgetbot_Term__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a gadgetbot: takes it out of the world grid and destroys its remaining effects.
 */

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Effect {
    struct Effect *next;            /* 0x00 */
    struct Effect *prev;            /* 0x04 */
    const VMethod *vtbl;            /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                   /* 0x00 */
} EffectList;

typedef struct GridLink {
    struct GridLink *next;          /* 0x00 */
    char pad_04[0x10];
    struct GridLink **prev;         /* 0x14 */
} GridLink;

typedef struct GadgetbotState {
    char pad_00[0x40];
    GridLink link;                  /* 0x40 */
    char pad_58[0x280];
    EffectList effects;             /* 0x2D8 */
} GadgetbotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetbotState *state;          /* 0x58 */
} Moby;

static __inline__ void Unlink(GridLink *link)
{
    if (link->prev != 0) {
        *link->prev = link->next;
        if (link->next != 0)
            link->next->prev = link->prev;
        link->prev = 0;
    }
}

/* Two methods of an effect, called one after the other: the first returns a value that is
 * not used here, the second returns nothing. */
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

void KlunkGadgetbot_Term__FP4Moby(Moby *self)
{
    GadgetbotState *state = self->state;

    Unlink(&state->link);
    DestroyEffects(&state->effects, self);
}
