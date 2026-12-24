/* HUD_DrawTextureSimple__FP10AglTexturessUsUsUi -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a texture in a rectangle given by its centre and its size.
 * Returns the result of the drawing call.
 */

typedef struct AglTexture AglTexture;

extern int HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(AglTexture *texture, short left,
                                                           short top, short right, short bottom,
                                                           unsigned int color);

int HUD_DrawTextureSimple__FP10AglTexturessUsUsUi(AglTexture *texture, short x, short y,
                                                  unsigned short width, unsigned short height,
                                                  unsigned int color)
{
    short halfWidth = width >> 1;
    short halfHeight = height >> 1;

    return HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(texture, x - halfWidth, y - halfHeight,
                                                           halfWidth + x, halfHeight + y, color);
}
