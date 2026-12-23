/* Mine_InitType__FP8MobyType -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the mine type: registers the materials and particle systems of its
 * bolts, scorch mark, dust and flash, and looks up its sounds.
 */

struct MobyType;
struct SOUND_ASSET_HANDLE;

typedef struct ElectricConfig {
    int unk_00[4];                  /* 0x00 */
    int system;                     /* 0x10 */
    int unk_14[12];                 /* 0x14 */
} ElectricConfig;

typedef struct MineTypeRef {
    struct MobyType *type;
} MineTypeRef;

typedef struct RampConfig {
    int unk_00[8];
} RampConfig;

extern MineTypeRef D_L03_00295BBC;
extern int D_L03_00295BC0;
extern RampConfig D_L03_00295C38[3];
extern char D_L03_00295C98[];
extern int D_L03_00295CA8;
extern int D_L03_00295D38;
extern char D_L03_00295D40[];
extern ElectricConfig D_L03_00295D88;
extern ElectricConfig D_L03_00295DF0;
extern ElectricConfig D_L03_003DD4D0[8];
extern struct SOUND_ASSET_HANDLE D_L03_003DA688;
extern const unsigned int D_L03_002D76F8[];
extern int g_mRandomBoltTex[];
extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern int Electric_RegisterSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material, void *update);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(void *volume);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(void *config);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(void *config);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *out,
    unsigned int bank, const unsigned int *ids, int count);

#define SetMaterial DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

static __inline__ void RegisterElectric(ElectricConfig *config, unsigned int material)
{
    config->system = Electric_RegisterSystem__FUi(material);
}

void Mine_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;
    int i;
    unsigned int j;

    D_L03_00295BBC.type = type;

    material = SetMaterial(11, g_ParticleTextureHandles[64], 0, 1, 1, 0, 1, 3, 6, 0);
    RegisterElectric(&D_L03_00295D88, material);
    for (i = 0; i < 8; i++) {
        material = SetMaterial(11, g_ParticleTextureHandles[g_mRandomBoltTex[i]],
            0, 1, 1, 0, 1, 3, 6, 0);
        D_L03_003DD4D0[i] = D_L03_00295DF0;
        RegisterElectric(&D_L03_003DD4D0[i], material);
    }

    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(41);

    material = SetMaterial(7, g_ParticleTextureHandles[196], 0, 0, 1, 1, 0, 1, 6, 0);
    D_L03_00295BC0 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(material, 0);
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume(D_L03_00295C98);
    for (j = 0; j < 3; j++) {
        DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L03_00295C38[j]);
    }

    material = SetMaterial(11, g_ParticleTextureHandles[87], 0, 0, 1, 1, 0, 3, 10, 0);
    D_L03_00295CA8 = DUST_RegisterParticleSystem__FUi(material);

    material = SetMaterial(11, g_ParticleTextureHandles[187], 0, 0, 1, 1, 1, 3, 10, 2);
    D_L03_00295D38 = FLASH_RegisterSystem__FUi(material);
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(D_L03_00295D40);

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L03_003DA688, 0xB4E75070,
        D_L03_002D76F8, 12);
}
