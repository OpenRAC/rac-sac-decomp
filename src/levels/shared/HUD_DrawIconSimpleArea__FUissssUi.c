/* HUD_DrawIconSimpleArea__FUissssUi -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the texture for an icon and draws it over the given screen area
 * with the HUD texture-area helper, passing the icon's coordinates and size
 * through unchanged.
 */

struct AglTexture;

extern struct AglTexture *GetIconTextureID__14DrawObjManagerUi(unsigned int iconId);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(struct AglTexture *tex, short x, short y, short w, short h, unsigned int color);

void HUD_DrawIconSimpleArea__FUissssUi(unsigned int iconId, short x, short y, short w, short h, unsigned int color)
{
    struct AglTexture *tex;

    tex = GetIconTextureID__14DrawObjManagerUi(iconId);
    HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(tex, x, y, w, h, color);
}
