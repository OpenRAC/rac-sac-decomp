/* Lvl04GondolaChaseCtrl_InitType__FP8MobyType -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material and particle system of the streaks used in the gondola chase.
 */

typedef struct MobyType MobyType;

extern int D_L11_0033E8B8;
extern unsigned int D_L11_002852E4;
extern char D_L11_002852F0[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int GCSPAR_StreckRegisterParticleSystem__FUi(unsigned int material);
extern void GCSPAR_RefreshStreckConfig__FP26GCSPAR_StreckEmitterConfig(void *config);

void Lvl04GondolaChaseCtrl_InitType__FP8MobyType(MobyType *type)
{
    D_L11_002852E4 = GCSPAR_StreckRegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L11_0033E8B8, 0, 0, 1, 1, 0, 1, 0, 0));
    GCSPAR_RefreshStreckConfig__FP26GCSPAR_StreckEmitterConfig(D_L11_002852F0);
}
