/* FlyingCarEffects_Register_GenericA__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the jet material of the generic (type A) flying cars, registers their jet
 * particle system with it and refreshes the jet configuration.
 */

typedef struct GENPAR_FlyingCarJetsConfig GENPAR_FlyingCarJetsConfig;

extern int D_L01_003258C8;                          /* jet texture handle */
extern unsigned int D_L01_0026BA08;                 /* registered jet system */
extern GENPAR_FlyingCarJetsConfig D_L01_0026BA10;   /* jet configuration */

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int GENPAR_FlyingCarJetsRegister__FUi(unsigned int material);
extern void GENPAR_FlyingCarJetsRefreshConfig__FP26GENPAR_FlyingCarJetsConfigUi(
    GENPAR_FlyingCarJetsConfig *config, unsigned int material);

void FlyingCarEffects_Register_GenericA__Fv(void)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        13, D_L01_003258C8, 0, 0, 0, 1, 0, 3, 10, 0);
    D_L01_0026BA08 = GENPAR_FlyingCarJetsRegister__FUi(material);
    GENPAR_FlyingCarJetsRefreshConfig__FP26GENPAR_FlyingCarJetsConfigUi(&D_L01_0026BA10, material);
}
