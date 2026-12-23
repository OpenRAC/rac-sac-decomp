/* EffectsManager_InitEffects__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises every registered effect.
 */

typedef struct EffectVtbl {
    char pad_00[0x10];
    short initDelta;             /* 0x10 */
    short initIndex;
    void (*init)(void *self);    /* 0x14 */
} EffectVtbl;

typedef struct Effect {
    struct Effect *next;        /* 0x00 */
    const EffectVtbl *vtbl;     /* 0x04 */
} Effect;

extern Effect *g_EffectMan_Internal;

static __inline__ void InitEffect(Effect *effect)
{
    effect->vtbl->init((char *)effect + effect->vtbl->initDelta);
}

void EffectsManager_InitEffects__Fv(void)
{
    Effect *effect = g_EffectMan_Internal;
    Effect *next;

    while (effect != 0) {
        next = effect->next;
        InitEffect(effect);
        effect = next;
    }
}
