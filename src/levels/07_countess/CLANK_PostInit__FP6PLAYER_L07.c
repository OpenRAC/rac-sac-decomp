/* CLANK_PostInit__FP6PLAYER -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up what Clank needs once the player exists: the particle systems and materials
 * of his rockets, sparks and splashes (once per level) and his landing and step sounds.
 * The retail code also compares the level number with a list of levels at the end and
 * does nothing with the answer.
 */

typedef struct SOUND_ASSET_HANDLE { unsigned int bank; int index; } SOUND_ASSET_HANDLE;
typedef struct GENPAR_Config { char data[0x50]; } GENPAR_Config;
typedef struct FootstepSounds FootstepSounds;

typedef struct Skeleton {
    char pad_000[0x130];
    unsigned long jointFlags;               /* 0x130 */
} Skeleton;

typedef struct Moby {
    char pad_00[0x4C];
    Skeleton *skeleton;                     /* 0x4C */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern int D_L07_0025AD1C;
extern int D_L07_0025AD20;
extern int D_L07_0025AC7C;
extern int G_levelId;
extern int g_ParticleTextureHandles[];
extern GENPAR_Config D_L07_0025AD28;
extern GENPAR_Config D_L07_0025AD78;
extern GENPAR_Config D_L07_0025ADC8;
extern GENPAR_Config D_L07_0025AE18;
extern SOUND_ASSET_HANDLE D_L07_003994C0[3];
extern const unsigned int D_L07_00298080[3];
extern FootstepSounds D_L07_00399280;
extern void CLANK_RegisterJetEffect__Fv(void);

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zWrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

extern void GENPAR_ClankRocketBootRefreshConfig__FP28GENPAR_ClankRocketBootConfigUi(GENPAR_Config *config, unsigned int material);
extern void GENPAR_ClankRocketKickRefreshConfig__FP28GENPAR_ClankRocketKickConfigUi(GENPAR_Config *config, unsigned int material);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern int SparkSpriteNew_RegisterFlatParticleSystem__FUi(unsigned int material);
extern void Splash_Init__Fv(void);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *hashes, int count);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(FootstepSounds *out, unsigned int bank, unsigned int commonBank);

/* Tells whether the current level is one of four. */
static __inline__ unsigned char IsSpecialLevel(void)
{
    return G_levelId == 29 || G_levelId == 19 || G_levelId == 13 || G_levelId == 4;
}

void CLANK_PostInit__FP6PLAYER(PLAYER *player)
{
    if (D_L07_0025AD1C == -1) {
        unsigned int material;

        CLANK_RegisterJetEffect__Fv();
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, g_ParticleTextureHandles[33], 0, 0, 1, 1, 0, 2, 10, 0);
        GENPAR_ClankRocketBootRefreshConfig__FP28GENPAR_ClankRocketBootConfigUi(&D_L07_0025AD28, material);
        GENPAR_ClankRocketBootRefreshConfig__FP28GENPAR_ClankRocketBootConfigUi(&D_L07_0025AD78, material);
        GENPAR_ClankRocketKickRefreshConfig__FP28GENPAR_ClankRocketKickConfigUi(&D_L07_0025ADC8, material);
        GENPAR_ClankRocketKickRefreshConfig__FP28GENPAR_ClankRocketKickConfigUi(&D_L07_0025AE18, material);
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0);
        D_L07_0025AD20 = SPARK_RegisterParticleSystem__FUi(material);
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[264], 0, 0, 0, 1, 0, 3, 0, 0);
        D_L07_0025AC7C = SparkSpriteNew_RegisterFlatParticleSystem__FUi(material);
        Splash_Init__Fv();
    }
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L07_003994C0, 0xF61F2F65, D_L07_00298080, 3);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L07_00399280, 0x6DBE0EA3, 0xF61F2F65);
    if (player->moby->skeleton != 0) {
        player->moby->skeleton->jointFlags &= ~(1UL << 49);
    }
    if (IsSpecialLevel()) {
    }
}
