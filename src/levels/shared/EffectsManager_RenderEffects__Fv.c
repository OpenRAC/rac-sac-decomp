/* EffectsManager_RenderEffects__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders every registered effect.
 */

typedef struct EffectVtbl {
    char pad_00[0x28];
    short renderDelta;           /* 0x28 */
    short renderIndex;
    void (*render)(void *self);  /* 0x2C */
} EffectVtbl;

typedef struct Effect {
    struct Effect *next;        /* 0x00 */
    const EffectVtbl *vtbl;     /* 0x04 */
} Effect;

extern Effect *g_EffectMan_Internal;

static __inline__ void RenderEffect(Effect *effect)
{
    effect->vtbl->render((char *)effect + effect->vtbl->renderDelta);
}

void EffectsManager_RenderEffects__Fv(void)
{
    Effect *effect = g_EffectMan_Internal;
    Effect *next;

    while (effect != 0) {
        next = effect->next;
        RenderEffect(effect);
        effect = next;
    }
}
