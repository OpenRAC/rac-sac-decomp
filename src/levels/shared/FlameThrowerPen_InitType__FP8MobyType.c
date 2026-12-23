/* FlameThrowerPen_InitType__FP8MobyType -- 924 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares everything the flame thrower pen shares: the spitfire emitter, the
 * glow and flash materials, the dripping fire, dust and scorch mark systems,
 * and the four sounds.
 */

typedef struct MobyType MobyType;
typedef struct Spitfire_EmitterConfig Spitfire_EmitterConfig;
typedef struct DECAL_CSRampConfig DECAL_CSRampConfig;
typedef struct DECAL_CircleVolume DECAL_CircleVolume;
typedef struct PAR_Group PAR_Group;

typedef struct {
    unsigned int unk_00;
    unsigned int unk_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    unsigned int fire;
    unsigned int smoke;
} DrippyFireHandles;

extern Spitfire_EmitterConfig D_L01_003ACDB8;
extern DECAL_CSRampConfig D_L01_0026B840;
extern DECAL_CircleVolume D_L01_0026B860;
extern int g_ParticleTextureHandles[];
extern unsigned int g_ftGlowMat1;
extern unsigned int g_ftFlashMat1;
extern unsigned int g_ftFlashMat2;
extern unsigned int g_ftFlashMat3;
extern unsigned int g_ftFlashMat4;
extern int D_L01_0026B780;
extern int D_L01_0026B784;
extern int D_L01_0026B7AC;
extern DrippyFireHandles D_L01_0026B778;
extern SOUND_ASSET_HANDLE D_L01_003ACE20;
extern SOUND_ASSET_HANDLE D_L01_003ACE28;
extern SOUND_ASSET_HANDLE D_L01_003ACE30;
extern SOUND_ASSET_HANDLE D_L01_003ACE38;

extern void Spitfire_RefreshConfig__FP22Spitfire_EmitterConfig(Spitfire_EmitterConfig *config);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern DrippyFireHandles DrippyFire_RegisterParticleSystem__FUiUi(unsigned int fireMaterial, unsigned int smokeMaterial);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(DECAL_CSRampConfig *config);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(DECAL_CircleVolume *volume);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material, void (*update)(PAR_Group *));
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

#define SET_MATERIAL DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

static __inline__ void RegisterDrippyFire(DrippyFireHandles *out, unsigned int fireMaterial,
    unsigned int smokeMaterial)
{
    *out = DrippyFire_RegisterParticleSystem__FUiUi(fireMaterial, smokeMaterial);
}

static __inline__ void FindSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE handle;

    LOADER_FindSound__FUiUi(&handle, bank, id);
    *out = handle;
}

void FlameThrowerPen_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    Spitfire_RefreshConfig__FP22Spitfire_EmitterConfig(&D_L01_003ACDB8);

    g_ftGlowMat1 = SET_MATERIAL(16, g_ParticleTextureHandles[289], 0, 0, 1, 0, 0, 3, 10, 0);
    g_ftFlashMat1 = SET_MATERIAL(18, g_ParticleTextureHandles[289], 0, 0, 1, 0, 0, 1, 10, 0);
    g_ftFlashMat2 = SET_MATERIAL(19, g_ParticleTextureHandles[289], 0, 0, 1, 0, 0, 3, 10, 0);
    g_ftFlashMat3 = SET_MATERIAL(19, g_ParticleTextureHandles[288], 0, 0, 1, 0, 0, 3, 10, 0);
    g_ftFlashMat4 = SET_MATERIAL(19, g_ParticleTextureHandles[288], 0, 0, 1, 0, 0, 3, 10, 0);

    material = SET_MATERIAL(16, g_ParticleTextureHandles[81], 0, 0, 1, 0, 0, 1, 10, 0);
    RegisterDrippyFire(&D_L01_0026B778, material,
        SET_MATERIAL(16, g_ParticleTextureHandles[84], 0, 0, 1, 0, 0, 3, 10, 0));

    D_L01_0026B780 = DUST_RegisterParticleSystem__FUi(
        SET_MATERIAL(10, g_ParticleTextureHandles[87], 0, 0, 1, 1, 0, 3, 10, 0));
    D_L01_0026B784 = DUST_RegisterParticleSystem__FUi(
        SET_MATERIAL(10, g_ParticleTextureHandles[81], 0, 0, 1, 1, 0, 1, 10, 0));

    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L01_0026B840);
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume(&D_L01_0026B860);
    D_L01_0026B7AC = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(
        SET_MATERIAL(10, g_ParticleTextureHandles[275], 0, 0, 1, 1, 0, 1, 6, 0), 0);

    FindSound(&D_L01_003ACE20, 0x9BC3A26B, 0xFB3FF805);
    FindSound(&D_L01_003ACE28, 0x9BC3A26B, 0x9CD8BAC5);
    FindSound(&D_L01_003ACE30, 0x9BC3A26B, 0xB64F1375);
    FindSound(&D_L01_003ACE38, 0xAA2CD93E, 0x8FCE367C);
}
