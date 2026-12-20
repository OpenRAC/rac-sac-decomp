/* HUD_TestCB__FPv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a fixed test rectangle on the HUD.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_11F8E0.c.
 */

extern void HUD_DrawRectangleSimple__FssUsUsUi(short x, short y, unsigned short w, unsigned short h, unsigned int color);

void HUD_TestCB__FPv(void *self)
{
    HUD_DrawRectangleSimple__FssUsUsUi(50, 50, 100, 100, 0x80FF00FF);
}
