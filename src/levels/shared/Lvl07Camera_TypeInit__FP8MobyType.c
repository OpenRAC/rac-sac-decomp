/* Lvl07Camera_TypeInit__FP8MobyType -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the effects, materials, sounds and textures of the security camera.
 */

struct MobyType;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value;
} SOUND_ASSET_HANDLE;

typedef int (*TesselateFn)(void *out, int count, const struct PAR_Group *group,
                           const struct PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern int D_L01_0026C4DC;
extern int D_L01_0026C4E0;
extern int D_L01_0026C4E4;
extern int D_L01_0026C4E8;
extern unsigned int g_Lvl07Camera_GlowMat;
extern unsigned int g_Lvl07Camera_shadowBottom;
extern unsigned int g_Lvl07Camera_shadowTop;
extern SOUND_ASSET_HANDLE g_Lvl07Camera_soundHandle[4];
extern const unsigned int D_L01_002ACC28[4];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int EngineRing_Register__FUi(unsigned int material);
extern int GodRay_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *out, int count, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, TesselateFn tesselate);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);

static __inline__ void RegisterRing(int *ring, unsigned int material)
{
    *ring = EngineRing_Register__FUi(material);
}

void Lvl07Camera_TypeInit__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(21);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(14);
    RegisterRing(
        &D_L01_0026C4DC,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[263], 0, 1, 0, 1, 1, 3, 6, 2));
    D_L01_0026C4E0 =
        Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
            11, g_ParticleTextureHandles[76], 0, 0, 1, 1,
            GodRay_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_Lvl07Camera_soundHandle, 0x5C1AB7F1, D_L01_002ACC28, 4);
    g_Lvl07Camera_GlowMat = DRAW_SetMaterialTexHandle__FUii(g_Lvl07Camera_GlowMat, g_ParticleTextureHandles[187]);
    D_L01_0026C4E8 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0xC7A45070, 9);
    D_L01_0026C4E4 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0x4A11D574, 9);
    g_Lvl07Camera_shadowBottom = DRAW_SetMaterialTexHandle__FUii(g_Lvl07Camera_shadowBottom, D_L01_0026C4E4);
    g_Lvl07Camera_shadowTop = DRAW_SetMaterialTexHandle__FUii(g_Lvl07Camera_shadowTop, D_L01_0026C4E8);
}
