/* HUD_MergeBB__FP17HUD_BoundingBox16N20 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Merges two boxes: the smaller left and top, the larger right, and the bottom
 * of the first box. Returns the merged box.
 */

typedef struct HUD_BoundingBox16 {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

static __inline__ int Min(int a, int b)
{
    if (a < b) {
        return a;
    }
    return b;
}

static __inline__ int Max(int a, int b)
{
    if (a > b) {
        return a;
    }
    return b;
}

HUD_BoundingBox16 *HUD_MergeBB__FP17HUD_BoundingBox16N20(HUD_BoundingBox16 *out, HUD_BoundingBox16 *a, HUD_BoundingBox16 *b)
{
    out->top = Min(a->top, b->top);
    out->left = Min(a->left, b->left);
    out->right = Max(a->right, b->right);
    out->bottom = a->bottom;
    return out;
}
