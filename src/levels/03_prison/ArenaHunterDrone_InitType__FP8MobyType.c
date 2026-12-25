/* ArenaHunterDrone_InitType__FP8MobyType -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the hunter drone's dust and light ray systems and looks up its sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef void *(*PAR_UpdateFn)(void *data, int unused, const struct PAR_Group *group,
                              const struct PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern int D_L03_00294AA0;
extern int D_L03_00294B0C;
extern SOUND_ASSET_HANDLE D_L03_003D5DB0[];
extern const unsigned int D_L03_002D47F8[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void *GodRay_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *data, int unused, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, PAR_UpdateFn update);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
                                                             const unsigned int *list, int count);

void ArenaHunterDrone_InitType__FP8MobyType(struct MobyType *type)
{
    D_L03_00294AA0 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            13, g_ParticleTextureHandles[81], 0, 0, 1, 1, 0, 3, 10, 0));
    D_L03_00294B0C =
        Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
            11, g_ParticleTextureHandles[318], 0, 0, 1, 1,
            GodRay_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D5DB0, 0x6DBE0EA3, D_L03_002D47F8, 2);
}
