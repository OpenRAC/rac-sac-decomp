/* EffectsManager_PreMobyInitEffects__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the initialisation that precedes the mobys' own for every registered effect.
 */

typedef struct EffectVtbl {
    char pad_00[0x8];
    short preMobyInitDelta;      /* 0x08 */
    short preMobyInitIndex;
    void (*preMobyInit)(void *self); /* 0x0C */
} EffectVtbl;

typedef struct Effect {
    struct Effect *next;        /* 0x00 */
    const EffectVtbl *vtbl;     /* 0x04 */
} Effect;

extern Effect *g_EffectMan_Internal;

static __inline__ void PreMobyInitEffect(Effect *effect)
{
    effect->vtbl->preMobyInit((char *)effect + effect->vtbl->preMobyInitDelta);
}

void EffectsManager_PreMobyInitEffects__Fv(void)
{
    Effect *effect = g_EffectMan_Internal;
    Effect *next;

    while (effect != 0) {
        next = effect->next;
        PreMobyInitEffect(effect);
        effect = next;
    }
}
