/* EffectsManager_UpdateEffects__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates every registered effect.
 */

typedef struct EffectVtbl {
    char pad_00[0x20];
    short updateDelta;           /* 0x20 */
    short updateIndex;
    void (*update)(void *self);  /* 0x24 */
} EffectVtbl;

typedef struct Effect {
    struct Effect *next;        /* 0x00 */
    const EffectVtbl *vtbl;     /* 0x04 */
} Effect;

extern Effect *g_EffectMan_Internal;

static __inline__ void UpdateEffect(Effect *effect)
{
    effect->vtbl->update((char *)effect + effect->vtbl->updateDelta);
}

void EffectsManager_UpdateEffects__Fv(void)
{
    Effect *effect = g_EffectMan_Internal;
    Effect *next;

    while (effect != 0) {
        next = effect->next;
        UpdateEffect(effect);
        effect = next;
    }
}
