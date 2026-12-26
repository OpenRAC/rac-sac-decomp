/* SetIntensity__11ApeLightDeff -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the square root of the given intensity in the light definition.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct ApeLightDef {
    char pad_00[0x90];
    float intensity;                /* 0x90 */
} ApeLightDef;

void SetIntensity__11ApeLightDeff(ApeLightDef *self, float intensity)
{
    self->intensity = EeSqrt(intensity);
}
