/* HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the four one-pixel sides of a box.
 */

typedef struct HUD_BoundingBox16 {
    int left;                   /* 0x0 */
    int top;                    /* 0x4 */
    int right;                  /* 0x8 */
    int bottom;                 /* 0xC */
} HUD_BoundingBox16;

struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);

void HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(HUD_BoundingBox16 *box, unsigned int color)
{
    HUD_BoundingBox16 side;

    side.left = box->left;
    side.top = box->top;
    side.right = box->right + 1;
    side.bottom = box->top + 1;
    HUD_DrawRectangleSimpleArea__FssssUi(side.left, side.top, side.right, side.bottom, color);

    side.top = box->bottom;
    side.bottom = box->bottom + 1;
    HUD_DrawRectangleSimpleArea__FssssUi(side.left, side.top, side.right, side.bottom, color);

    side.left = box->left;
    side.top = box->top;
    side.right = box->left + 1;
    side.bottom = box->bottom + 1;
    HUD_DrawRectangleSimpleArea__FssssUi(side.left, side.top, side.right, side.bottom, color);

    side.left = box->right;
    side.right = box->right + 1;
    HUD_DrawRectangleSimpleArea__FssssUi(side.left, side.top, side.right, side.bottom, color);
}
