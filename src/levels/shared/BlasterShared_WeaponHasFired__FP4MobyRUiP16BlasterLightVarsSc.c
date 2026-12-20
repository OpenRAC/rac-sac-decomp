/* BlasterShared_WeaponHasFired__FP4MobyRUiP16BlasterLightVarsSc -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the blaster weapon as fired: sets the state, starts the blend of the
 * moby's fire animation, initialises the muzzle flash, and copies the moby
 * position into the light variables.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_12C150.c.
 */

typedef struct Moby {
    char pad_00[0x30];
    float pos[3];                   /* 0x30 */
} Moby;

typedef struct BlasterLightVars {
    char pad_00[0x0C];
    float f0C;                      /* 0x0C */
    float pos[3];                   /* 0x10 */
} BlasterLightVars;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
    int flag, int extra, float zero);
extern void BlasterShared_InitMuzzleFlash__FP4MobyP16BlasterLightVarsSc(Moby *moby,
    BlasterLightVars *lights, signed char mode);

void BlasterShared_WeaponHasFired__FP4MobyRUiP16BlasterLightVarsSc(Moby *moby, unsigned int *state,
    BlasterLightVars *lights, signed char mode)
{
    float *from;
    float *to;

    *state = 2;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.1f, 0, 1, 0.0f);
    BlasterShared_InitMuzzleFlash__FP4MobyP16BlasterLightVarsSc(moby, lights, mode);
    from = moby->pos;
    to = lights->pos;
    lights->f0C = 15.0f;
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}
