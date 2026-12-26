/* HUD_DrawRectangleOutline__FP17HUD_BoundingBox16sUi -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the four sides of a frame of the given thickness around a box.
 */

typedef struct HUD_BoundingBox16 {
    int left;                   /* 0x0 */
    int top;                    /* 0x4 */
    int right;                  /* 0x8 */
    int bottom;                 /* 0xC */
} HUD_BoundingBox16;

struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);

void HUD_DrawRectangleOutline__FP17HUD_BoundingBox16sUi(HUD_BoundingBox16 *box, short size, unsigned int color)
{
    HUD_BoundingBox16 top;
    HUD_BoundingBox16 left;
    HUD_BoundingBox16 bottom;
    HUD_BoundingBox16 right;

    top.left = box->left;
    top.top = box->top - size;
    top.right = box->right;
    top.bottom = box->top;
    HUD_DrawRectangleSimpleArea__FssssUi(top.left, top.top, top.right, top.bottom, color);

    left.left = box->left - size;
    left.top = box->top - size;
    left.right = box->left;
    left.bottom = box->bottom + size;
    HUD_DrawRectangleSimpleArea__FssssUi(left.left, left.top, left.right, left.bottom, color);

    bottom.left = box->left;
    bottom.top = box->bottom;
    bottom.right = box->right;
    bottom.bottom = box->bottom + size;
    HUD_DrawRectangleSimpleArea__FssssUi(bottom.left, bottom.top, bottom.right, bottom.bottom, color);

    right.left = box->right;
    right.top = box->top - size;
    right.right = box->right + size;
    right.bottom = box->bottom + size;
    HUD_DrawRectangleSimpleArea__FssssUi(right.left, right.top, right.right, right.bottom, color);
}
