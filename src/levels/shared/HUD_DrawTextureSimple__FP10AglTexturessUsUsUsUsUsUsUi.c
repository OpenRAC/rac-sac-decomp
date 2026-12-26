/* HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a part of a texture in a rectangle given by its centre and its size.
 */

typedef struct AglTexture AglTexture;

struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
    AglTexture *texture, short left, short top, short right, short bottom, unsigned short u0,
    unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

void HUD_DrawTextureSimple__FP10AglTexturessUsUsUsUsUsUsUi(
    AglTexture *texture, short x, short y, unsigned short width, unsigned short height,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1,
    unsigned int color)
{
    short halfWidth = width >> 1;
    short halfHeight = height >> 1;

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        texture, x - halfWidth, y - halfHeight, halfWidth + x, halfHeight + y, u0, v0,
        u1, v1, color);
}
