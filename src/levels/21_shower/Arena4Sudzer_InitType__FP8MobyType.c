/* Arena4Sudzer_InitType__FP8MobyType -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the sudzer's particle system, prepares its shrapnel group and looks
 * up its sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[4];
    const void *forms;              /* 0x04 */
} MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L21_0028D2E4;
extern char D_L21_0028D320[];
extern char D_L21_003D28B0[];
extern SOUND_ASSET_HANDLE D_L21_003CCD98;

extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(int handle);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, const void *form, const void *config);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Arena4Sudzer_InitType__FP8MobyType(MobyType *type)
{
    D_L21_0028D2E4 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 1, 10, 0));
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L21_0028D320);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(D_L21_003D28B0, type->forms,
                                                                               D_L21_0028D320);
    LoadSound(&D_L21_003CCD98, 0x6DBE0EA3, 0x205F4AD7);
}
