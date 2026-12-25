/* OmniKeyController_DrawBackground__FP4MobyUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a texture over the whole screen behind the minigame.
 */

struct Moby;

extern unsigned int D_L04_003D14E8;         /* material */
extern void OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(struct Moby *moby, int x, int y, int w, int h, unsigned int color, unsigned int material, unsigned int texture, int flag);

void OmniKeyController_DrawBackground__FP4MobyUi(struct Moby *self, unsigned int texture)
{
    OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(self, 0, 0, 480, 272, 0xFFFFFFFF, D_L04_003D14E8, texture, 0);
}
