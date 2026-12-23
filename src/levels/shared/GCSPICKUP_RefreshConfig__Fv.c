/* GCSPICKUP_RefreshConfig__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the derived values of every pickup and pickup trail configuration.
 */

typedef struct PickupParams {
    char config[0x30];          /* 0x00 */
    char trail[0x30];           /* 0x30 */
} PickupParams;

typedef struct PickupConfig {
    int texture;                /* 0x00 */
    unsigned int material;      /* 0x04 */
    char pad_08[0x14];
    PickupParams params;        /* 0x1C */
} PickupConfig;

extern unsigned int D_L24_0035D194;
extern int D_L24_002D3940;
extern PickupConfig D_L24_0035D1A0[3];

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void GCSPICKUP_RefreshConfig__FP16GCSPICKUP_Config(void *config);
extern void GENPAR_GCS_PickupTrailRefreshConfig__FP28GENPAR_GCS_PickupTrailConfigUi(void *config, unsigned int material);

void GCSPICKUP_RefreshConfig__Fv(void)
{
    unsigned int material = DRAW_SetMaterialTexHandle__FUii(D_L24_0035D194, D_L24_002D3940);
    int i;

    for (i = 0; i < 3; i++) {
        void *config = D_L24_0035D1A0[i].params.config;
        void *trail = D_L24_0035D1A0[i].params.trail;

        GCSPICKUP_RefreshConfig__FP16GCSPICKUP_Config(config);
        GENPAR_GCS_PickupTrailRefreshConfig__FP28GENPAR_GCS_PickupTrailConfigUi(trail, material);
    }
}
