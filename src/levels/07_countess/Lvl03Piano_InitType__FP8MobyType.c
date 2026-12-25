/* Lvl03Piano_InitType__FP8MobyType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material of the piano's smoke and registers the particle
 * generator that draws with it.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_CrateSmokeCenterConfig GENPAR_CrateSmokeCenterConfig;

extern int D_L07_00312018;
extern GENPAR_CrateSmokeCenterConfig D_L07_0025C010;
extern unsigned int D_L07_0025C008;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void GENPAR_CrateSmokeCenterRefreshConfig__FP29GENPAR_CrateSmokeCenterConfigUi(GENPAR_CrateSmokeCenterConfig *config, unsigned int material);
extern unsigned int GENPAR_CrateSmokeCenterRegister__FUi(unsigned int material);

void Lvl03Piano_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L07_00312018, 0, 0, 1, 1, 1, 3, 10, 0);

    GENPAR_CrateSmokeCenterRefreshConfig__FP29GENPAR_CrateSmokeCenterConfigUi(&D_L07_0025C010, material);
    D_L07_0025C008 = GENPAR_CrateSmokeCenterRegister__FUi(material);
}
