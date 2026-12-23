/* func_L01_1170E8 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the outer and centre crate smoke materials the current smoke texture
 * and refreshes both particle configurations with them.
 */

typedef struct GENPAR_CrateSmokeOuterConfig GENPAR_CrateSmokeOuterConfig;
typedef struct GENPAR_CrateSmokeCenterConfig GENPAR_CrateSmokeCenterConfig;

extern unsigned int D_L01_003B0EDC;
extern unsigned int D_L01_003B0EE0;
extern GENPAR_CrateSmokeOuterConfig D_L01_0026CBB0;
extern GENPAR_CrateSmokeCenterConfig D_L01_0026CBF8;
extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(GENPAR_CrateSmokeOuterConfig *config, unsigned int material);
extern void GENPAR_CrateSmokeCenterRefreshConfig__FP29GENPAR_CrateSmokeCenterConfigUi(GENPAR_CrateSmokeCenterConfig *config, unsigned int material);

void func_L01_1170E8(void)
{
    unsigned int material;

    material = DRAW_SetMaterialTexHandle__FUii(D_L01_003B0EDC, g_ParticleTextureHandles[125]);
    GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(&D_L01_0026CBB0, material);
    material = DRAW_SetMaterialTexHandle__FUii(D_L01_003B0EE0, g_ParticleTextureHandles[125]);
    GENPAR_CrateSmokeCenterRefreshConfig__FP29GENPAR_CrateSmokeCenterConfigUi(&D_L01_0026CBF8, material);
}
