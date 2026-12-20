/* BlasterShared_InitMuzzleFlash__FP4MobyP16BlasterLightVarsSc -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the muzzle flash light variables: a fixed start value, a random
 * phase, the mode byte, and the derived offset.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_12EAA0.c.
 */

typedef struct BlasterLightVars {
    float f00;                      /* 0x00 */
    char pad_04[0x18];
    float f1C;                      /* 0x1C */
    int f20;                        /* 0x20 */
} BlasterLightVars;

extern int rand(void);

void BlasterShared_InitMuzzleFlash__FP4MobyP16BlasterLightVarsSc(void *moby,
    BlasterLightVars *lights, signed char mode)
{
    float k = 6.2831855f;
    int r;

    lights->f00 = 4.0f;
    r = rand();
    lights->f20 = mode;
    lights->f1C = (float)r * 4.656612873077393e-10f * k + -3.1415927f;
}
