/* EffectsManager_AddEffectType__FP10EffectType -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts an effect type at the head of the list of registered types.
 */

typedef struct EffectType {
    struct EffectType *next;        /* 0x00 */
} EffectType;

typedef struct EffectManInternal {
    EffectType *types;              /* 0x00 */
} EffectManInternal;

extern EffectManInternal g_EffectMan_Internal;

void EffectsManager_AddEffectType__FP10EffectType(EffectType *type)
{
    type->next = g_EffectMan_Internal.types;
    g_EffectMan_Internal.types = type;
}
