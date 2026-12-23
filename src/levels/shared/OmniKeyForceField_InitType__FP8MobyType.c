/* OmniKeyForceField_InitType__FP8MobyType -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the three materials of the force field and looks up its sound.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int unk_00;            /* 0x00 */
    unsigned int unk_04;            /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L04_003D1500;
extern unsigned int D_L04_003D4194;
extern unsigned int D_L04_003D4198;
extern unsigned int D_L04_003D419C;
extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void OmniKeyForceField_InitType__FP8MobyType(MobyType *type)
{
    D_L04_003D4194 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[53], 0, 0, 1, 0, 1, 3, 7, 0);
    D_L04_003D4198 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[74], 0, 0, 1, 0, 1, 3, 7, 0);
    D_L04_003D419C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[318], 0, 0, 1, 0, 1, 3, 7, 0);
    LoadSound(&D_L04_003D1500, 0x6DBE0EA3, 0x1D91A678);
}
