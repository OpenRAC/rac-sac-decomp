/* DopplegangerShot_InitType__FP8MobyType -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems, materials, effects and sound of the shot.
 */

typedef struct MobyType MobyType;
typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef void (*UpdateFn)(void *data, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern unsigned int D_L19_002776A8;
extern int D_L19_002776B0[2];
extern int D_L19_002BA8E0[2];
extern int D_L19_002BA920[2];
extern const unsigned int D_L19_002BA988[1];
extern unsigned int D_L19_003BB520[2];
extern SOUND_ASSET_HANDLE D_L19_003BB528[1];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int EngineRing_Register__FUi(unsigned int material);
extern void GodRay_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int count,
    const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, UpdateFn update);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
    const unsigned int *ids, int count);

void DopplegangerShot_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;
    unsigned int j;

    D_L19_002776A8 = EngineRing_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[263], 0, 1, 0, 1, 0, 3, 6, 2));
    for (i = 0; i < 2; i++) {
        D_L19_002776B0[i] =
            Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
                11, g_ParticleTextureHandles[D_L19_002BA8E0[i]], 0, 0, 0, 1,
                GodRay_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    }
    for (j = 0; j < 2; j++) {
        D_L19_003BB520[j] =
            DRAW_SetMaterialTexHandle__FUii(D_L19_003BB520[j], g_ParticleTextureHandles[D_L19_002BA920[j]]);
    }
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x23);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L19_003BB528, 0xB33C3B99, D_L19_002BA988, 1);
}
