/* ExplosiveBee_InitType__FP8MobyType -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the ribbon and explosion systems of the bees and gives the glow and wing
 * materials their textures.
 */

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int g_explosiveBee_glowMat1;
extern unsigned int g_explosiveBee_glowMat2;
extern unsigned int g_explosiveBee_wingMat;
extern int g_explosiveBee_RibbonSys;
extern int g_explosiveBee_RocketRibbonSys;
extern int D_L03_002955E8;              /* wing texture */

extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorkey, int alphakey, int bloom, int blend);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void KABOOM_Register__F22KABOOM_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);

void ExplosiveBee_InitType__FP8MobyType(struct MobyType *type)
{
    g_explosiveBee_RibbonSys = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        0x10, g_ParticleTextureHandles[10], 0, 0, 0, 0, 3);
    g_explosiveBee_RocketRibbonSys = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        0xB, g_ParticleTextureHandles[81], 0, 0, 0, 1, 3);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(1);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(2);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(0xB);
    g_explosiveBee_glowMat1 = DRAW_SetMaterialTexHandle__FUii(g_explosiveBee_glowMat1, g_ParticleTextureHandles[187]);
    g_explosiveBee_glowMat2 = DRAW_SetMaterialTexHandle__FUii(g_explosiveBee_glowMat2, g_ParticleTextureHandles[187]);
    D_L03_002955E8 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0xD27689E5, 9);
    g_explosiveBee_wingMat = DRAW_SetMaterialTexHandle__FUii(g_explosiveBee_wingMat, D_L03_002955E8);
}
