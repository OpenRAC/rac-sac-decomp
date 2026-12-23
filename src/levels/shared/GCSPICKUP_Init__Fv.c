/* GCSPICKUP_Init__Fv -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the pickup particle systems and creates the group of each pickup
 * type.
 */

typedef struct PickupConfig {
    int texture;                /* 0x00 */
    unsigned int material;      /* 0x04 */
    char pad_08[0x14];
    char config[0x30];          /* 0x1C */
    char trail[0x30];           /* 0x4C */
} PickupConfig;

typedef struct PickupType {
    int system;                 /* 0x00 */
    char group[0x38];           /* 0x04 */
} PickupType;

typedef struct PickupState {
    PickupType types[3];        /* 0x00 */
    int trailSystem;            /* 0xB4 */
} PickupState;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L24_0035D194;
extern PickupConfig D_L24_0035D1A0[3];
extern PickupState g_gcspickup;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_GCS_PickupTrailRegister__FUi(unsigned int material);
extern int GCSPICKUP_Register__FUi(unsigned int material);
extern void GCSPICKUP_GroupCreate__FP15GCSPICKUP_GroupiPC16GCSPICKUP_ConfigiPC28GENPAR_GCS_PickupTrailConfig(
    void *group, int system, const void *config, int trailSystem, const void *trailConfig);
extern void GCSPICKUP_RefreshConfig__Fv(void);

static __inline__ unsigned int GetTextureHandle(int texture)
{
    return texture != -1 ? g_ParticleTextureHandles[texture] : 0xFFFFFFFE;
}

void GCSPICKUP_Init__Fv(void)
{
    int i;

    g_gcspickup.trailSystem = GENPAR_GCS_PickupTrailRegister__FUi(
        DRAW_SetMaterialTexHandle__FUii(D_L24_0035D194, GetTextureHandle(0x108)));
    for (i = 0; i < 3; i++) {
        unsigned int material = D_L24_0035D1A0[i].material;

        g_gcspickup.types[i].system = GCSPICKUP_Register__FUi(
            DRAW_SetMaterialTexHandle__FUii(material, GetTextureHandle(D_L24_0035D1A0[i].texture)));
        GCSPICKUP_GroupCreate__FP15GCSPICKUP_GroupiPC16GCSPICKUP_ConfigiPC28GENPAR_GCS_PickupTrailConfig(
            g_gcspickup.types[i].group, g_gcspickup.types[i].system, D_L24_0035D1A0[i].config,
            g_gcspickup.trailSystem, D_L24_0035D1A0[i].trail);
    }
    GCSPICKUP_RefreshConfig__Fv();
}
