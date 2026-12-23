/* FireSnake_TypeInit__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the fire snake type and registers the bendy line system that draws
 * its body.
 */

struct MobyType;

extern int BendyLine_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend);
extern int D_L03_003501BC;
extern struct MobyType *D_L03_00295A84;
extern int D_L03_00295A80;

void FireSnake_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L03_00295A80 = BendyLine_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        0x18, D_L03_003501BC, 0, 1, 0, 3);
    D_L03_00295A84 = type;
}
