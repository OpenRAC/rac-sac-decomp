/* GasTrapController_InitType__FP8MobyType -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the smoke emitters of the gas trap controller, builds its fog
 * material, finds its two sounds and reserves the drawing memory.
 */

typedef struct MobyType MobyType;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int g_AcidSmoke_SmokeEmitter;
extern int g_AcidSmoke_SmokeHighlightEmitter;
extern unsigned int g_gtc_fogMat;
extern SOUND_ASSET_HANDLE D_L29_003C1268[];
extern const unsigned int D_L29_002C07F8[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int id,
                                                             const unsigned int *list, int count);
extern void *DRAW_ReserveMemory__FUiUiUi(unsigned int a, unsigned int size, unsigned int c);

#define SetMaterial \
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

static __inline__ void RegisterSmoke(int *emitter, int blend)
{
    *emitter = DUST_RegisterParticleSystem__FUi(
        SetMaterial(11, g_ParticleTextureHandles[125], 0, 0, 1, 1, 0, blend, 10, 0));
}

void GasTrapController_InitType__FP8MobyType(MobyType *type)
{
    RegisterSmoke(&g_AcidSmoke_SmokeEmitter, 1);
    RegisterSmoke(&g_AcidSmoke_SmokeHighlightEmitter, 3);
    g_gtc_fogMat = SetMaterial(15, g_ParticleTextureHandles[125], 0, 0, 1, 1, 0, 1, 7, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L29_003C1268, 0x6DBE0EA3, D_L29_002C07F8, 2);
    DRAW_ReserveMemory__FUiUiUi(0, 0x80000, 0);
}
