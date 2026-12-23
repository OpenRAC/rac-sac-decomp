/* RoboRatchet_Term__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the robot Ratchet out of the world grid, destroys its weapon and ends its
 * remaining status effects.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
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

typedef struct Moby {
    char pad_00[0x58];
    struct RoboRatchetState *state; /* 0x58 */
} Moby;

typedef struct RoboRatchetState {
    char pad_00[0xE0];
    GridLink link;                  /* 0xE0 */
    Moby *weapon;                   /* 0xF8 */
    char pad_FC[0xC];
    EffectList effects;             /* 0x108 */
} RoboRatchetState;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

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

/* Two methods of an effect: ending it on the enemy tells whether it was still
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

void RoboRatchet_Term__FP4Moby(Moby *self)
{
    RoboRatchetState *state = self->state;

    UnlinkNode(&state->link);
    if (state->weapon != 0)
        MOBY_DestroyMoby__FP4MobybN21(state->weapon, 1, 1, 1);
    DestroyEffects(&state->effects, self);
}
