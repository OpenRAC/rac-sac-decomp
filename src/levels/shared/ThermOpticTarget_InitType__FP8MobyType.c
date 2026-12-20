/* ThermOpticTarget_InitType__FP8MobyType -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the six material textures of the thermo-optic target from the
 * particle texture table, using the per-slot texture indices.
 *
 * Adapted from rac-sac-decomp src/levels/shared/JET_EffectRegister__FP16JET_EffectConfig.c
 * (material texture loop).
 */

extern unsigned int g_ParticleTextureHandles[];
extern unsigned int D_L01_002ADF20[];
extern unsigned int D_L01_003B0DE0[];
extern int DRAW_SetMaterialTexHandle__FUii(unsigned int, unsigned int);

void ThermOpticTarget_InitType__FP8MobyType(void *unused)
{
    unsigned int *p;
    unsigned int *tbl;
    unsigned int *idx;
    unsigned int i;

    i = 0;
    p = D_L01_003B0DE0;
    tbl = g_ParticleTextureHandles;
    idx = D_L01_002ADF20;
    do {
        i++;
        p[0] = DRAW_SetMaterialTexHandle__FUii(p[0], tbl[idx[0]]);
        idx++;
        p++;
    } while (i < 6);
}
