/* SentryTurret02Shot_InitType__FP8MobyType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the flash materials, the impact particles and the flight sound of
 * the turret shot and has its mobys tracked as projectiles.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_UVColorRotVelConfig GENPAR_UVColorRotVelConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int g_st02s_flash_part_texId;
extern unsigned int g_st02s_mat_flash;
extern SOUND_ASSET_HANDLE D_L04_003D1540;
extern int D_L04_0028AC48;
extern GENPAR_UVColorRotVelConfig D_L04_0028AC50;
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern int GENPAR_UVColorRotVelRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelRefreshConfig__FP26GENPAR_UVColorRotVelConfigUi(GENPAR_UVColorRotVelConfig *config, unsigned int material);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern void PROJECTILE_TrackMobyType__FP8MobyType(MobyType *type);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void SentryTurret02Shot_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    g_st02s_mat_flash = DRAW_SetMaterialTexHandle__FUii(g_st02s_mat_flash,
        g_ParticleTextureHandles[g_st02s_flash_part_texId]);
    material = DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(g_st02s_mat_flash, 10);
    material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[19]);
    D_L04_0028AC48 = GENPAR_UVColorRotVelRegister__FUi(material);
    GENPAR_UVColorRotVelRefreshConfig__FP26GENPAR_UVColorRotVelConfigUi(&D_L04_0028AC50, material);
    LoadSound(&D_L04_003D1540, 0x444E0A2E, 0x65C415B0);
    PROJECTILE_TrackMobyType__FP8MobyType(type);
}
