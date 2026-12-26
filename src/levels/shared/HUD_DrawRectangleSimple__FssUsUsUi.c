/* HUD_DrawRectangleSimple__FssUsUsUi -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a plain rectangle given by its centre and its size.
 */

struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom,
                                                unsigned int color);

void HUD_DrawRectangleSimple__FssUsUsUi(short x, short y, unsigned short width,
                                        unsigned short height, unsigned int color)
{
    short halfWidth = width >> 1;
    short halfHeight = height >> 1;

    HUD_DrawRectangleSimpleArea__FssssUi(x - halfWidth, y - halfHeight, halfWidth + x,
                                         halfHeight + y, color);
}
