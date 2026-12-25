/* KudzuArm_InitType__FP8MobyType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the smoke particles of the kudzu arm: makes their material, refreshes
 * the emitter configuration with it and registers the particle system.
 */

struct MobyType;
struct GENPAR_CrateSmokeOuterConfig;

extern int D_L23_002BAD90;
extern int D_L23_0020C528;
extern struct GENPAR_CrateSmokeOuterConfig D_L23_0020C530;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(struct GENPAR_CrateSmokeOuterConfig *config, unsigned int material);
extern int GENPAR_CrateSmokeOuterRegister__FUi(unsigned int material);

void KudzuArm_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        14, D_L23_002BAD90, 0, 0, 0, 1, 0, 1, 10, 0);
    GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(&D_L23_0020C530, material);
    D_L23_0020C528 = GENPAR_CrateSmokeOuterRegister__FUi(material);
}
