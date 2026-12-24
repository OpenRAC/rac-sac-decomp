/* ShardGunShot_TypeInit__FP8MobyType -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the ribbon system that draws the shard gun's shots and the four
 * explosions they use.
 */

struct MobyType;

extern int D_L03_003505F0;
extern int D_L03_00296418;

extern int RIBBON_RegisterLinear2DSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zwrite, int colorKey, int wrap, int bloom, int blend);
extern void KABOOM_Register__F22KABOOM_SortedBuiltinID(int id);

void ShardGunShot_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L03_00296418 = RIBBON_RegisterLinear2DSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode(
        24, D_L03_003505F0, 0, 1, 0, 0, 2);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(7);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(8);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(9);
    KABOOM_Register__F22KABOOM_SortedBuiltinID(10);
}
