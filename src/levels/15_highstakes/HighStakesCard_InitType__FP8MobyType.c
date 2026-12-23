/* HighStakesCard_InitType__FP8MobyType -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the materials of the cards, registers the dust and line particle systems
 * that share one texture, and looks up the card sounds.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef int (*UpdateFn)(void *data, int count, const struct PAR_Group *group,
    const struct PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern unsigned int g_HSCard_texAtlas[3];
extern unsigned int g_HSCard_backMat;
extern int D_L15_00259808;
extern int D_L15_0025980C;
extern struct SOUND_ASSET_HANDLE D_L15_00397798;
extern const unsigned int D_L15_00298378[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int count,
    const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(int layer, int texture, int zwrite, int colorKey, int bloom, int blend, UpdateFn update);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *list, int count);

#define SetMaterial DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType
#define RegisterLines Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i

void HighStakesCard_InitType__FP8MobyType(struct MobyType *type)
{
    g_HSCard_texAtlas[0] = SetMaterial(11, g_ParticleTextureHandles[218], 0, 1, 1, 0, 0, 3, 7, 0);
    g_HSCard_texAtlas[1] = SetMaterial(11, g_ParticleTextureHandles[219], 0, 1, 1, 0, 0, 3, 7, 0);
    g_HSCard_texAtlas[2] = SetMaterial(11, g_ParticleTextureHandles[220], 0, 1, 1, 0, 0, 3, 7, 0);
    g_HSCard_backMat = SetMaterial(10, g_ParticleTextureHandles[318], 0, 1, 1, 0, 0, 2, 7, 0);
    D_L15_00259808 = DUST_RegisterParticleSystem__FUi(
        SetMaterial(10, g_ParticleTextureHandles[226], 0, 1, 1, 0, 0, 2, 7, 0));
    D_L15_0025980C = RegisterLines(10, g_ParticleTextureHandles[226], 0, 1, 0, 2,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L15_00397798, 0x6DBE0EA3, D_L15_00298378, 3);
}
