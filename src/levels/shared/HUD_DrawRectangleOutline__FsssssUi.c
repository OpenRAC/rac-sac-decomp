/* HUD_DrawRectangleOutline__FsssssUi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a rectangle outline on the HUD: the four corner coordinates are
 * packed into a bounding box that is handed to the box outline drawer, with
 * the extra short argument as its line parameter and the color as an
 * unsigned int.
 */

struct HUDBoundingBox16 {
    int x0;   /* 0x00 */
    int y0;   /* 0x04 */
    int x1;   /* 0x08 */
    int y1;   /* 0x0C */
};

extern void HUD_DrawRectangleOutline__FP17HUD_BoundingBox16sUi(struct HUDBoundingBox16 *box, short line, unsigned int color);

void HUD_DrawRectangleOutline__FsssssUi(short x0, short y0, short x1, short y1, short line, unsigned int color)
{
    struct HUDBoundingBox16 box;

    box.x0 = x0;
    box.x1 = x1;
    box.y0 = y0;
    box.y1 = y1;
    HUD_DrawRectangleOutline__FP17HUD_BoundingBox16sUi(&box, line, color);
}
