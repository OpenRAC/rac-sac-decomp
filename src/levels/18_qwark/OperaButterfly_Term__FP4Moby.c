/* OperaButterfly_Term__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the butterfly: stops its state machine, runs the shared clean-up, reports the
 * death to the opera controller and destroys the remaining effects.
 * The result of the method that ends an effect is not used.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaAlienSmall_Term__FP4Moby.c.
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

typedef struct OperaData {
    char pad_00[0x38];
    char machine[0x14];                     /* 0x38 */
    EffectList effects;                     /* 0x4C */
} OperaData;

typedef struct Moby {
    char pad_00[0x58];
    OperaData *data;                        /* 0x58 */
} Moby;

extern void Terminate__12StateMachine(void *self);
extern void OperaShared_TerminateMoby__FP4Moby(Moby *moby);
extern void OperaController_NotifyEnemyDied__FP4Moby(Moby *moby);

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

void OperaButterfly_Term__FP4Moby(Moby *moby)
{
    OperaData *data = moby->data;
    EffectList *effects = &data->effects;

    Terminate__12StateMachine(data->machine);
    OperaShared_TerminateMoby__FP4Moby(moby);
    OperaController_NotifyEnemyDied__FP4Moby(moby);
    DestroyEffects(effects, moby);
}
