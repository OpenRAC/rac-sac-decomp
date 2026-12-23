/* DamSpout_TypeInit__FP8MobyType -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the spout type: registers its dust particle system, creates the
 * water material and looks up the spout sounds.
 */

struct MobyType;
struct SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int D_L26_00203884;
extern unsigned int g_damspout_waterMat;
extern struct SOUND_ASSET_HANDLE D_L26_00336A60;
extern const unsigned int D_L26_00237280[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void DamSpout_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L26_00203884 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 1, 10, 0));
    g_damspout_waterMat =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[314], 0, 0, 1, 0, 0, 3, 10, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L26_00336A60, 0x6DBE0EA3, D_L26_00237280, 1);
}
