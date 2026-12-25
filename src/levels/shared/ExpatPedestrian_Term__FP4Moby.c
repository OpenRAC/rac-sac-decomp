/* ExpatPedestrian_Term__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends an expat pedestrian: takes it out of the dynamic world grid and destroys its
 * remaining status effects.
 *
 * Adapted from rac-sac-decomp src/levels/11_gondola/ExpatGondola_Term__FP4Moby.c.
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

typedef struct GridHandle {
    unsigned short index;           /* 0x00 */
    char pad_02;
    unsigned char grid;             /* 0x03 */
} GridHandle;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct PedestrianState {
    char pad_00[8];
    GridHandle link;                /* 0x08 */
    char pad_0C[0x8C];
    EffectList effects;             /* 0x98 */
} PedestrianState;

typedef struct Moby {
    char pad_00[0x58];
    PedestrianState *state;         /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

static __inline__ void Release(WorldGrid *grid, unsigned short *index)
{
    if (*index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *index);
        *index = 0xFFFF;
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

void ExpatPedestrian_Term__FP4Moby(Moby *self)
{
    PedestrianState *state = self->state;

    Release(&G_dynaGrid[state->link.grid], &state->link.index);
    DestroyEffects(&state->effects, self);
}
