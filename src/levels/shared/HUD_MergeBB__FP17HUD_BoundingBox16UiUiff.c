/* HUD_MergeBB__FP17HUD_BoundingBox16UiUiff -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fetches the bounding boxes of two HUD elements and merges them.
 */
typedef struct HUD_BoundingBox16 {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_BoundingBox16 *box, float scale);
extern int HUD_MergeBB__FP17HUD_BoundingBox16N20(HUD_BoundingBox16 *dst, HUD_BoundingBox16 *a, HUD_BoundingBox16 *b);

int HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *dst, unsigned int id_a, unsigned int id_b, float scale_a, float scale_b)
{
    HUD_BoundingBox16 box_a;
    HUD_BoundingBox16 box_b;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(id_a, &box_a, scale_a);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(id_b, &box_b, scale_b);
    return HUD_MergeBB__FP17HUD_BoundingBox16N20(dst, &box_a, &box_b);
}
