/* PlasmaWhipWave_TypeInit__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the plasma whip wave draw system and stores its handle.
 *
 * Adapted from rac5-sm-decomp src/boot/ShrinkBeam_RegisterSystems__Fv.c.
 */

struct MobyType;

extern int D_L03_003501F0;
extern int D_L03_00295EC0;

extern int BendyLine_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int group, int zwrite, int colorkey, int bloom, int blend);

void PlasmaWhipWave_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L03_00295EC0 = BendyLine_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        25, D_L03_003501F0, 0, 1, 0, 3);
}
