/* SetTextBB__FR17HUD_BoundingBox16ii -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a text box of 160 by 20 units with its top left corner at the given point.
 */

typedef struct HUD_BoundingBox16 {
    int left;                   /* 0x0 */
    int top;                    /* 0x4 */
    int right;                  /* 0x8 */
    int bottom;                 /* 0xC */
} HUD_BoundingBox16;

void SetTextBB__FR17HUD_BoundingBox16ii(HUD_BoundingBox16 *box, int x, int y)
{
    box->left = x;
    box->top = y;
    box->right = x + 160;
    box->bottom = y + 20;
}
