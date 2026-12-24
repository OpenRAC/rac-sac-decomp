/* GetPercentage__19ApeAnimPlayAnimNode -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how far the animation has played, as a fraction of its duration,
 * or zero when no animation is set.
 */

typedef struct ApeAnimDef {
    char pad_00[8];
    float duration;                 /* 0x08 */
} ApeAnimDef;

typedef struct ApeAnimPlayAnimNode {
    char pad_00[0x38];
    float time;                     /* 0x38 */
    char pad_3C[4];
    ApeAnimDef *animDef;            /* 0x40 */
} ApeAnimPlayAnimNode;

float GetPercentage__19ApeAnimPlayAnimNode(ApeAnimPlayAnimNode *self)
{
    float percentage;

    if (self->animDef != 0) {
        float duration = self->animDef->duration;

        percentage = self->time / duration;
    } else {
        percentage = 0.0f;
    }
    return percentage;
}
