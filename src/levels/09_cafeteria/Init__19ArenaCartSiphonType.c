/* Init__19ArenaCartSiphonType -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the splash particle system and the two pouring materials.
 */

extern int g_ParticleTextureHandles[];
extern unsigned int D_L09_00294EE8;
extern unsigned int D_L09_00294EEC;
extern unsigned int D_L09_00294F28;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);

#define SET_MATERIAL DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

extern int D_L09_003D3730;
extern unsigned int splashmat1 __asm__("_Q210EffectType29Init__19ArenaCartSiphonType.0$splashmat1");

void Init__19ArenaCartSiphonType(void)
{
    if (D_L09_003D3730 == 0) {
        splashmat1 = SET_MATERIAL(20, g_ParticleTextureHandles[0x117], 0, 0, 1, 1, 0, 1, 10, 0);
        D_L09_003D3730 = 1;
    }
    D_L09_00294F28 = STREAK_RegisterParticleSystem__FUi(splashmat1);
    D_L09_00294EE8 = SET_MATERIAL(10, g_ParticleTextureHandles[0x11C], 0, 0, 1, 0, 0, 1, 7, 0);
    D_L09_00294EEC = SET_MATERIAL(11, g_ParticleTextureHandles[0x12E], 0, 0, 1, 0, 0, 3, 7, 0);
}
