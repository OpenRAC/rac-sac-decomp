/* ThermOpticGlasses_DrawShutterHUD__Ff -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the two halves of the shutter, which close from the top and the bottom
 * of the screen and meet in the middle. The objects that the draw calls return
 * are not used.
 */

struct DrawObj;

extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int color);

/* The position a fraction t of the way from one position to another. */
static __inline__ unsigned int Lerp(const unsigned int *from, unsigned int to, float t)
{
    return (unsigned int)((to - *from) * t) + *from;
}

void ThermOpticGlasses_DrawShutterHUD__Ff(float amount)
{
    unsigned int top;
    unsigned int bottom;

    top = 0;
    HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, Lerp(&top, 136, amount), 0xFF000000);
    bottom = 136;
    HUD_DrawRectangleSimpleArea__FssssUi(0, Lerp(&bottom, 272, 1.0f - amount), 480, 272, 0xFF000000);
}
