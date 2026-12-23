/* CLANK_RegisterJetEffect__Fv -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems of Clank's rocket boots: flames, kick, dust
 * and smoke, with a second set of flames and dust for level 30.
 */

extern int g_ParticleTextureHandles[];
extern int G_levelId;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GENPAR_ClankRocketBootRegister__FUi(unsigned int material);
extern int GENPAR_ClankRocketKickRegister__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern int D_L01_0026CC34;
extern int D_L01_0026CC38;
extern int D_L01_0026CC3C;
extern int D_L01_0026CC40;
extern int D_L01_0026CC44;
extern int D_L01_0026CC48;

#define DRAW_SetMaterial DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

void CLANK_RegisterJetEffect__Fv(void)
{
    unsigned int material;

    material = DRAW_SetMaterial(0x18, g_ParticleTextureHandles[33], 0, 0, 1, 1, 0, 2, 10, 0);
    D_L01_0026CC40 = GENPAR_ClankRocketBootRegister__FUi(material);
    D_L01_0026CC48 = GENPAR_ClankRocketKickRegister__FUi(material);
    D_L01_0026CC34 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial(0x19, g_ParticleTextureHandles[197], 0, 0, 1, 1, 0, 3, 10, 0));
    if (G_levelId == 30) {
        D_L01_0026CC44 = GENPAR_ClankRocketBootRegister__FUi(
            DRAW_SetMaterial(0x18, g_ParticleTextureHandles[34], 0, 0, 1, 1, 0, 2, 10, 0));
        D_L01_0026CC38 = DUST_RegisterParticleSystem__FUi(
            DRAW_SetMaterial(0x19, g_ParticleTextureHandles[198], 0, 0, 1, 1, 0, 3, 10, 0));
    }
    D_L01_0026CC3C = Smoke_RegisterParticleSystem__FUi(
        DRAW_SetMaterial(0x14, g_ParticleTextureHandles[102], 0, 1, 1, 1, 0, 1, 6, 0));
}
