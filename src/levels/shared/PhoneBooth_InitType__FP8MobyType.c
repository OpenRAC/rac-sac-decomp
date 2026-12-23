/* PhoneBooth_InitType__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material used to draw the floor of the phone booth.
 */

typedef struct MobyType MobyType;

extern int D_L01_003254A0;
extern unsigned int g_phonebooth_floorMat;
extern unsigned int
DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format,
    int prim);

void PhoneBooth_InitType__FP8MobyType(MobyType *type)
{
    g_phonebooth_floorMat =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            9, D_L01_003254A0, 1, 1, 1, 0, 0, 1, 7, 0);
}
