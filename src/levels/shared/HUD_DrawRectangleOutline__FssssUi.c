/* HUD_DrawRectangleOutline__FssssUi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs the four half-word rectangle values into a bounding box on the
 * stack and draws its outline in the given colour.
 */

typedef struct {
    int w00;
    int w04;
    int w08;
    int w0C;
} HUD_BoundingBox;

extern void HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(HUD_BoundingBox *box, unsigned int color);

void HUD_DrawRectangleOutline__FssssUi(short x, short y, short w, short h, unsigned int color)
{
    HUD_BoundingBox box;

    box.w00 = x;
    box.w08 = w;
    box.w04 = y;
    box.w0C = h;
    HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&box, color);
}
