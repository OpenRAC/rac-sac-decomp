/* JackFightController_TypeInit__FP8MobyType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material of the appear puffs, prepares their configuration with it
 * and registers the particle system.
 */

struct MobyType;
typedef struct GENPAR_AppearPuffConfig GENPAR_AppearPuffConfig;

extern int D_L11_0033E910;
extern GENPAR_AppearPuffConfig D_L11_00284DF8;
extern int D_L11_00284E38;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void GENPAR_AppearPuffRefreshConfig__FP23GENPAR_AppearPuffConfigUi(GENPAR_AppearPuffConfig *config, unsigned int material);
extern int GENPAR_AppearPuffRegister__FUi(unsigned int material);

void JackFightController_TypeInit__FP8MobyType(struct MobyType *type)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, D_L11_0033E910, 0, 1, 1, 1, 0, 1, 10, 0);

    GENPAR_AppearPuffRefreshConfig__FP23GENPAR_AppearPuffConfigUi(&D_L11_00284DF8, material);
    D_L11_00284E38 = GENPAR_AppearPuffRegister__FUi(material);
}
