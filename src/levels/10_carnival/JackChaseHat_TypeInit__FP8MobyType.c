/* JackChaseHat_TypeInit__FP8MobyType -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion, ribbon and spark effects of the hat and looks up its three sounds.
 */

struct MobyType;
struct SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int D_L10_0026E0BC;
extern int D_L10_0026E0C0;
extern struct SOUND_ASSET_HANDLE D_L10_003B1CB0;
extern const unsigned int D_L10_002AEA40[];
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture,
    int zwrite, int colorKey, int alphaKey, int bloom, int blend);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture,
    int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles,
    unsigned int id, const unsigned int *list, int count);

void JackChaseHat_TypeInit__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    D_L10_0026E0BC = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        0x10, g_ParticleTextureHandles[188], 0, 0, 0, 0, 1);
    D_L10_0026E0C0 = SPARK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L10_003B1CB0, 0x6DBE0EA3, D_L10_002AEA40, 3);
}
