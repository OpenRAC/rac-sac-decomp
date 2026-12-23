/* EffectsManager_ResetEffects__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets every registered effect.
 */

typedef struct EffectVtbl {
    char pad_00[0x18];
    short resetDelta;            /* 0x18 */
    short resetIndex;
    void (*reset)(void *self);   /* 0x1C */
} EffectVtbl;

typedef struct Effect {
    struct Effect *next;        /* 0x00 */
    const EffectVtbl *vtbl;     /* 0x04 */
} Effect;

extern Effect *g_EffectMan_Internal;

static __inline__ void ResetEffect(Effect *effect)
{
    effect->vtbl->reset((char *)effect + effect->vtbl->resetDelta);
}

void EffectsManager_ResetEffects__Fv(void)
{
    Effect *effect = g_EffectMan_Internal;
    Effect *next;

    while (effect != 0) {
        next = effect->next;
        ResetEffect(effect);
        effect = next;
    }
}
