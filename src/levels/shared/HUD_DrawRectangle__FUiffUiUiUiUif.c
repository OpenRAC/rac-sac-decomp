/* HUD_DrawRectangle__FUiffUiUiUiUif -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a rectangle over the area of a widget, scaled around its centre.
 */

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DrawRectangle__FssssffUiUiUiUif(short centerX, short centerY, short width, short height,
                                                float scaleX, float scaleY, unsigned int color0,
                                                unsigned int color1, unsigned int color2,
                                                unsigned int color3, float angle);

void HUD_DrawRectangle__FUiffUiUiUiUif(unsigned int widget, float scaleX, float scaleY, unsigned int color0,
                                       unsigned int color1, unsigned int color2, unsigned int color3,
                                       float angle)
{
    HUD_BoundingBox16 box;
    short centerX, centerY, width, height;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(widget, &box, 0.0f);
    centerX = GetCenterX__17HUD_BoundingBox16(&box);
    centerY = GetCenterY__17HUD_BoundingBox16(&box);
    width = GetWidth__17HUD_BoundingBox16(&box);
    height = GetHeight__17HUD_BoundingBox16(&box);
    HUD_DrawRectangle__FssssffUiUiUiUif(centerX, centerY, width, height, scaleX, scaleY,
                                        color0, color1, color2, color3, angle);
}
