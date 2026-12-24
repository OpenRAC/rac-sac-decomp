/* HUD_DrawTextureSimpleArea__FP10AglTexturessssUi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a sub-area of a texture at the given position and size, taking the
 * texture's two stored half-word dimensions as the source extent and a zero
 * origin.
 * Returns the draw object.
 */

struct AglTextureHUD {
    char pad_00[0x34];          /* 0x00 */
    unsigned short width34;     /* 0x34 */
    unsigned short height36;    /* 0x36 */
};

struct DrawObj;

extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
    void *texture,
    short a, short b, short c, short d,
    unsigned short e, unsigned short f, unsigned short g, unsigned short h,
    unsigned int i);

struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(struct AglTextureHUD *texture, short x, short y, short w, short h, unsigned int color)
{
    return HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(texture, x, y, w, h, 0, 0, texture->width34, texture->height36, color);
}
