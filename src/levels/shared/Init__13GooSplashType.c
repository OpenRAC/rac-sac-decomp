/* Init__13GooSplashType -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the materials of the goo splash the first time it runs, registers its
 * two dust particle systems and its decal system, and prepares the decal data.
 */

/* Set once the static material of the same rank below exists. */
extern int D_L03_003D5AB4;
extern int D_L03_003D5AB8;
extern int D_L03_003D5ABC;

/* The function's static materials; their retail names contain a dot, so they are
 * given as assembler names. */
extern unsigned int splashmat1 __asm__("_Q210EffectType23Init__13GooSplashType.0$splashmat1");
extern unsigned int splashmat2 __asm__("_Q210EffectType23Init__13GooSplashType.1$splashmat2");
extern unsigned int splashmat3 __asm__("_Q210EffectType23Init__13GooSplashType.2$splashmat3");

extern int D_L03_0035062C;
extern int D_L03_0035043C;
extern int D_L03_00350630;
extern int D_L03_00296D88;
extern int D_L03_00296D8C;
extern int D_L03_00296D90;
extern char D_L03_002970A8[];   /* 6 x 3 colour ramps of 0x20 bytes */
extern char D_L03_002972E8[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(void *config);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(void *volume);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(unsigned int material, void *update);

void Init__13GooSplashType(void)
{
    unsigned int i;
    unsigned int j;

    if (!D_L03_003D5AB4) {
        splashmat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x14, D_L03_0035062C, 0, 0, 1, 1, 0, 1, 10, 0);
        D_L03_003D5AB4 = 1;
    }
    D_L03_00296D88 = DUST_RegisterParticleSystem__FUi(splashmat1);

    if (!D_L03_003D5AB8) {
        splashmat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L03_0035043C, 0, 0, 1, 1, 0, 1, 10, 0);
        D_L03_003D5AB8 = 1;
    }
    D_L03_00296D8C = DUST_RegisterParticleSystem__FUi(splashmat2);

    if (!D_L03_003D5ABC) {
        splashmat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(7, D_L03_00350630, 0, 0, 1, 1, 0, 1, 6, 0);
        D_L03_003D5ABC = 1;
    }

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 3; j++)
            DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(D_L03_002970A8 + i * 0x60 + j * 0x20);
    }
    DECAL_VolumeRefresh__FP18DECAL_CircleVolume(D_L03_002972E8);
    D_L03_00296D90 = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(splashmat3, 0);
}
