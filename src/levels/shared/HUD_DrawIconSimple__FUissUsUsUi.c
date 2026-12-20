/* HUD_DrawIconSimple__FUissUsUsUi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the texture for an icon and draws it at a signed position with
 * the given size and color.
 */

typedef struct AglTexture AglTexture;

extern unsigned int GetIconTextureID__14DrawObjManagerUi(unsigned int iconId);
extern void HUD_DrawTextureSimple__FP10AglTexturessUsUsUi(AglTexture *texture, short x, short y,
                                                          unsigned short width, unsigned short height,
                                                          unsigned int color);

void HUD_DrawIconSimple__FUissUsUsUi(unsigned int iconId, short x, short y,
                                     unsigned short width, unsigned short height,
                                     unsigned int color)
{
    unsigned int texture = GetIconTextureID__14DrawObjManagerUi(iconId);

    HUD_DrawTextureSimple__FP10AglTexturessUsUsUi((AglTexture *)texture, x, y, width, height, color);
}
