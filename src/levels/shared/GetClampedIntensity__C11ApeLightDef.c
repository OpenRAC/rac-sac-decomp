/* GetClampedIntensity__C11ApeLightDef -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the stored light intensity, limited to one.
 */

typedef struct ApeLightDef {
    char pad_00[0x90];
    float intensity;                /* 0x90 */
} ApeLightDef;

static __inline__ float Min(float a, float b)
{
    return a <= b ? a : b;
}

float GetClampedIntensity__C11ApeLightDef(const ApeLightDef *self)
{
    return Min(self->intensity, 1.0f);
}
