/* HUD_DrawIcon__FUissffUiUiUiUif -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws an icon at the size of its own texture, with two scales, a colour for
 * each corner and a rotation. The texture is looked up once for the width and once
 * for the height, as in the retail code.
 */

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

extern unsigned int GetIconTextureID__14DrawObjManagerUi(unsigned int iconId);
extern void HUD_DrawIcon__FUissUsUsffUiUiUiUif(
    unsigned int iconId, short x, short y, unsigned short width, unsigned short height,
    float scaleX, float scaleY, unsigned int color0, unsigned int color1,
    unsigned int color2, unsigned int color3, float angle);

void HUD_DrawIcon__FUissffUiUiUiUif(
    unsigned int iconId, short x, short y, float scaleX, float scaleY, unsigned int color0,
    unsigned int color1, unsigned int color2, unsigned int color3, float angle)
{
    unsigned short width = ((AglTexture *)GetIconTextureID__14DrawObjManagerUi(iconId))->width;
    unsigned short height = ((AglTexture *)GetIconTextureID__14DrawObjManagerUi(iconId))->height;

    HUD_DrawIcon__FUissUsUsffUiUiUiUif(
        iconId, x, y, width, height, scaleX, scaleY, color0, color1, color2, color3, angle);
}
