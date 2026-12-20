/* Lvl03Armor_InitType__FP8MobyType -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the armor ribbon linear draw system and stores its handle.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PlasmaWhipWave_TypeInit__FP8MobyType.c.
 */

struct MobyType;

extern int D_L07_003122D8;
extern int D_L07_0025BFBC;

extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int group, int zwrite, int colorkey, int alphakey, int bloom, int blend);

void Lvl03Armor_InitType__FP8MobyType(struct MobyType *type)
{
    D_L07_0025BFBC = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        16, D_L07_003122D8, 0, 1, 1, 0, 1);
}
