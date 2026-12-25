/* DanceSniperLaser_InitType__FP8MobyType -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the flash system of the sniper lasers and prepares its settings.
 */

struct MobyType;

extern int D_L07_0031210C;
extern int D_L07_0025B160;
extern char D_L07_0025B168[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(void *config);

void DanceSniperLaser_InitType__FP8MobyType(struct MobyType *type)
{
    D_L07_0025B160 = FLASH_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x14, D_L07_0031210C, 0, 0, 1, 1, 0, 3, 10, 2));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(D_L07_0025B168);
}
