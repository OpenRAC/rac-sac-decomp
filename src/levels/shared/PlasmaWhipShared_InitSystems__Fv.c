/* PlasmaWhipShared_InitSystems__Fv -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the fire particle systems of every whip level once: the fire of the
 * whip itself and, above the first level, the flames and sparks on its victims.
 */

struct GENPAR_PlasmaWhipFireConfig;
struct GENPAR_MobyFlameFireConfig;

typedef struct MobyFlameEffect {
    int fireSystem;                         /* 0x00 */
    struct GENPAR_MobyFlameFireConfig *fireConfig; /* 0x04 */
    char pad_08[0x18];
    int firecracker;                        /* 0x20 */
} MobyFlameEffect;

extern int g_ParticleTextureHandles[];
extern int D_L03_002977C0[8];
extern unsigned int D_L03_003DC278[8];
extern unsigned int D_L03_003DC298[8];
extern const int D_L03_002D90D8[8];
extern struct GENPAR_PlasmaWhipFireConfig *D_L03_00297940[8];
extern MobyFlameEffect *D_L03_00297AF8[8];

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void GENPAR_PlasmaWhipFireRefreshConfig__FP27GENPAR_PlasmaWhipFireConfigUi(
    struct GENPAR_PlasmaWhipFireConfig *config, unsigned int material);
extern int GENPAR_PlasmaWhipFireRegister__FUi(unsigned int material);
extern void GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(
    struct GENPAR_MobyFlameFireConfig *config, unsigned int material);
extern int GENPAR_MobyFlameFireRegister__FUi(unsigned int material);
extern void FIRECRACKER_Register__F28FIRECRACKER_NoSmokeBuiltinID(int id);

void PlasmaWhipShared_InitSystems__Fv(void)
{
    int i;

    if (D_L03_002977C0[0] == -1) {
        for (i = 0; i < 8; i++) {
            D_L03_003DC278[i] = DRAW_SetMaterialTexHandle__FUii(D_L03_003DC278[i],
                g_ParticleTextureHandles[D_L03_002D90D8[i]]);
            GENPAR_PlasmaWhipFireRefreshConfig__FP27GENPAR_PlasmaWhipFireConfigUi(
                D_L03_00297940[i], D_L03_003DC278[i]);
            D_L03_002977C0[i] = GENPAR_PlasmaWhipFireRegister__FUi(D_L03_003DC278[i]);
            if (i != 0) {
                D_L03_003DC298[i] = DRAW_SetMaterialTexHandle__FUii(D_L03_003DC298[i],
                    g_ParticleTextureHandles[D_L03_002D90D8[i]]);
                GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(
                    D_L03_00297AF8[i]->fireConfig, D_L03_003DC278[i]);
                D_L03_00297AF8[i]->fireSystem =
                    GENPAR_MobyFlameFireRegister__FUi(D_L03_003DC298[i]);
                FIRECRACKER_Register__F28FIRECRACKER_NoSmokeBuiltinID(
                    D_L03_00297AF8[i]->firecracker);
            }
        }
    }
}
