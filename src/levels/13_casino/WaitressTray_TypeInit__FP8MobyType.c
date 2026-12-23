/* WaitressTray_TypeInit__FP8MobyType -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what all waitress trays share: two materials, the spark particle
 * system, the ball physics configuration and two sounds.
 */

typedef unsigned int u32;

typedef struct SOUND_ASSET_HANDLE {
    u32 word_00;
    u32 word_04;
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern SOUND_ASSET_HANDLE D_L13_003A1C30;
extern SOUND_ASSET_HANDLE D_L13_003A1C38;
extern int D_L13_003A4508;
extern int D_L13_0025FAB8;
extern char D_L13_0025FA20[];

extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int SparkSpriteNew_RegisterParticleSystem__FUi(u32 material);
extern void BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(void *config);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, u32 bank, u32 id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, u32 bank, u32 id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void WaitressTray_TypeInit__FP8MobyType(void *type)
{
    D_L13_003A4508 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 10, 2);
    D_L13_0025FAB8 = SparkSpriteNew_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x12, g_ParticleTextureHandles[288], 0, 0, 1, 1, 0, 3, 10, 0));
    BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(D_L13_0025FA20);
    LoadSound(&D_L13_003A1C30, 0x49D8EF0F, 0x91C1C599);
    LoadSound(&D_L13_003A1C38, 0x49D8EF0F, 0x1CF88B8A);
}
