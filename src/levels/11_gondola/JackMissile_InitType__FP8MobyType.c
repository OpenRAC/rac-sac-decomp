/* JackMissile_InitType__FP8MobyType -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the flash, smoke, pulse ring and shock wave effects of the missile,
 * remembers its target and looks up its three sounds.
 */

struct SOUND_ASSET_HANDLE;
struct FLASH_EmitterConfig;
struct ShockwaveTroupe;
struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
} MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L11_00284E4C;
extern int D_L11_00284E98;
extern struct Moby *D_L11_00284EA0;
extern struct FLASH_EmitterConfig g_jm_flashCfg;
extern struct ShockwaveTroupe D_L11_003CC010;
extern struct SOUND_ASSET_HANDLE D_L11_003C92E0;
extern const unsigned int D_L11_002C5B50[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(struct FLASH_EmitterConfig *config);
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void PulseRing_Init__Fv(void);
extern void ShockWave_Init__FP15ShockwaveTroupeUi(struct ShockwaveTroupe *troupe, unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles,
    unsigned int id, const unsigned int *list, int count);

void JackMissile_InitType__FP8MobyType(MobyType *type)
{
    MobyType *bossType;

    D_L11_00284E4C = FLASH_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0xB, g_ParticleTextureHandles[94], 0, 1, 1, 1, 1, 3, 10, 2));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&g_jm_flashCfg);
    D_L11_00284E98 = Smoke_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, g_ParticleTextureHandles[102], 0, 1, 1, 1, 0, 3, 10, 2));
    bossType = MOBY_GetType__FUi(0xFBD8CFB5);
    D_L11_00284EA0 = bossType->mobys;
    PulseRing_Init__Fv();
    ShockWave_Init__FP15ShockwaveTroupeUi(&D_L11_003CC010,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, g_ParticleTextureHandles[195], 0, 0, 0, 0, 0, 1, 2, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L11_003C92E0, 0x9EEF046C, D_L11_002C5B50, 3);
}
