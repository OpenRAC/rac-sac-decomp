/* Arena4Shower_InitType__FP8MobyType -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the materials of the showers, remembers the range of shower objects and
 * looks up their sounds.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                           /* 0x3C */
} MobyType;

typedef struct MobyRef {
    Moby *moby;                             /* 0x00 */
} MobyRef;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern unsigned int g_a4Shower_waterMat;
extern int D_L21_0028D280;
extern MobyRef D_L21_0028D2DC;
extern MobyRef D_L21_0028D2E0;
extern SOUND_ASSET_HANDLE D_L21_003CCD80[3];
extern const unsigned int D_L21_002CC448[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void Arena4Shower_InitType__FP8MobyType(MobyType *self)
{
    MobyType *type;

    D_L21_0028D280 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 1, 10, 0));
    g_a4Shower_waterMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[314], 0, 0, 1, 0, 0, 3, 10, 0);
    type = MOBY_GetType__FUi(0x3ECF473D);
    D_L21_0028D2DC.moby = type->mobys;
    D_L21_0028D2E0.moby = type->mobys + type->numMobys;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L21_003CCD80, 0x6DBE0EA3, D_L21_002CC448, 3);
}
