/* HUD_SetScissoring__FUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clips drawing to the bounding box of a widget. The result of the box lookup is
 * not used.
 */

typedef struct HUD_BoundingBox16 {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(HUD_BoundingBox16 *box);

void HUD_SetScissoring__FUi(unsigned int widget)
{
    HUD_BoundingBox16 box;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(widget, &box, 0.0f);
    HUD_SetScissoring__FP17HUD_BoundingBox16(&box);
}
