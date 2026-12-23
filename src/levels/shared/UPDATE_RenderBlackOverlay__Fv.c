/* UPDATE_RenderBlackOverlay__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one frame that holds only a black rectangle over the whole screen.
 */

#define SCREEN_WIDTH 512
#define SCREEN_HEIGHT 448
#define COLOR_BLACK 0xFF000000

extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern void UTIL_DrawFlatShadedRect__FiiUiUiUiUc(int x, int y, unsigned int w, unsigned int h, unsigned int color, int layer);
extern void SYSTEM_EndFrame__Fv(void);

int UPDATE_RenderBlackOverlay__Fv(void)
{
    UPDATE_BeginFrame__Fb(0);
    UTIL_DrawFlatShadedRect__FiiUiUiUiUc(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, COLOR_BLACK, 30);
    SYSTEM_EndFrame__Fv();
    return 0;
}
